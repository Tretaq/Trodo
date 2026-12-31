#pragma once
#include <string>
#include <vector>
#include "task.hpp"

class TaskList {
public:
    int add(const std::string& title);
    bool complete(int id);
    bool remove(int id);
    const std::vector<Task>& all() const;
    bool save(const std::string& path) const;
    bool load(const std::string& path);
    Task* find(int id);
private:
    std::vector<Task> tasks_;
    int nextId_ = 1;
};