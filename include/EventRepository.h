#ifndef EVENT_REPOSITORY_H
#define EVENT_REPOSITORY_H

#include "IEventRepository.h"
#include "Database.h"

class EventRepository : public IEventRepository {
private:
    Database* db;

public:
    EventRepository(Database* db);
    
    std::vector<CareEvent> findByPlant(int plantId) override;
    void save(CareEvent& event) override;
    std::vector<CareEvent> findOverdue() override;
    CareEvent getLastEvent(int plantId, CareType type) override;
};

#endif // EVENT_REPOSITORY_H
