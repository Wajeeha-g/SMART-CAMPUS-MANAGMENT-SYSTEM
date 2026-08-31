@echo off
echo Compiling SCMS...
g++ -std=c++17 src/main.cpp src/person/Person.cpp src/person/Student.cpp src/person/Faculty.cpp src/person/Staff.cpp src/course/Course.cpp src/course/Enrollment.cpp src/library/LibraryItem.cpp src/library/Library.cpp src/finance/FeeRecord.cpp src/hostel/HostelManager.cpp src/utils/Reports.cpp -o scms.exe

if %errorlevel% == 0 (
    echo Compilation successful! Running...
    echo.
    .\scms.exe
) else (
    echo Compilation failed! Check errors above.
    pause
)
