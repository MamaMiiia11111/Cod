#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
 
#include "Game.h"
#include "Movie.h"
#include "Series.h"
#include "Tracker.h"
 
#ifdef _WIN32
#include <windows.h>
#endif
 
// Бросается, когда ввод закончился (Ctrl+Z / Ctrl+D)
struct InputClosed {};
 
namespace {
 
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    return line;
}
 
int readInt(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos == line.size()) return value;
        } catch (const std::exception&) {
        }
        std::cout << "Введите целое число.\n";
    }
}
 
std::string readDate() {
    while (true) {
        std::string line = readLine("Дата (ГГГГ-ММ-ДД, Enter = сегодня): ");
        if (line.empty()) return Tracker::today();
        if (Tracker::isValidDate(line)) return line;
        std::cout << "Неверный формат даты.\n";
    }
}
 
std::string fmt(int minutes) {
    return std::to_string(minutes / 60) + "ч " + std::to_string(minutes % 60) + "мин";
}
 
void printList(const Tracker& tracker) {
    if (tracker.count() == 0) {
        std::cout << "Список пуст.\n";
        return;
    }
    for (size_t i = 0; i < tracker.count(); ++i) {
        std::cout << (i + 1) << ". " << tracker.at(i) << "\n"; // перегруженный operator<<
    }
}
 
// Возвращает индекс выбранной активности
size_t selectActivity(const Tracker& tracker) {
    if (tracker.count() == 0) throw std::runtime_error("Список пуст — сначала добавьте активность.");
    printList(tracker);
    int number = readInt("Номер: ");
    if (number < 1 || static_cast<size_t>(number) > tracker.count()) {
        throw std::out_of_range("Нет активности с таким номером!");
    }
    return static_cast<size_t>(number - 1);
}
 
void addGame(Tracker& tracker) {
    std::string title = readLine("Название: ");
    std::string genre = readLine("Жанр: ");
    std::string platform = readLine("Платформа (Enter = PC): ");
    int hours = readInt("Примерное время прохождения, часов: ");
    tracker.addActivity(std::make_unique<Game>(title, genre, platform, hours));
    std::cout << "Игра добавлена.\n";
}
 
void addMovie(Tracker& tracker) {
    std::string title = readLine("Название: ");
    std::string genre = readLine("Жанр: ");
    int duration = readInt("Длительность, минут: ");
    tracker.addActivity(std::make_unique<Movie>(title, genre, duration));
    std::cout << "Фильм добавлен.\n";
}
 
void addSeries(Tracker& tracker) {
    std::string title = readLine("Название: ");
    std::string genre = readLine("Жанр: ");
    int episodes = readInt("Всего серий: ");
    int duration = readInt("Длительность одной серии, минут: ");
    tracker.addActivity(std::make_unique<Series>(title, genre, episodes, duration));
    std::cout << "Сериал добавлен.\n";
}
 
void warnIfLimitExceeded(const Tracker& tracker, const std::string& date) {
    if (tracker.isLimitExceeded(date)) {
        std::cout << "ВНИМАНИЕ: дневной лимит превышен! За " << date << ": "
                  << fmt(tracker.minutesOn(date)) << " при лимите "
                  << fmt(tracker.getDailyLimit()) << ".\n";
    }
}
 
void logSession(Tracker& tracker) {
    size_t index = selectActivity(tracker);
    std::string date;
    if (dynamic_cast<const Series*>(&tracker.at(index))) {
        std::cout << "1. Отметить серии\n2. Ввести минуты вручную\n";
        int mode = readInt("Выбор: ");
        if (mode == 1) {
            int episodes = readInt("Сколько серий просмотрено: ");
            date = readDate();
            tracker.logEpisodes(index, episodes, date);
            std::cout << "Серии записаны.\n";
            warnIfLimitExceeded(tracker, date);
            return;
        }
    }
    int minutes = readInt("Длительность сессии, минут: ");
    date = readDate();
    tracker.logSession(index, minutes, date);
    std::cout << "Сессия записана.\n";
    warnIfLimitExceeded(tracker, date);
}
 
