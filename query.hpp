#pragma once
#include <functional>
#include <vector>
#include "task.hpp"

std::vector<Task> filterTasks(const std::vector<Task>& tasks, const std::function<bool(const Task&)>& keep);
std::vector<Task> sortByPriority(std::vector<Task> tasks);
std::vector<Task> sortByDue(std::vector<Task> tasks);