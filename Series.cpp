#include "Series.h"
#include <sstream>
#include <iomanip>
 
Series::Series(const std::string& title, const std::string& genre, int totalEpisodes,
               int episodeDuration, int watchedEpisodes, int totalTimeMinutes)
    : Activity(title, genre, totalTimeMinutes) {
    setEpisodeDuration(episodeDuration);
    setTotalEpisodes(totalEpisodes);
    setWatchedEpisodes(watchedEpisodes);
}
 
int Series::getTotalEpisodes() const { return totalEpisodes; }
int Series::getWatchedEpisodes() const { return watchedEpisodes; }
int Series::getEpisodeDuration() const { return episodeDuration; }
 
void Series::setEpisodeDuration(int minutes) {
    if (minutes <= 0) {
        throw std::invalid_argument("Длительность серии должна быть больше 0!");
    }
    this->episodeDuration = minutes;
}
 
void Series::setTotalEpisodes(int total) {
    if (total <= 0) {
        throw std::invalid_argument("Количество серий должно быть больше 0!");
    }
    this->totalEpisodes = total;
}
 
void Series::setWatchedEpisodes(int watched) {
    if (watched < 0 || watched > totalEpisodes) {
        throw std::invalid_argument("Некорректное количество просмотренных серий!");
    }
    this->watchedEpisodes = watched;
}
 
void Series::logEpisodes(int count) {
    if (count <= 0) {
        throw std::invalid_argument("Число серий должно быть больше 0!");
    }
    if (watchedEpisodes + count > totalEpisodes) {
        throw std::invalid_argument("Нельзя просмотреть больше серий, чем есть в сериале!");
    }
    watchedEpisodes += count;
    logTime(count * episodeDuration); // Автоматически добавляем время
}
 
std::string Series::getInfo() const {
    std::ostringstream oss;
    oss << title << " | Жанр: " << genre << " | Просмотрено: " << watchedEpisodes
        << "/" << totalEpisodes << " серий | Общее время: " << totalTimeMinutes << " мин"
        << " | Прогресс: " << std::fixed << std::setprecision(1) << getCompletionPercent() << "%";
    return oss.str();
}
 
double Series::getCompletionPercent() const {
    if (totalEpisodes <= 0) return 0.0;
    return (static_cast<double>(watchedEpisodes) / totalEpisodes) * 100.0;
}
 
std::string Series::getType() const { return "Сериал"; }
