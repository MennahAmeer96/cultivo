#ifndef PLANT_H
#define PLANT_H

#include <string>

class Plant {
private:
    int id;
    std::string name;
    std::string species;
    std::string location;
    int watering_days;
    int fertilizing_days;
    std::string notes;
    std::string created_at;

public:
    Plant();
    Plant(int id, std::string name, std::string species, std::string location,
          int watering_days, int fertilizing_days, std::string notes, std::string created_at);

    // Getters
    int getId() const;
    std::string getName() const;
    std::string getSpecies() const;
    std::string getLocation() const;
    int getWateringDays() const;
    int getFertilizingDays() const;
    std::string getNotes() const;
    std::string getCreatedAt() const;

    // Setters
    void setId(int newId);
    void setName(const std::string& newName);
    void setSpecies(const std::string& newSpecies);
    void setLocation(const std::string& newLocation);
    void setWateringDays(int newDays);
    void setFertilizingDays(int newDays);
    void setNotes(const std::string& newNotes);
    void setCreatedAt(const std::string& newDate);
};

#endif // PLANT_H
