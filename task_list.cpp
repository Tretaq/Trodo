#include "task_list.hpp"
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
 size_t removedCont = std::erase_if(tasks_, [id](const Task& task) {
     return task.id() == id;
 });
    return removedCont > 0;
}
bool TaskList::complete(int id) {
    Task* task = TaskList::find(id);
    if (task == nullptr) return false;
    task->markDone();
    return true;
}
