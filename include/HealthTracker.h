#ifndef HEALTH_TRACKER_H
#define HEALTH_TRACKER_H

#include "HealthLog.h"
#include "IEventRepository.h"
#include "Database.h"
#include <vector>
#include <string>

class HealthTracker {
private:
    Database* db;
    IEventRepository* eventRepo;

public:
    HealthTracker(Database* db, IEventRepository* eventRepo);
    
    void logHealth(int plantId, HealthStatus status, std::string note);
    std::vector<HealthLog> getHealthHistory(int plantId);
    float getHealthScore(int plantId);
};

#endif // HEALTH_TRACKER_H
