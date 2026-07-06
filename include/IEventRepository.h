#ifndef IEVENT_REPOSITORY_H
#define IEVENT_REPOSITORY_H

#include "CareEvent.h"
#include <vector>

class IEventRepository {
public:
    virtual ~IEventRepository() = default;
    
    virtual std::vector<CareEvent> findByPlant(int plantId) = 0;
    virtual void save(CareEvent& event) = 0;
    virtual std::vector<CareEvent> findOverdue() = 0;
    virtual CareEvent getLastEvent(int plantId, CareType type) = 0;
};

#endif // IEVENT_REPOSITORY_H