void printBar(const std::string& label, int minutes, int maxMinutes) {
    const int width = 30;
    int len = maxMinutes > 0 ? minutes * width / maxMinutes : 0;
    std::cout << "  " << label << " | " << std::string(static_cast<size_t>(len), '#')
              << ' ' << fmt(minutes) << "\n";
}
 
void showStats(const Tracker& tracker) {
    if (tracker.count() == 0) {
        std::cout << "Данных пока нет.\n";
        return;
    }
    std::cout << "\n=== СТАТИСТИКА ===\n";
    std::cout << "Всего времени: " << fmt(tracker.totalMinutes()) << "\n";
 
    std::cout << "\nПо типам:\n";
    for (const auto& [type, minutes] : tracker.minutesByType()) {
        std::cout << "  " << type << ": " << fmt(minutes) << "\n";
    }
 
    std::cout << "\nПо жанрам:\n";
    for (const auto& [genre, minutes] : tracker.minutesByGenre()) {
        std::cout << "  " << genre << ": " << fmt(minutes) << "\n";
    }
 
    std::cout << "\nТоп-5 по времени:\n";
    int place = 1;
    for (const Activity* a : tracker.top(5)) {
        std::cout << "  " << place++ << ". " << a->getTitle() << " (" << a->getType() << ") — "
                  << fmt(a->getTotalTimeMinutes()) << "\n";
    }
 
    std::cout << "\nПоследние 7 дней:\n";
    auto days = tracker.lastDays(7);
    int maxMinutes = 0;
    for (const auto& d : days) maxMinutes = std::max(maxMinutes, d.second);
    for (const auto& d : days) printBar(d.first, d.second, maxMinutes);
 
    std::string today = Tracker::today();
    std::cout << "\nСегодня: " << fmt(tracker.minutesOn(today));
    if (tracker.getDailyLimit() > 0) {
        std::cout << " из " << fmt(tracker.getDailyLimit());
    } else {
        std::cout << " (лимит не задан)";
    }
    std::cout << "\n";
    warnIfLimitExceeded(tracker, today);
}
 
void setLimit(Tracker& tracker) {
    std::cout << "Текущий лимит: "
              << (tracker.getDailyLimit() > 0 ? fmt(tracker.getDailyLimit()) : "не задан") << "\n";
    int minutes = readInt("Новый лимит в минутах на день (0 = без лимита): ");
    tracker.setDailyLimit(minutes);
    std::cout << "Лимит сохранён.\n";
}
 
void removeActivity(Tracker& tracker) {
    size_t index = selectActivity(tracker);
    tracker.removeActivity(index);
    std::cout << "Удалено.\n";
}
 
void printMenu() {
    std::cout << "\n=== УЧЁТ ВРЕМЕНИ: ИГРЫ И СЕРИАЛЫ ===\n"
                 "1. Добавить игру\n"
                 "2. Добавить фильм\n"
                 "3. Добавить сериал\n"
                 "4. Показать список\n"
                 "5. Записать сессию\n"
                 "6. Статистика\n"
                 "7. Дневной лимит\n"
                 "8. Удалить\n"
                 "0. Выход\n";
}
 
} // namespace
 
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
 
    Tracker tracker;
    try {
        tracker.load();
    } catch (const std::exception& e) {
        std::cout << "Не удалось загрузить данные: " << e.what() << "\n";
    }
 
    bool running = true;
    while (running) {
        try {
            printMenu();
            int choice = readInt("Выбор: ");
            switch (choice) {
                case 1: addGame(tracker); break;
                case 2: addMovie(tracker); break;
                case 3: addSeries(tracker); break;
                case 4: printList(tracker); break;
                case 5: logSession(tracker); break;
                case 6: showStats(tracker); break;
                case 7: setLimit(tracker); break;
                case 8: removeActivity(tracker); break;
                case 0: running = false; break;
                default: std::cout << "Нет такого пункта.\n";
            }
            tracker.save(); // автосохранение после каждого действия
        } catch (const InputClosed&) {
            running = false;
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
 
    try {
        tracker.save();
    } catch (const std::exception& e) {
        std::cout << "Ошибка сохранения: " << e.what() << "\n";
    }
    std::cout << "До встречи!\n";
    return 0;
}
