# Cultivō 🌿

Cultivō is a C++ command-line interface (CLI) application designed for intelligent plant care management.

## 📊 Database Schema (ERD)
<img width="1322" height="857" alt="ERD" src="https://github.com/user-attachments/assets/05db41e3-4fad-4201-aafa-0587b6bc8d54" />

## 🚀 How to Run Cultivo?
First of all, you should be on the root of the project (Open Cultivo on any IDE) and run the following in the Terminal.

1. Compile the app and Connect to the Database:
```powershell
cmd.exe /c "call `"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && cl.exe /EHsc /I include /I `"C:\mysql-connector\include\jdbc`" main.cpp src\*.cpp /link /LIBPATH:`"C:\mysql-connector\lib64\vs14`" mysqlcppconn.lib /out:Cultivo.exe"
```

2. Then run the exe file:
```powershell
.\Cultivo.exe
```
