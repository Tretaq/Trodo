#pragma once
#include <string>
#include <optional>
#include <set>

enum class Priority { Low, Medium, High};

std::string toString(Priority p);
std::optional<Priority> parsePriority(const std::string& text);
bool isValidDate(const std::string& text);
std::string todayDate();

class Task {
public:
    Task(int id, std::string title );
    int id() const;
    const std::string& title() const;
    bool isDone() const;
    void markDone();
    Priority priority() const;
    void setPriority(Priority p);
    const std::optional<std::string>& due() const;
    void setDue(std::optional<std::string> date);
    const std::set<std::string>& tags() const;
    bool addTag(const std::string& tag) ;
    bool removeTag(const std::string& tag);
    bool isOverdue(const std::string today) const;
private:
    std::set<std::string> tags_;
    Priority priority_ = Priority::Medium;
    std::optional<std::string> due_;
    int id_;
    std::string title_;
    bool done_;
    std::string dueDate_;
};