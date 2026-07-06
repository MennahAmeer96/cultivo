# Cultivō 🌿

Cultivō is a C++ command-line interface (CLI) application designed for intelligent plant care management. It allows users to register plants, track health logs, record care events, and automatically schedule care reminders using a MySQL database.

## ✨ Features
* **Plant Management:** Register plants with their specific species, location, and custom watering/fertilizing intervals.
* **Care Tracking:** Log daily care actions such as watering, fertilizing, repotting, pruning, and treatments.
* **Health Monitoring:** Maintain a history of plant health statuses (Excellent, Good, Fair, Poor, Critical).
* **Smart Reminders:** Automatically calculate upcoming due dates and flag overdue care tasks.
* **Statistics Engine:** Track overall care frequency and identify the most neglected plants in your collection.

## 🛠️ Tech Stack
* **Language:** C++ (OOP Architecture)
* **Database:** MySQL (via MySQL Connector/C++ JDBC)

## 🚀 Getting Started

### Prerequisites
* **C++ Compiler:** MSVC (Visual Studio 2015 or later with C++ support) or GCC.
* **MySQL Server:** Installed, configured, and running locally.
* **MySQL Connector/C++:** Installs header files and libraries (e.g., at `C:\mysql-connector` or similar search paths).

### Installation & Setup

1. **Clone the repository:**
   ```bash
   git clone https://github.com/MennahAmeer96/cultivo.git
   cd cultivo
   ```

2. **Initialize the MySQL Database:**
   Use the SQL commands in [schema.sql](file:///c:/Users/Menna%20Ameer/Desktop/cultivo/schema.sql) to set up your tables:
   ```sql
   -- Log into MySQL CLI or workbench and execute:
   SOURCE schema.sql;
   ```
   *Note: Ensure the credentials in [main.cpp](file:///c:/Users/Menna%20Ameer/Desktop/cultivo/main.cpp) (host, user, password, database) match your local MySQL configuration before running.*

3. **Build the Project:**
   Open a developer command prompt (e.g., **x64 Native Tools Command Prompt for VS 2022**) and run the compilation command:
   ```cmd
   cl.exe /EHsc /I include /I "C:\mysql-connector\include\jdbc" main.cpp src\*.cpp /link /LIBPATH:"C:\mysql-connector\lib64\vs14" mysqlcppconn.lib /out:Cultivo.exe
   ```

4. **Run the Project:**
   Ensure the MySQL Connector DLL (`mysqlcppconn-10-vs14.dll`) and OpenSSL DLLs (`libcrypto-3-x64.dll`, `libssl-3-x64.dll`) are in the same folder as `Cultivo.exe`, then execute:
   ```cmd
   .\Cultivo.exe
   ```