#ifndef GAME_H
#define GAME_H
 
#include "Activity.h"
 
class Game : public Activity {
private:
    std::string platform;
    int estimatedTotalTimeHours;
 
public:
    Game(const std::string& title, const std::string& genre, const std::string& platform,
         int estimatedTotalTimeHours, int totalTimeMinutes = 0);
 
    std::string getPlatform() const;
    int getEstimatedTotalTimeHours() const;
 
    void setPlatform(const std::string& platform);
    void setEstimatedTotalTimeHours(int hours);
 
    std::string getInfo() const override;
    double getCompletionPercent() const override;
    std::string getType() const override;
};
 
#endif
