#include "task.hpp"
#include <utility>

Task::Task(int id, std::string title): id_(id), title_(std::move(title)), done_(false) {}

int Task::id() const {
    return id_;
}

bool Task::isDone() const {
    return done_;
}

void Task::markDone() {
    done_ = !done_;
}

const std::string &Task::title() const {
    return title_;
}
