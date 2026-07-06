#include "EventRepository.h"
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <stdexcept>

EventRepository::EventRepository(Database* db) : db(db) {}

std::vector<CareEvent> EventRepository::findByPlant(int plantId) {
    std::vector<CareEvent> events;
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement("SELECT * FROM care_events WHERE plant_id = ? ORDER BY done_at DESC")
        );
        pstmt->setInt(1, plantId);
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        
        while (res->next()) {
            events.push_back(CareEvent(
                res->getInt("id"),
                res->getInt("plant_id"),
                stringToCareType(res->getString("type")),
                res->getString("done_at"),
                res->getString("note")
            ));
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in findByPlant: ") + e.what());
    }
    return events;
}

void EventRepository::save(CareEvent& event) {
    try {
        if (event.getId() == 0) {
            std::unique_ptr<sql::PreparedStatement> pstmt(
                db->getConnection()->prepareStatement(
                    "INSERT INTO care_events (plant_id, type, note) VALUES (?, ?, ?)"
                )
            );
            pstmt->setInt(1, event.getPlantId());
            pstmt->setString(2, careTypeToString(event.getType()));
            pstmt->setString(3, event.getNote());
            
            pstmt->executeUpdate();
            
            std::unique_ptr<sql::PreparedStatement> idStmt(
                db->getConnection()->prepareStatement("SELECT LAST_INSERT_ID()")
            );
            std::unique_ptr<sql::ResultSet> idRes(idStmt->executeQuery());
            if (idRes->next()) {
                event.setId(idRes->getInt(1));
            }
        } else {
            std::unique_ptr<sql::PreparedStatement> pstmt(
                db->getConnection()->prepareStatement(
                    "UPDATE care_events SET plant_id = ?, type = ?, note = ? WHERE id = ?"
                )
            );
            pstmt->setInt(1, event.getPlantId());
            pstmt->setString(2, careTypeToString(event.getType()));
            pstmt->setString(3, event.getNote());
            pstmt->setInt(4, event.getId());
            
            pstmt->executeUpdate();
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in save: ") + e.what());
    }
}

std::vector<CareEvent> EventRepository::findOverdue() {
    std::vector<CareEvent> overdue;
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement(
                "SELECT r.id, r.plant_id, r.care_type as type, r.due_date as done_at, '' as note "
                "FROM reminders r WHERE r.is_done = 0 AND r.due_date < CURDATE()"
            )
        );
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        while (res->next()) {
            overdue.push_back(CareEvent(
                res->getInt("id"),
                res->getInt("plant_id"),
                stringToCareType(res->getString("type")),
                res->getString("done_at"),
                ""
            ));
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in findOverdue: ") + e.what());
    }
    return overdue;
}

CareEvent EventRepository::getLastEvent(int plantId, CareType type) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement(
                "SELECT * FROM care_events WHERE plant_id = ? AND type = ? ORDER BY done_at DESC LIMIT 1"
            )
        );
        pstmt->setInt(1, plantId);
        pstmt->setString(2, careTypeToString(type));
        
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        if (res->next()) {
            return CareEvent(
                res->getInt("id"),
                res->getInt("plant_id"),
                stringToCareType(res->getString("type")),
                res->getString("done_at"),
                res->getString("note")
            );
        } else {
            return CareEvent(); // Return empty event
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in getLastEvent: ") + e.what());
    }
}
