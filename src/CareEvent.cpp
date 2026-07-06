#include "CareEvent.h"

CareEvent::CareEvent() : id(0), plant_id(0), type(CareType::WATERING) {}

CareEvent::CareEvent(int id, int plant_id, CareType type, std::string done_at, std::string note)
    : id(id), plant_id(plant_id), type(type), done_at(std::move(done_at)), note(std::move(note)) {}

int CareEvent::getId() const { return id; }
int CareEvent::getPlantId() const { return plant_id; }
CareType CareEvent::getType() const { return type; }
std::string CareEvent::getDoneAt() const { return done_at; }
std::string CareEvent::getNote() const { return note; }

void CareEvent::setId(int newId) { id = newId; }
void CareEvent::setPlantId(int newPlantId) { plant_id = newPlantId; }
void CareEvent::setType(CareType newType) { type = newType; }
void CareEvent::setDoneAt(const std::string& newDate) { done_at = newDate; }
void CareEvent::setNote(const std::string& newNote) { note = newNote; }
