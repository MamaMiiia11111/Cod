#include "Movie.h"
#include <sstream>
#include <iomanip>
 
Movie::Movie(const std::string& title, const std::string& genre, int durationMinutes, int totalTimeMinutes)
    : Activity(title, genre, totalTimeMinutes) {
    setDurationMinutes(durationMinutes);
}
 
int Movie::getDurationMinutes() const { return durationMinutes; }
 
void Movie::setDurationMinutes(int duration) {
    if (duration <= 0) {
        throw std::invalid_argument("Длительность фильма должна быть больше 0!");
    }
    this->durationMinutes = duration;
}
 
std::string Movie::getInfo() const {
    std::ostringstream oss;
    oss << title << " | Жанр: " << genre << " | Просмотр: " << totalTimeMinutes
        << "/" << durationMinutes << " мин (" << std::fixed << std::setprecision(1)
        << getCompletionPercent() << "%)";
    return oss.str();
}
 
double Movie::getCompletionPercent() const {
    if (durationMinutes <= 0) return 0.0;
    double percent = (static_cast<double>(totalTimeMinutes) / durationMinutes) * 100.0;
    return percent > 100.0 ? 100.0 : percent;
}
 
std::string Movie::getType() const { return "Фильм"; }
