#ifndef TRACKER_H
#define TRACKER_H
 
#include <ctime>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>
 
#include "Activity.h"
 
// Запись об одной сессии (для статистики по дням и контроля лимита)
struct Session {
    std::string date;   // формат ГГГГ-ММ-ДД
    std::string title;
    int minutes;
};
 
// Управляющий класс: хранит активности и журнал сессий,
// считает статистику, следит за дневным лимитом, сохраняет данные в файлы.
class Tracker {
private:
    std::vector<std::unique_ptr<Activity>> activities;
    std::vector<Session> sessions;
    int dailyLimitMinutes = 0; // 0 = лимит не задан
 
    void checkIndex(size_t index) const;
 
public:
    // Управление списком
    void addActivity(std::unique_ptr<Activity> activity);
    void removeActivity(size_t index);
    size_t count() const;
    const Activity& at(size_t index) const;
 
    // Учёт времени
    void logSession(size_t index, int minutes, const std::string& date);
    void logEpisodes(size_t index, int episodes, const std::string& date);
 
    // Лимит
    void setDailyLimit(int minutes);
    int getDailyLimit() const;
    int minutesOn(const std::string& date) const;
    bool isLimitExceeded(const std::string& date) const;
 
    // Статистика
    int totalMinutes() const;
    std::map<std::string, int> minutesByType() const;
    std::map<std::string, int> minutesByGenre() const;
    std::vector<const Activity*> top(size_t n) const;
    std::vector<std::pair<std::string, int>> lastDays(int n) const;
 
    // Файлы: activities.txt, sessions.txt, settings.txt
    void save(const std::string& prefix = "") const;
    void load(const std::string& prefix = "");
 
    // Даты
    static std::string formatDate(std::time_t t);
    static std::string today();
    static bool isValidDate(const std::string& date);
};
 
#endif
