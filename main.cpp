#include <iostream>
#include "Database.h"

int main() {
    try {
        Database db(
            "tcp://127.0.0.1:3306",
            "root",
            "mennah.ameer@2006",              
            "cultivo"
        );

        std::cout << "Cultivo is ready!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}