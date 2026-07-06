#include "ReminderEngine.h"

ReminderEngine::ReminderEngine(CareScheduler* scheduler) : scheduler(scheduler) {}

std::vector<std::string> ReminderEngine::checkOverdue() {
    std::vector<std::string> overdueMessages;
    auto dueEvents = scheduler->getDueToday();
    
    for (const auto& item : dueEvents) {
        Plant p = item.first;
        std::string careType = item.second;
        if (scheduler->isOverdue(p.getId(), stringToCareType(careType))) {
            overdueMessages.push_back("OVERDUE: " + p.getName() + " needs " + careType);
        }
    }
    return overdueMessages;
}

std::vector<std::string> ReminderEngine::getUpcomingThisWeek() {
    std::vector<std::string> upcoming;
    auto dueEvents = scheduler->getDueToday();
    
    for (const auto& item : dueEvents) {
        Plant p = item.first;
        std::string careType = item.second;
        upcoming.push_back(p.getName() + " needs " + careType + " soon.");
    }
    return upcoming;
}
