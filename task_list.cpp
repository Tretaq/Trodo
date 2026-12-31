#include "task_list.hpp"
#include <algorithm>
#include <vector>
#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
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

bool TaskList::save(const std::string &path) const {
    json data;
    data["next_id"] = nextId_;
    data["tasks"] = json::array();

    for (const auto& task : tasks_) {
        json item = {
            {"id", task.id()},
            {"title", task.title()},
            {"done", task.isDone()},
            {"priority", toString(task.priority())},
            {"tags", task.tags()}
        };
        if (task.due()) {
            item["due"] = *task.due();
        }

        data["tasks"].push_back(item);
    }
    const std::string tmp = path + ".tmp";
    std::ofstream out(tmp);
    if (!out) {
        return false;
    }
    out << data.dump(4);

    out.close();
    if (!out) {
        return false;
    }
    std::error_code ec;
    std::filesystem::rename(tmp,path,ec);
    return !ec;
}

 bool TaskList::load(const std::string &path) {
    if (!std::filesystem::exists(path)) {
        return true;
    }
    std::ifstream in(path);
    if (!in) {
        return false;
    }
    try {
        const json data = json::parse(in);
        std::vector<Task> loaded;

        for (const auto& item : data.at("tasks")) {
            Task t(item.at("id").get<int>(),item.at("title").get<std::string>());
            if (item.value("done", false)) {
                t.markDone();
            }
            t.setPriority(parsePriority(item.value("priority", "medium")).value_or(Priority::Medium));
            if (item.contains("due")) {
                t.setDue(item.at("due").get<std::string>());
            }
            for (const auto& tag : item.value("tags", json::array())) {
                t.addTag(tag.get<std::string>());
            }

            loaded.push_back(std::move(t));
        }
        const int parseNextId = data.at("next_id").get<int>();

        tasks_ = std::move(loaded);
        nextId_ = parseNextId;
    } catch (const json::exception&) {
        return false;
    }
    return true;
}
