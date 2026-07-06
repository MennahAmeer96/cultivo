#ifndef REMINDER_ENGINE_H
#define REMINDER_ENGINE_H

#include "CareScheduler.h"
#include <string>
#include <vector>

class ReminderEngine {
private:
    CareScheduler* scheduler;

public:
    ReminderEngine(CareScheduler* scheduler);
    
    std::vector<std::string> checkOverdue();
    std::vector<std::string> getUpcomingThisWeek();
};

#endif // REMINDER_ENGINE_H
