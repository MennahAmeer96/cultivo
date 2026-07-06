#ifndef CARE_EVENT_H
#define CARE_EVENT_H

#include "CareType.h"
#include <string>

class CareEvent {
private:
    int id;
    int plant_id;
    CareType type;
    std::string done_at;
    std::string note;

public:
    CareEvent();
    CareEvent(int id, int plant_id, CareType type, std::string done_at, std::string note);

    // Getters
    int getId() const;
    int getPlantId() const;
    CareType getType() const;
    std::string getDoneAt() const;
    std::string getNote() const;

    // Setters
    void setId(int newId);
    void setPlantId(int newPlantId);
    void setType(CareType newType);
    void setDoneAt(const std::string& newDate);
    void setNote(const std::string& newNote);
};

#endif // CARE_EVENT_H
