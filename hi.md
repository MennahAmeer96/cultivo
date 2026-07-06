
-----------------------------------------------------------

cd "C:\Users\Menna Ameer\Desktop\cultivo"

cmd.exe /c "call `"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && cl.exe /EHsc /I include /I `"C:\mysql-connector\include\jdbc`" main.cpp src\*.cpp /link /LIBPATH:`"C:\mysql-connector\lib64\vs14`" mysqlcppconn.lib /out:Cultivo.exe"

.\Cultivo.exe

------------------------------------------------------------