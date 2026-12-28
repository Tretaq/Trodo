#include "task.hpp"
#include <utility>

Task::Task(int id, std::string): id_(id),title_(std::move(title())) {}

int Task::id() const {
    return id();
}

bool Task::isDone() const {
    return done_;
}

void Task::markDone() {
    done_ = !done_;
    return;
}

const std::string &Task::title() const {
    return title_;
}
