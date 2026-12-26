#ifndef MOVIE_H
#define MOVIE_H
 
#include "Activity.h"
 
// ООП: НАСЛЕДОВАНИЕ
class Movie : public Activity {
private:
    int durationMinutes; // Длительность фильма
 
public:
    Movie(const std::string& title, const std::string& genre, int durationMinutes, int totalTimeMinutes = 0);
 
    int getDurationMinutes() const;
    void setDurationMinutes(int duration);
 
    // ПОЛИМОРФИЗМ
    std::string getInfo() const override;
    double getCompletionPercent() const override;
    std::string getType() const override;
};
 
#endif
