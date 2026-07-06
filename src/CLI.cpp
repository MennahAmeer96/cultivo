#include "CLI.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

CLI::CLI(IPlantRepository* pRepo, IEventRepository* eRepo, 
         CareScheduler* s, ReminderEngine* r, 
         HealthTracker* h, StatsEngine* st)
    : plantRepo(pRepo), eventRepo(eRepo), scheduler(s), 
      reminders(r), health(h), stats(st) {}

void CLI::run() {
    bool running = true;
    while (running) {
        try {
            displayMenu();
            int choice;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            
            switch (choice) {
                case 1: viewReminders(); break;
                case 2: logCareAction(); break;
                case 3: addPlant(); break;
                case 4: logHealthStatus(); break;
                case 5: viewStatistics(); break;
                case 6: running = false; break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "An error occurred: " << e.what() << "\n";
        }
    }
}

void CLI::displayMenu() {
    std::cout << "\n=== Cultivo Plant Care Management ===\n";
    std::cout << "1. View today's care reminders\n";
    std::cout << "2. Log care actions for a plant\n";
    std::cout << "3. Add a new plant\n";
    std::cout << "4. Log a plant's health status\n";
    std::cout << "5. View statistics\n";
    std::cout << "6. Exit\n";
    std::cout << "Choose an option: ";
}

void CLI::viewReminders() {
    std::cout << "\n--- Today's Care Reminders ---\n";
    auto overdue = reminders->checkOverdue();
    for (const auto& msg : overdue) {
        std::cout << msg << "\n";
    }
    
    auto upcoming = reminders->getUpcomingThisWeek();
    for (const auto& msg : upcoming) {
        std::cout << msg << "\n";
    }
    
    if (overdue.empty() && upcoming.empty()) {
        std::cout << "No reminders for today!\n";
    }
}

void CLI::logCareAction() {
    std::cout << "\n--- Log Care Action ---\n";
    std::cout << "Enter Plant ID: ";
    int plantId;
    if (!(std::cin >> plantId)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::invalid_argument("Invalid Plant ID");
    }
    
    std::cout << "Available Care Types: WATERING, FERTILIZING, REPOTTING, PRUNING, TREATMENT\n";
    std::cout << "Enter Care Type: ";
    std::string typeStr;
    std::cin >> typeStr;
    
    std::cout << "Enter note (optional): ";
    std::string note;
    std::getline(std::cin >> std::ws, note);
    
    try {
        CareType type = stringToCareType(typeStr);
        CareEvent event(0, plantId, type, "", note);
        eventRepo->save(event);
        std::cout << "Care action logged successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Failed to log action: " << e.what() << "\n";
    }
}

void CLI::addPlant() {
    std::cout << "\n--- Add New Plant ---\n";
    std::string name, species, location;
    int watering, fertilizing;
    
    std::cout << "Name: "; std::getline(std::cin >> std::ws, name);
    std::cout << "Species: "; std::getline(std::cin >> std::ws, species);
    std::cout << "Location: "; std::getline(std::cin >> std::ws, location);
    std::cout << "Watering frequency (days): "; 
    if (!(std::cin >> watering)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::invalid_argument("Invalid watering frequency");
    }
    std::cout << "Fertilizing frequency (days): "; 
    if (!(std::cin >> fertilizing)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::invalid_argument("Invalid fertilizing frequency");
    }
    
    Plant p(0, name, species, location, watering, fertilizing, "", "");
    plantRepo->save(p);
    std::cout << "Plant added successfully with ID " << p.getId() << ".\n";
}

void CLI::logHealthStatus() {
    std::cout << "\n--- Log Health Status ---\n";
    std::cout << "Enter Plant ID: ";
    int plantId;
    if (!(std::cin >> plantId)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::invalid_argument("Invalid Plant ID");
    }
    
    std::cout << "Available Statuses: EXCELLENT, GOOD, FAIR, POOR, CRITICAL\n";
    std::cout << "Enter Health Status: ";
    std::string statusStr;
    std::cin >> statusStr;
    
    std::cout << "Enter note (optional): ";
    std::string note;
    std::getline(std::cin >> std::ws, note);
    
    try {
        HealthStatus status = stringToHealthStatus(statusStr);
        health->logHealth(plantId, status, note);
        std::cout << "Health status logged successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Failed to log health status: " << e.what() << "\n";
    }
}

void CLI::viewStatistics() {
    std::cout << "\n" << stats->getSummary() << "\n";
}
