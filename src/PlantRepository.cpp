#include "PlantRepository.h"
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <stdexcept>

PlantRepository::PlantRepository(Database* db) : db(db) {}

Plant PlantRepository::findById(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement("SELECT * FROM plants WHERE id = ?")
        );
        pstmt->setInt(1, id);
        
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        
        if (res->next()) {
            return Plant(
                res->getInt("id"),
                res->getString("name"),
                res->getString("species"),
                res->getString("location"),
                res->getInt("watering_days"),
                res->getInt("fertilizing_days"),
                res->getString("notes"),
                res->getString("created_at")
            );
        } else {
            throw std::runtime_error("Plant not found with id: " + std::to_string(id));
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in findById: ") + e.what());
    }
}

std::vector<Plant> PlantRepository::findAll() {
    std::vector<Plant> plants;
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement("SELECT * FROM plants")
        );
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        
        while (res->next()) {
            plants.push_back(Plant(
                res->getInt("id"),
                res->getString("name"),
                res->getString("species"),
                res->getString("location"),
                res->getInt("watering_days"),
                res->getInt("fertilizing_days"),
                res->getString("notes"),
                res->getString("created_at")
            ));
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in findAll: ") + e.what());
    }
    return plants;
}

void PlantRepository::save(Plant& plant) {
    try {
        if (plant.getId() == 0) {
            // Insert
            std::unique_ptr<sql::PreparedStatement> pstmt(
                db->getConnection()->prepareStatement(
                    "INSERT INTO plants (name, species, location, watering_days, fertilizing_days, notes) VALUES (?, ?, ?, ?, ?, ?)"
                )
            );
            pstmt->setString(1, plant.getName());
            pstmt->setString(2, plant.getSpecies());
            pstmt->setString(3, plant.getLocation());
            pstmt->setInt(4, plant.getWateringDays());
            pstmt->setInt(5, plant.getFertilizingDays());
            pstmt->setString(6, plant.getNotes());
            
            pstmt->executeUpdate();
            
            // Get the inserted ID
            std::unique_ptr<sql::PreparedStatement> idStmt(
                db->getConnection()->prepareStatement("SELECT LAST_INSERT_ID()")
            );
            std::unique_ptr<sql::ResultSet> idRes(idStmt->executeQuery());
            if (idRes->next()) {
                plant.setId(idRes->getInt(1));
            }
        } else {
            // Update
            std::unique_ptr<sql::PreparedStatement> pstmt(
                db->getConnection()->prepareStatement(
                    "UPDATE plants SET name = ?, species = ?, location = ?, watering_days = ?, fertilizing_days = ?, notes = ? WHERE id = ?"
                )
            );
            pstmt->setString(1, plant.getName());
            pstmt->setString(2, plant.getSpecies());
            pstmt->setString(3, plant.getLocation());
            pstmt->setInt(4, plant.getWateringDays());
            pstmt->setInt(5, plant.getFertilizingDays());
            pstmt->setString(6, plant.getNotes());
            pstmt->setInt(7, plant.getId());
            
            pstmt->executeUpdate();
        }
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in save: ") + e.what());
    }
}

void PlantRepository::remove(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db->getConnection()->prepareStatement("DELETE FROM plants WHERE id = ?")
        );
        pstmt->setInt(1, id);
        pstmt->executeUpdate();
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("DB Error in remove: ") + e.what());
    }
}
