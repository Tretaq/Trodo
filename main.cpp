#include <complex>
#include <iostream>
#include <sstream>
#include <string>
#include "task_list.hpp"

namespace {
    constexpr const char* kTaskFile = "tasks.json";

    bool saveOrReport(const TaskList& list) {
        if (!list.save(kTaskFile)) {
            std::cerr << "Error: Failed to save tasks to " << kTaskFile << "\n";
            return false;
        }
        return true;
    }
    void printTaskLine(const Task& task) {
        std::cout <<  task.id() << " " << (task.isDone() ? "[x]" : "[ ]") << " " << task.title() << " (" << toString(task.priority()) <<  ")";
        if (task.due()) {
            std::cout << " due " << *task.due();
        }
        for (const auto& tag : task.tags()) {
            std::cout<< " #" << tag;
        }
        std::cout << "\n";
    }
}

int main() {
    TaskList list;

        if (!list.load(kTaskFile)) {
            std::cerr << "Error: Failed to load to" << kTaskFile <<". Aborting.\n";
            return 1;
        }
        const std::string today = todayDate();
        bool printedHeader = false;
        for (const Task& task : list.all()) {
            if (task.isOverdue(today)) {
                if (!printedHeader) {
                    std::cout << "Overdue:\n";
                    printedHeader = true;
                }
                printTaskLine(task);
            }
        }
    std::string line;
    std::cout << "Commands: add <title>, list, done <id>, delete <id>\n"
             "priority <id> low|medium|high, due <id> YYYY-MM-DD|none,\n"
    "tag <id> <name>, untag <id> <name>, quit\n";

    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream args(line);
        std::string command;
        args >> command;

        if (command == "quit") {
            break;
        }else if (command == "add") {
            std::string title;
            std::getline(args >> std::ws, title);
            if (title.empty()) {
                std::cout << "Error: Title cannot be empty\n";
                continue;
            }
            std::cout << list.add(title) << "\n";
            saveOrReport(list);
        } else if (command == "list") {
            for (const Task &task : list.all()) {
                std::cout <<  task.id() << " " << (task.isDone() ? "[x]" : "[ ]") << " " << task.title() << " (" << toString(task.priority()) <<  ")";
                if (task.due()) {
                    std::cout << " due " << *task.due();
                }
                for (const auto& tag : task.tags()) {
                    std::cout << " #" << tag;
                }
                std::cout << "\n";
            }
        } else if (command == "done") {
            int id;
            if (args >> id) {
                if (list.complete(id)) {
                    std::cout << "Marked task " << id << " as done.\n";
                    saveOrReport(list);
                } else {
                    std::cout << "Task " << id << " not found.\n";
                }
            } else {
                std::cout << "Usage: done <id>\n";
            }
        } else if (command ==  "delete") {
            int id;
            if (args >> id) {
                if (list.remove(id)) {
                    std::cout << "Deleted task " << id << ".\n";
                    saveOrReport(list);
                } else {
                    std::cout << "Task " << id << " not found.\n";
                }
            } else {
                std::cout <<  "Usage: delete <id>\n";
            }
        } else if (command == "priority") {
            int id;
            std::string value;
            if (!(args >> id >> value)) {
                std::cout << "Usage: priority <id> low|medium|high\n";
                continue;
            }
            Task* task = list.find(id);
            auto p = parsePriority(value);
            if (!task) {
                std::cout << "Task " << id << " not found.\n";
            } else if (!p) {
                std::cout << "Unknown priority: " << value << "\n";
            } else {
                task->setPriority(*p);
                saveOrReport(list);
            }

        } else if (command == "due") {
            int id;
            std::string value;
            if (!(args >> id >> value)) {
                std::cout << "Usage: due <id> YYYY-MM-DD|none\n";
                continue;
            }
            Task* task = list.find(id);
            if (!task) {
                std::cout << "Task " << id << " not found.\n";
            } else if (value == "none") {
                task->setDue(std::nullopt);
                saveOrReport(list);
            } else if (!isValidDate(value)) {
                std::cout << "Invalid date: " << value << "\n";
            } else {
                task->setDue(value);
                saveOrReport(list);
            }
        } else if (command == "tag" || command == "untag") {
            int id;
            std::string name;
            if (!(args >> id >> name)) {
                std::cout << "Usage: " << command << " <id> <name>\n";
                continue;
            }
            Task* task = list.find(id);
            if (!task) {
                std::cout << "Task " << id << " not found.\n";
            } else if (command == "tag") {
                if (task->addTag(name)) {
                    saveOrReport(list);
                } else {
                    std::cout << "Task already has that tag.\n";
                }
            } else if (task->removeTag(name)) {
                saveOrReport(list);
            } else {
                std::cout << "Task has no such tag.\n";
            }
        } else if (!command.empty()){
            std::cout << "Unknown command: " << command << "\n";
        }
    }
    return 0;
}
