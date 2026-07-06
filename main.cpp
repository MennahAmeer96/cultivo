#include <iostream>
#include "Database.h"
#include "PlantRepository.h"
#include "EventRepository.h"
#include "CareScheduler.h"
#include "ReminderEngine.h"
#include "HealthTracker.h"
#include "StatsEngine.h"
#include "CLI.h"

int main() {
    try {
        Database db(
            "tcp://127.0.0.1:3306",
            "root",
            "mennah.ameer@2006",              
            "cultivo"
        );

        PlantRepository plantRepo(&db);
        EventRepository eventRepo(&db);
        CareScheduler scheduler(&plantRepo, &eventRepo);
        ReminderEngine reminders(&scheduler);
        HealthTracker health(&db, &eventRepo);
        StatsEngine stats(&plantRepo, &eventRepo);

        CLI cli(&plantRepo, &eventRepo, &scheduler, &reminders, &health, &stats);
        cli.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}