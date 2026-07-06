#pragma once
#include <string>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>

class Database {
public:
    Database(const std::string& host,
             const std::string& user,
             const std::string& password,
             const std::string& dbName);
    ~Database();

    sql::Connection* getConnection();

private:
    sql::mysql::MySQL_Driver* driver;
    sql::Connection*          con;
};