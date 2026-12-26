#include "Game.h"
#include <sstream>
#include <iomanip>
 
Game::Game(const std::string& title, const std::string& genre, const std::string& platform,
           int estimatedTotalTimeHours, int totalTimeMinutes)
    : Activity(title, genre, totalTimeMinutes) {
    setPlatform(platform);
    setEstimatedTotalTimeHours(estimatedTotalTimeHours);
}
 
std::string Game::getPlatform() const { return platform; }
int Game::getEstimatedTotalTimeHours() const { return estimatedTotalTimeHours; }
 
void Game::setPlatform(const std::string& platform) {
    this->platform = platform.empty() ? "PC" : platform;
}
 
void Game::setEstimatedTotalTimeHours(int hours) {
    if (hours < 0) {
        throw std::invalid_argument("Примерное время прохождения не может быть отрицательным!");
    }
    this->estimatedTotalTimeHours = hours;
}
 
// Переопределение виртуальных методов (ПОЛИМОРФИЗМ)
std::string Game::getInfo() const {
    std::ostringstream oss;
    oss << title << " | Жанр: " << genre << " | Платформа: " << platform
        << " | Сыграно: " << (totalTimeMinutes / 60) << "ч " << (totalTimeMinutes % 60) << "мин"
        << " | Прогресс: " << std::fixed << std::setprecision(1) << getCompletionPercent() << "%";
    return oss.str();
}
 
double Game::getCompletionPercent() const {
    if (estimatedTotalTimeHours <= 0) return 0.0;
    double playedHours = totalTimeMinutes / 60.0;
    double percent = (playedHours / estimatedTotalTimeHours) * 100.0;
    return percent > 100.0 ? 100.0 : percent; // Не больше 100%
}
 
std::string Game::getType() const { return "Игра"; }
