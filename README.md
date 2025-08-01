# Airline Reservation and Management System

## Overview
The Airline Reservation and Management System is a comprehensive console-based C++20 application simulating real-world airline operations. The system supports multiple user roles—**Administrators**, **Booking Agents**, and **Passengers**—each with dedicated, secure functionalities. Built with modern C++ features and OOP principles, it emphasizes modularity, data integrity, and realistic airline workflows.

## Features

### 1. User Roles and Authentication
- **Roles:** Administrator, Booking Agent, Passenger
- **Authentication:** Secure login with role-based access
- **User Management:** Admins can create, update, and delete users

### 2. Flight and Aircraft Management
- **Flight Scheduling:** Add/update/remove flights with details (flight number, origin, destination, timing, aircraft type)
- **Aircraft Management:** Manage fleet specs, availability, maintenance
- **Crew Assignment:** Allocate pilots and attendants with compliance checks

### 3. Booking System
- **Search Flights:** Filter by date and destination
- **Seat Selection:** Seat maps for choosing preferred seats
- **Booking Management:** Create, modify, or cancel reservations with waitlists
- **Payment Handling:** Simulated transactions and refund management

### 4. Passenger Management
- **Profiles:** Store details, preferences, and travel history
- **Loyalty Program:** Earn/redeem points for discounts

### 5. Check-In System
- **Online Check-In:** Seat selection and boarding pass generation
- **Airport Check-In:** Counter check-in for agents

### 6. Flight Operations
- **Real-Time Status:** Update delays/cancellations and notify users
- **Boarding Process:** Boarding pass scanning and verification

### 7. Maintenance Tracking
- **Scheduled Maintenance:** Timely aircraft servicing
- **Maintenance Logs:** Track issues, fixes, and compliance

### 8. Reporting and Analytics
- **Operational Reports:** Performance, revenue, and usage
- **Maintenance Reports:** Aircraft utilization and service
- **User Activity Reports:** Booking and login patterns

### 9. Data Persistence
- **File-Based Storage:** Uses CSV for storage

### 10. Console-Based UI
- **Text-Based Interface:** Intuitive menus and prompts
- **Input Validation:** Ensure clean, correct user input

## Build Instructions

### Requirements:
- CMake >= 3.8
- C++20-compatible compiler

### Build:
```bash
cmake -S . -B build
cmake --build build
```

### Run:
```bash
./AirlineSystem.exe
```

## File Structure
```
│   AirlineSystem.exe
│   CMakeLists.txt
│   main.cpp
│   README.md
│
├───build
│
├───database
│   │   Aircrafts.csv
│   │   boardings.csv
│   │   Crew.csv
│   │   Flights.csv
│   │   MaintenanceLog.csv
│   │   Reservations.csv
│   │   Users.csv
│   │   Waitlist.csv
│   │
│   ├───loyality_programs
│   │
│   └───reports
│           maintenance.csv
│           operational.csv
│           user.csv
│
├───include
│       Aircraft.hpp
│       AirlineSystem.hpp
│       boardingPass.hpp
│       Flight.hpp
│       maintenanceTracker.hpp
│       reports.hpp
│       Reservation.hpp
│       Users.hpp
│       waitList.hpp
│
└───src
        Aircraft.cpp
        AirlineSystem.cpp
        boardingPass.cpp
        Flight.cpp
        maintenanceTracker.cpp
        reports.cpp
        Reservation.cpp
        Users.cpp
        waitList.cpp
```

## License
This project is open-source and available for educational use.

---

Feel free to contribute or adapt this project for your learning and development!
