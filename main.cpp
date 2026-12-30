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
}

int main() {
    TaskList list;

        if (!list.load(kTaskFile)) {
            std::cerr << "Error: Failed to load to" << kTaskFile <<". Aborting.\n";
            return 1;
        }

    std::string line;
    std::cout << "Commands: add <title>, list, done <id>, delete <id>, quit\n";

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
                std::cout <<  task.id() << " " << (task.isDone() ? "[x]" : "[ ]") << " " << task.title() << "\n";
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
        } else if (!command.empty()){
            std::cout << "Unknown command: " << command << "\n";
        }
    }
    return 0;
}
