#include <iostream>

#include "task_list.hpp"

int main() {
    TaskList list;
    std::string line;
    std::cout << "Commands: add <title>, list, done <id>, delete <id>, quit\n";

    while (std::cout << "> " && std::getline(std::cin, line)) {

    }
    return 0;
}
