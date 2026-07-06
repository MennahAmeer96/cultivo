#include "HealthTracker.h"
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <stdexcept>

HealthTracker::HealthTracker(Database* db, IEventRepository* eventRepo) 
    : db(db), eventRepo(eventRepo) {}

void HealthTracker::logHealth(int plantId, HealthStatus status, std::string note) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement(
                "INSERT INTO health_logs (plant_id, status, note) VALUES (?, ?, ?)"
            )
        );
        pstmt->setInt(1, plantId);
        pstmt->setString(2, healthStatusToString(status));
        pstmt->setString(3, note);
        pstmt->executeUpdate();
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in logHealth: ") + e.what());
    }
}

std::vector<HealthLog> HealthTracker::getHealthHistory(int plantId) {
    std::vector<HealthLog> history;
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement(
                "SELECT * FROM health_logs WHERE plant_id = ? ORDER BY logged_at DESC"
            )
        );
        pstmt->setInt(1, plantId);
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        
        while (res->next()) {
            history.push_back(HealthLog(
                res->getInt("id"),
                res->getInt("plant_id"),
                stringToHealthStatus(res->getString("status")),
                res->getString("note"),
                res->getString("logged_at")
            ));
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in getHealthHistory: ") + e.what());
    }
    return history;
}

float HealthTracker::getHealthScore(int plantId) {
    std::vector<HealthLog> history = getHealthHistory(plantId);
    if (history.empty()) return 5.0f; // Default good score
    
    float score = 0;
    int count = 0;
    // Average last 5 logs
    for (const auto& log : history) {
        if (count >= 5) break;
        switch (log.getStatus()) {
            case HealthStatus::EXCELLENT: score += 5.0f; break;
            case HealthStatus::GOOD: score += 4.0f; break;
            case HealthStatus::FAIR: score += 3.0f; break;
            case HealthStatus::POOR: score += 2.0f; break;
            case HealthStatus::CRITICAL: score += 1.0f; break;
        }
        count++;
    }
    return count > 0 ? score / count : 5.0f;
}
