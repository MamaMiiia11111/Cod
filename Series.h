#ifndef SERIES_H
#define SERIES_H
 
#include "Activity.h"
 
class Series : public Activity {
private:
    int totalEpisodes;
    int watchedEpisodes;
    int episodeDuration;
 
public:
    Series(const std::string& title, const std::string& genre, int totalEpisodes,
           int episodeDuration = 45, int watchedEpisodes = 0, int totalTimeMinutes = 0);
 
    int getTotalEpisodes() const;
    int getWatchedEpisodes() const;
    int getEpisodeDuration() const;
 
    void setTotalEpisodes(int total);
    void setWatchedEpisodes(int watched);
    void setEpisodeDuration(int minutes);
 
    // Дополнительный метод логирования серий
    void logEpisodes(int count);
 
    // ПОЛИМОРФИЗМ
    std::string getInfo() const override;
    double getCompletionPercent() const override;
    std::string getType() const override;
};
 
#endif
