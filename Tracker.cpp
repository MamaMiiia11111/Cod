#include "Tracker.h"
 
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
 
#include "Game.h"
#include "Movie.h"
#include "Series.h"
 
namespace {
 
std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> parts;
    std::string item;
    std::istringstream stream(s);
    while (std::getline(stream, item, delim)) parts.push_back(item);
    return parts;
}
 
// Разделитель полей '|' не должен попасть внутрь текста
std::string clean(std::string s) {
    for (char& c : s) {
        if (c == '|' || c == '\n' || c == '\r') c = '/';
    }
    return s;
}
 
} // namespace
 
void Tracker::checkIndex(size_t index) const {
    if (index >= activities.size()) {
        throw std::out_of_range("Нет активности с таким номером!");
    }
}
 
void Tracker::addActivity(std::unique_ptr<Activity> activity) {
    if (!activity) throw std::invalid_argument("Пустая активность!");
    activities.push_back(std::move(activity));
}
 
void Tracker::removeActivity(size_t index) {
    checkIndex(index);
    activities.erase(activities.begin() + static_cast<std::ptrdiff_t>(index));
}
 
size_t Tracker::count() const { return activities.size(); }
 
const Activity& Tracker::at(size_t index) const {
    checkIndex(index);
    return *activities[index];
}
 
void Tracker::logSession(size_t index, int minutes, const std::string& date) {
    checkIndex(index);
    if (!isValidDate(date)) throw std::invalid_argument("Неверная дата! Нужен формат ГГГГ-ММ-ДД.");
    activities[index]->logTime(minutes); // бросит исключение при minutes <= 0
    sessions.push_back({date, activities[index]->getTitle(), minutes});
}
 
void Tracker::logEpisodes(size_t index, int episodes, const std::string& date) {
    checkIndex(index);
    if (!isValidDate(date)) throw std::invalid_argument("Неверная дата! Нужен формат ГГГГ-ММ-ДД.");
    Series* series = dynamic_cast<Series*>(activities[index].get());
    if (!series) throw std::invalid_argument("Серии можно отмечать только у сериала!");
    int before = series->getTotalTimeMinutes();
    series->logEpisodes(episodes);
    int added = series->getTotalTimeMinutes() - before;
    sessions.push_back({date, series->getTitle(), added});
}
 
void Tracker::setDailyLimit(int minutes) {
    if (minutes < 0) throw std::invalid_argument("Лимит не может быть отрицательным!");
    dailyLimitMinutes = minutes;
}
 
int Tracker::getDailyLimit() const { return dailyLimitMinutes; }
 
int Tracker::minutesOn(const std::string& date) const {
    int sum = 0;
    for (const Session& s : sessions) {
        if (s.date == date) sum += s.minutes;
    }
    return sum;
}
 
bool Tracker::isLimitExceeded(const std::string& date) const {
    return dailyLimitMinutes > 0 && minutesOn(date) > dailyLimitMinutes;
}
 
int Tracker::totalMinutes() const {
    int sum = 0;
    for (const auto& a : activities) sum += a->getTotalTimeMinutes();
    return sum;
}
 
std::map<std::string, int> Tracker::minutesByType() const {
    std::map<std::string, int> result;
    for (const auto& a : activities) result[a->getType()] += a->getTotalTimeMinutes();
    return result;
}
 
std::map<std::string, int> Tracker::minutesByGenre() const {
    std::map<std::string, int> result;
    for (const auto& a : activities) result[a->getGenre()] += a->getTotalTimeMinutes();
    return result;
}
 
std::vector<const Activity*> Tracker::top(size_t n) const {
    std::vector<const Activity*> list;
    for (const auto& a : activities) list.push_back(a.get());
    std::stable_sort(list.begin(), list.end(), [](const Activity* x, const Activity* y) {
        return x->getTotalTimeMinutes() > y->getTotalTimeMinutes();
    });
    if (list.size() > n) list.resize(n);
    return list;
}
 
