#include "HealthLog.h"

HealthLog::HealthLog() : id(0), plant_id(0), status(HealthStatus::GOOD) {}

HealthLog::HealthLog(int id, int plant_id, HealthStatus status, std::string note, std::string logged_at)
    : id(id), plant_id(plant_id), status(status), note(std::move(note)), logged_at(std::move(logged_at)) {}

int HealthLog::getId() const { return id; }
int HealthLog::getPlantId() const { return plant_id; }
HealthStatus HealthLog::getStatus() const { return status; }
std::string HealthLog::getNote() const { return note; }
std::string HealthLog::getLoggedAt() const { return logged_at; }

void HealthLog::setId(int newId) { id = newId; }
void HealthLog::setPlantId(int newPlantId) { plant_id = newPlantId; }
void HealthLog::setStatus(HealthStatus newStatus) { status = newStatus; }
void HealthLog::setNote(const std::string& newNote) { note = newNote; }
void HealthLog::setLoggedAt(const std::string& newDate) { logged_at = newDate; }
