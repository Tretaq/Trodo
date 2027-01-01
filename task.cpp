#include "task.hpp"
#include <utility>
#include <cctype>
#include <ctime>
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

const std::optional<std::string> &Task::due() const {
    return due_;
}

void Task::setDue(std::optional<std::string> date) {
    due_ = std::move(date);
}

bool isValidDate(const std::string &text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    for (int i = 0 ; i < 10 ; ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    int year = std::stoi(text.substr(0,4));
    int month = std::stoi(text.substr(5,2));
    int day = std::stoi(text.substr(8,2));

    if (month < 1 || month > 12) return false;
    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month -1];
    bool isLeap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    if (month == 2 && isLeap) {
        maxDay = 29;
    }
    return  day >= 1 && day <= maxDay;
}

Priority Task::priority() const {
    return priority_;
}

void Task::setPriority(Priority  p) {
    priority_ = p;
}

std::string toString(Priority p) {
    switch (p) {
        case Priority::Low:
            return "low";
        case Priority::Medium:
            return "medium";
        case  Priority::High:
            return "high";
    }
    return "medium";
}

std::optional<Priority> parsePriority(const std::string &text) {
    if (text == "low") return Priority::Low;
    if (text == "medium") return Priority::Medium;
    if (text == "high") return Priority::High;
    return std::nullopt;
}

const std::set<std::string> &Task::tags() const {
    return tags_;
}

bool Task::addTag(const std::string &tag) {
    return tags_.insert(tag).second;// second returns bool if succeeded
}

bool Task::removeTag(const std::string &tag) {
    return tags_.erase(tag) > 0;
}

std::string todayDate() {
    std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_r(&now,&local);
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &local);
    return buffer;
}

bool Task::isOverdue(const std::string today) const {
    if (done_ || dueDate_.empty()) {
        return false;
    }
    return dueDate_ < today;
}