std::vector<std::pair<std::string, int>> Tracker::lastDays(int n) const {
    std::vector<std::pair<std::string, int>> result;
    std::time_t now = std::time(nullptr);
    for (int i = n - 1; i >= 0; --i) {
        std::string date = formatDate(now - static_cast<std::time_t>(i) * 24 * 60 * 60);
        result.emplace_back(date, minutesOn(date));
    }
    return result;
}
 
// ---------- Работа с файлами ----------
 
void Tracker::save(const std::string& prefix) const {
    std::ofstream act(prefix + "activities.txt");
    if (!act) throw std::runtime_error("Не удалось записать activities.txt");
    for (const auto& a : activities) {
        if (const Game* g = dynamic_cast<const Game*>(a.get())) {
            act << "GAME|" << clean(g->getTitle()) << '|' << clean(g->getGenre()) << '|'
                << g->getTotalTimeMinutes() << '|' << clean(g->getPlatform()) << '|'
                << g->getEstimatedTotalTimeHours() << '\n';
        } else if (const Movie* m = dynamic_cast<const Movie*>(a.get())) {
            act << "MOVIE|" << clean(m->getTitle()) << '|' << clean(m->getGenre()) << '|'
                << m->getTotalTimeMinutes() << '|' << m->getDurationMinutes() << '\n';
        } else if (const Series* s = dynamic_cast<const Series*>(a.get())) {
            act << "SERIES|" << clean(s->getTitle()) << '|' << clean(s->getGenre()) << '|'
                << s->getTotalTimeMinutes() << '|' << s->getTotalEpisodes() << '|'
                << s->getWatchedEpisodes() << '|' << s->getEpisodeDuration() << '\n';
        }
    }
 
    std::ofstream ses(prefix + "sessions.txt");
    if (!ses) throw std::runtime_error("Не удалось записать sessions.txt");
    for (const Session& s : sessions) {
        ses << s.date << '|' << clean(s.title) << '|' << s.minutes << '\n';
    }
 
    std::ofstream set(prefix + "settings.txt");
    if (!set) throw std::runtime_error("Не удалось записать settings.txt");
    set << dailyLimitMinutes << '\n';
}
 
void Tracker::load(const std::string& prefix) {
    activities.clear();
    sessions.clear();
    dailyLimitMinutes = 0;
 
    std::ifstream act(prefix + "activities.txt");
    std::string line;
    while (act && std::getline(act, line)) {
        if (line.empty()) continue;
        std::vector<std::string> f = split(line, '|');
        try {
            if (f[0] == "GAME" && f.size() >= 6) {
                activities.push_back(std::make_unique<Game>(
                    f[1], f[2], f[4], std::stoi(f[5]), std::stoi(f[3])));
            } else if (f[0] == "MOVIE" && f.size() >= 5) {
                activities.push_back(std::make_unique<Movie>(
                    f[1], f[2], std::stoi(f[4]), std::stoi(f[3])));
            } else if (f[0] == "SERIES" && f.size() >= 7) {
                activities.push_back(std::make_unique<Series>(
                    f[1], f[2], std::stoi(f[4]), std::stoi(f[6]), std::stoi(f[5]), std::stoi(f[3])));
            }
        } catch (const std::exception&) {
            // повреждённая строка пропускается
        }
    }
 
    std::ifstream ses(prefix + "sessions.txt");
    while (ses && std::getline(ses, line)) {
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 3) continue;
        try {
            sessions.push_back({f[0], f[1], std::stoi(f[2])});
        } catch (const std::exception&) {
        }
    }
 
    std::ifstream set(prefix + "settings.txt");
    int limit = 0;
    if (set >> limit && limit >= 0) dailyLimitMinutes = limit;
}
 
// ---------- Даты ----------
 
std::string Tracker::formatDate(std::time_t t) {
    char buf[16];
    std::tm* tm = std::localtime(&t);
    std::strftime(buf, sizeof(buf), "%Y-%m-%d", tm);
    return buf;
}
 
std::string Tracker::today() { return formatDate(std::time(nullptr)); }
 
bool Tracker::isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
    }
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}
