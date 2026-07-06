#include "StatsEngine.h"
#include <sstream>
#include <ctime>
#include <iomanip>

StatsEngine::StatsEngine(IPlantRepository* plantRepo, IEventRepository* eventRepo)
    : plantRepo(plantRepo), eventRepo(eventRepo) {}

int StatsEngine::getTotalPlants() {
    return plantRepo->findAll().size();
}

Plant StatsEngine::getMostNeglectedPlant() {
    std::vector<Plant> plants = plantRepo->findAll();
    if (plants.empty()) return Plant();
    
    Plant mostNeglected = plants[0];
    time_t oldestTime = time(0); // Current time
    
    for (const auto& p : plants) {
        CareEvent lastWatering = eventRepo->getLastEvent(p.getId(), CareType::WATERING);
        if (lastWatering.getId() == 0) {
            return p; // Never watered, most neglected
        }
        
        std::tm t = {};
        std::istringstream ss(lastWatering.getDoneAt());
        ss >> std::get_time(&t, "%Y-%m-%d %H:%M:%S");
        time_t eventTime = std::mktime(&t);
        
        if (eventTime < oldestTime) {
            oldestTime = eventTime;
            mostNeglected = p;
        }
    }
    return mostNeglected;
}

float StatsEngine::getCareFrequency(int plantId) {
    std::vector<CareEvent> events = eventRepo->findByPlant(plantId);
    if (events.empty()) return 0.0f;
    
    // Calculate times per week
    std::tm first_t = {};
    std::istringstream first_ss(events.back().getDoneAt()); // oldest event
    first_ss >> std::get_time(&first_t, "%Y-%m-%d %H:%M:%S");
    time_t firstTime = std::mktime(&first_t);
    
    time_t now = time(0);
    double seconds = difftime(now, firstTime);
    double weeks = seconds / (60 * 60 * 24 * 7);
    
    if (weeks <= 0) return events.size(); // Edge case
    
    return events.size() / weeks;
}

std::string StatsEngine::getSummary() {
    std::ostringstream ss;
    ss << "=== Cultivo Statistics ===\n";
    ss << "Total Plants: " << getTotalPlants() << "\n";
    
    Plant neglected = getMostNeglectedPlant();
    if (neglected.getId() != 0) {
        ss << "Most Neglected Plant: " << neglected.getName() << "\n";
    }
    
    ss << "==========================";
    return ss.str();
}
