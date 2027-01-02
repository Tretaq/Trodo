#include <complex>
#include <iostream>
#include <sstream>
#include <string>

#include "query.hpp"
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
            std::vector<Task> shown = list.all();
            std::string word;
            bool ok = true;
            while (ok && args >> word) {
                if (word == "open") {
                    shown = filterTasks(shown,
                        [](const Task& t){ return !t.isDone();});
                } else if (word == "done") {
                    shown = filterTasks(shown,
                        [](const Task& t){return t.isDone();});
                } else if (word == "overdue") {
                    const std::string today = todayDate();
                    shown = filterTasks(shown,[&today](const Task& t){return t.isOverdue(today);});
                } else if (word == "tag") {
                    std::string name;
                    if (args >> name) {
                        shown = filterTasks(shown,[&name](const Task& t){return t.tags().count(name) > 0;});
                    } else {
                        ok = false;
                    }
                } else if (word == "priority") {
                    std::string value;
                    args >> value;
                    auto p = parsePriority(value);
                    if (p) {
                        shown = filterTasks(shown, [p](const Task& t){ return t.priority() == *p;});
                    } else {
                        ok = false;
                    }
                } else if (word == "sort") {
                    std::string key;
                    args >> key;
                    if (key == "due") {
                        shown = sortByDue(shown);
                    } else if (key == "priority") {
                        shown = sortByPriority(shown);
                    } else {
                        ok = false;
                    }
                } else {
                    ok = false;
                }
            }
            if (!ok) {
                std::cout << "Usage: list [open|done|overdue] [tag <name>] "
                "[priority <level>] [sort due|priority]\n";
            } else {
                for (const Task& task : shown) {
                    printTaskLine(task);
                }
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
