#ifndef CLI_H
#define CLI_H

#include "IPlantRepository.h"
#include "IEventRepository.h"
#include "CareScheduler.h"
#include "ReminderEngine.h"
#include "HealthTracker.h"
#include "StatsEngine.h"

class CLI {
private:
    IPlantRepository* plantRepo;
    IEventRepository* eventRepo;
    CareScheduler* scheduler;
    ReminderEngine* reminders;
    HealthTracker* health;
    StatsEngine* stats;

    void displayMenu();
    void viewReminders();
    void logCareAction();
    void addPlant();
    void logHealthStatus();
    void viewStatistics();

public:
    CLI(IPlantRepository* pRepo, IEventRepository* eRepo, 
        CareScheduler* s, ReminderEngine* r, 
        HealthTracker* h, StatsEngine* st);
    
    void run();
};

#endif // CLI_H
