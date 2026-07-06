#ifndef PLANT_REPOSITORY_H
#define PLANT_REPOSITORY_H

#include "IPlantRepository.h"
#include "Database.h"

class PlantRepository : public IPlantRepository {
private:
    Database* db;

public:
    PlantRepository(Database* db);
    
    Plant findById(int id) override;
    std::vector<Plant> findAll() override;
    void save(Plant& plant) override;
    void remove(int id) override;
};

#endif // PLANT_REPOSITORY_H
