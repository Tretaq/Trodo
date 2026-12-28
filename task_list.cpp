#include "task_list.hpp"

#include <algorithm>
#include <vector>

int TaskList::add(const std::string &title) {
    tasks_.emplace_back(nextId_, title);
    return nextId_++;
}

const std::vector<Task> &TaskList::all() const {
    return tasks_;
}

Task *TaskList::find(int id) {
    for (auto& task : tasks_) {
        if (task.id() == id) {
            return &task;
        }
    }
    return nullptr;
}

bool TaskList::remove(int id) {
 auto it = std::remove_if(tasks_.begin(),tasks_.end(), [id](const Task& task) {
     return task.id() == id;
 });
    if (it != tasks_.end()) {
        tasks_.erase(it,tasks_.end());
        return true;
    }
    return false;
}
bool TaskList::complete(int id) {
    Task* task = TaskList::find(id);
    if (task == nullptr) return false;
    task->markDone();
    return true;
}
