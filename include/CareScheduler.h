#ifndef CARE_SCHEDULER_H
#define CARE_SCHEDULER_H

#include "IPlantRepository.h"
#include "IEventRepository.h"
#include <string>
#include <vector>
#include <utility>

class CareScheduler {
private:
    IPlantRepository* plantRepo;
    IEventRepository* eventRepo;

    std::string calculateNextDate(const std::string& lastDate, int daysToAdd);

public:
    CareScheduler(IPlantRepository* plantRepo, IEventRepository* eventRepo);
    
    std::string getNextWateringDate(int plantId);
    std::string getNextFertilizingDate(int plantId);
    std::vector<std::pair<Plant, std::string>> getDueToday();
    bool isOverdue(int plantId, CareType type);
};

#endif // CARE_SCHEDULER_H
