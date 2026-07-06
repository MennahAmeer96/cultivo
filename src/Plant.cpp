#include "Plant.h"

Plant::Plant() : id(0), watering_days(7), fertilizing_days(30) {}

Plant::Plant(int id, std::string name, std::string species, std::string location,
             int watering_days, int fertilizing_days, std::string notes, std::string created_at)
    : id(id), name(std::move(name)), species(std::move(species)), location(std::move(location)),
      watering_days(watering_days), fertilizing_days(fertilizing_days),
      notes(std::move(notes)), created_at(std::move(created_at)) {}

int Plant::getId() const { return id; }
std::string Plant::getName() const { return name; }
std::string Plant::getSpecies() const { return species; }
std::string Plant::getLocation() const { return location; }
int Plant::getWateringDays() const { return watering_days; }
int Plant::getFertilizingDays() const { return fertilizing_days; }
std::string Plant::getNotes() const { return notes; }
std::string Plant::getCreatedAt() const { return created_at; }

void Plant::setId(int newId) { id = newId; }
void Plant::setName(const std::string& newName) { name = newName; }
void Plant::setSpecies(const std::string& newSpecies) { species = newSpecies; }
void Plant::setLocation(const std::string& newLocation) { location = newLocation; }
void Plant::setWateringDays(int newDays) { watering_days = newDays; }
void Plant::setFertilizingDays(int newDays) { fertilizing_days = newDays; }
void Plant::setNotes(const std::string& newNotes) { notes = newNotes; }
void Plant::setCreatedAt(const std::string& newDate) { created_at = newDate; }
