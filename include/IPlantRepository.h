#ifndef IPLANT_REPOSITORY_H
#define IPLANT_REPOSITORY_H

#include "Plant.h"
#include <vector>

class IPlantRepository {
public:
    virtual ~IPlantRepository() = default;
    
    virtual Plant findById(int id) = 0;
    virtual std::vector<Plant> findAll() = 0;
    virtual void save(Plant& plant) = 0;
    virtual void remove(int id) = 0;
};

#endif // IPLANT_REPOSITORY_H
