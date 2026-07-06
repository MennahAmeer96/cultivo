#ifndef HEALTH_LOG_H
#define HEALTH_LOG_H

#include "HealthStatus.h"
#include <string>

class HealthLog {
private:
    int id;
    int plant_id;
    HealthStatus status;
    std::string note;
    std::string logged_at;

public:
    HealthLog();
    HealthLog(int id, int plant_id, HealthStatus status, std::string note, std::string logged_at);

    // Getters
    int getId() const;
    int getPlantId() const;
    HealthStatus getStatus() const;
    std::string getNote() const;
    std::string getLoggedAt() const;

    // Setters
    void setId(int newId);
    void setPlantId(int newPlantId);
    void setStatus(HealthStatus newStatus);
    void setNote(const std::string& newNote);
    void setLoggedAt(const std::string& newDate);
};

#endif // HEALTH_LOG_H
