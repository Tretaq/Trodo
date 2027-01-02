#include "query.hpp"
#include <algorithm>
#include "task.hpp"

std::vector<Task> sortByPriority(std::vector<Task> tasks) {
    std::stable_sort(tasks.begin(), tasks.end(),
        [](const Task& a, const Task& b) {
            return a.priority() > b.priority();
        });
    return tasks;
}

std::vector<Task> sortByDue(std::vector<Task> tasks) {
    std::stable_sort(tasks.begin(),tasks.end(),
        [](const Task& a, const Task& b) {
            bool aHasDate = !a.due().has_value();
            bool bHasDate = !b.due().has_value();
            if (aHasDate != bHasDate) {
                return aHasDate;
            }
            return a.due() < b.due();
        });
    return tasks;
}

std::vector<Task> filterTasks(const std::vector<Task> &tasks, const std::function<bool(const Task &)> &keep) {
    std::vector<Task> result;
    std::copy_if(tasks.begin(), tasks.end(), std::back_inserter(result), keep);
    return result;
}
