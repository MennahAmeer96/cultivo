#include "CareScheduler.h"
#include <ctime>
#include <iomanip>
#include <sstream>

CareScheduler::CareScheduler(IPlantRepository* plantRepo, IEventRepository* eventRepo)
    : plantRepo(plantRepo), eventRepo(eventRepo) {}

std::string CareScheduler::calculateNextDate(const std::string& lastDate, int daysToAdd) {
    if (lastDate.empty()) return "N/A";
    
    std::tm t = {};
    std::istringstream ss(lastDate);
    ss >> std::get_time(&t, "%Y-%m-%d %H:%M:%S");
    
    time_t timeObj = std::mktime(&t);
    timeObj += daysToAdd * 24 * 60 * 60;
    
    std::tm* nextT = std::localtime(&timeObj);
    std::ostringstream nextSs;
    nextSs << std::put_time(nextT, "%Y-%m-%d");
    return nextSs.str();
}

std::string CareScheduler::getNextWateringDate(int plantId) {
    Plant p = plantRepo->findById(plantId);
    CareEvent lastEvent = eventRepo->getLastEvent(plantId, CareType::WATERING);
    
    if (lastEvent.getId() == 0) {
        // No event logged, due today/now
        time_t now = time(0);
        std::tm* current = std::localtime(&now);
        std::ostringstream ss;
        ss << std::put_time(current, "%Y-%m-%d");
        return ss.str();
    }
    
    return calculateNextDate(lastEvent.getDoneAt(), p.getWateringDays());
}

std::string CareScheduler::getNextFertilizingDate(int plantId) {
    Plant p = plantRepo->findById(plantId);
    CareEvent lastEvent = eventRepo->getLastEvent(plantId, CareType::FERTILIZING);
    
    if (lastEvent.getId() == 0) {
        time_t now = time(0);
        std::tm* current = std::localtime(&now);
        std::ostringstream ss;
        ss << std::put_time(current, "%Y-%m-%d");
        return ss.str();
    }
    
    return calculateNextDate(lastEvent.getDoneAt(), p.getFertilizingDays());
}

std::vector<std::pair<Plant, std::string>> CareScheduler::getDueToday() {
    std::vector<std::pair<Plant, std::string>> due;
    std::vector<Plant> plants = plantRepo->findAll();
    
    time_t now = time(0);
    std::tm* current = std::localtime(&now);
    std::ostringstream ss;
    ss << std::put_time(current, "%Y-%m-%d");
    std::string today = ss.str();
    
    for (const auto& p : plants) {
        std::string nextWatering = getNextWateringDate(p.getId());
        if (nextWatering <= today && nextWatering != "N/A") {
            due.push_back({p, "WATERING"});
        }
        
        std::string nextFertilizing = getNextFertilizingDate(p.getId());
        if (nextFertilizing <= today && nextFertilizing != "N/A") {
            due.push_back({p, "FERTILIZING"});
        }
    }
    return due;
}

bool CareScheduler::isOverdue(int plantId, CareType type) {
    std::string nextDate;
    if (type == CareType::WATERING) {
        nextDate = getNextWateringDate(plantId);
    } else if (type == CareType::FERTILIZING) {
        nextDate = getNextFertilizingDate(plantId);
    } else {
        return false;
    }
    
    if (nextDate == "N/A") return false;
    
    time_t now = time(0);
    std::tm* current = std::localtime(&now);
    std::ostringstream ss;
    ss << std::put_time(current, "%Y-%m-%d");
    std::string today = ss.str();
    
    return nextDate < today;
}
