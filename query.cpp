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
            bool aHasDate = !a.due()->empty();
            bool bHasDate = !b.due()->empty();
            if (aHasDate != bHasDate) {
                return aHasDate;
            }
            return a.due() < b.due();
        });
    return tasks;
}
