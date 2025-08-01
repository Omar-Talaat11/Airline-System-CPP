cmake_minimum_required(VERSION 3.8)
project(AirlineSystem)

# Use C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Core source files
set(SOURCES
    main.cpp 
    src/Aircraft.cpp 
    src/AirlineSystem.cpp 
    src/boardingPass.cpp 
    src/Flight.cpp 
    src/maintenanceTracker.cpp
    src/reports.cpp
    src/Reservation.cpp
    src/Users.cpp
    src/waitList.cpp
)

# Header files 
set(HEADERS
    include/Aircraft.hpp 
    include/AirlineSystem.hpp 
    include/boardingPass.hpp 
    include/Flight.hpp 
    include/maintenanceTracker.hpp
    include/reports.hpp
    include/Reservation.hpp
    include/Users.hpp
    include/waitList.hpp
)

# Set output directory for the binary
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

# Create the final executable
add_executable(AirlineSystem ${SOURCES} ${HEADERS})

# Bash: 
# cmake -S . -B build
# cmake --build build