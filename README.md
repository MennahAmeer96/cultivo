# Cultivō 🌿

Cultivō is a C++ command-line interface (CLI) application designed for intelligent plant care management.

## 📊 Database Schema (ERD)
![Cultivō Entity Relationship Diagram]()

## 🚀 Setup & Installation

1. **Initialize the MySQL Database:**
   Use the SQL commands in [schema.sql](file:///c:/Users/Menna%20Ameer/Desktop/cultivo/schema.sql) to set up your database tables:
   ```sql
   -- Run in MySQL:
   SOURCE schema.sql;
   ```
   *Note: Ensure the credentials in [main.cpp](file:///c:/Users/Menna%20Ameer/Desktop/cultivo/main.cpp) match your local MySQL configuration.*

## How to Run Cultivo?
First of all, you should be on the root of the project (Open Cultivo on any IDE) and run the following in the Terminal.

1. Compile the app and Connect to the Database:
```powershell
cmd.exe /c "call `"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && cl.exe /EHsc /I include /I `"C:\mysql-connector\include\jdbc`" main.cpp src\*.cpp /link /LIBPATH:`"C:\mysql-connector\lib64\vs14`" mysqlcppconn.lib /out:Cultivo.exe"
```

2. Then run the exe file:
```powershell
.\Cultivo.exe
```