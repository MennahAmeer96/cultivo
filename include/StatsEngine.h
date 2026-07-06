#ifndef STATS_ENGINE_H
#define STATS_ENGINE_H

#include "IPlantRepository.h"
#include "IEventRepository.h"
#include <string>
#include <vector>

class StatsEngine {
private:
    IPlantRepository* plantRepo;
    IEventRepository* eventRepo;

public:
    StatsEngine(IPlantRepository* plantRepo, IEventRepository* eventRepo);
    
    int getTotalPlants();
    Plant getMostNeglectedPlant();
    float getCareFrequency(int plantId);
    std::string getSummary();
};

#endif // STATS_ENGINE_H
