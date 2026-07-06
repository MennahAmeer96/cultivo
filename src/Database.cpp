#include "Database.h"
#include <iostream>
#include <stdexcept>

Database::Database(const std::string& host,
                   const std::string& user,
                   const std::string& password,
                   const std::string& dbName) {
    try {
        driver = sql::mysql::get_mysql_driver_instance();
        con    = driver->connect(host, user, password);
        con->setSchema(dbName);
        std::cout << "Connected to Cultivo database!" << std::endl;
    }
    catch (sql::SQLException& e) {
        throw std::runtime_error("Connection failed: " + std::string(e.what()));
    }
}

Database::~Database() {
    delete con;
}

sql::Connection* Database::getConnection() {
    return con;
}