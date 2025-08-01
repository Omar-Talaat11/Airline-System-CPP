#pragma once
#include "Aircraft.hpp"
#include <string>
#include <chrono>
#include <vector>
#include <fstream>
#include <memory>
#include <sstream>
#include <iostream>


class maintenanceTracker;
struct maintenanceObject;


class Aircraft
{
private:
    std::string type;
    int numPassengers;
    bool available;

    using timeType = std::chrono::system_clock::time_point;
    timeType lastMaintenance;
    timeType nextMaintenance;

    const std::string formatDateTime(const timeType& tp) const;

public:
    Aircraft(const std::string& t, int num, bool av = true,
             const timeType& last = std::chrono::system_clock::now(),
             const timeType& next = std::chrono::system_clock::now()+std::chrono::minutes(2900));

    bool is_maintained() const;
    bool is_available() const;

    void update_maintenanceSchedule(const timeType& new_last, const timeType& new_next);
    
    int get_num_seats() const;
    const std::string& get_type() const;
    std::string get_aircraft_string() const;
    std::string get_aircraft_Filestring() const;
    void display_aircraft() const;
    
};


class AircraftsManager
{
private:
    std::vector<std::shared_ptr<Aircraft>> aircrafts;
    std::fstream file;
    using timeType = std::chrono::system_clock::time_point;

    timeType parseDate(const std::string& str);
    int selectAircraft() const;

public:
    AircraftsManager();
    ~AircraftsManager();

    void addAircraft(std::shared_ptr<Aircraft> aircraft = nullptr);
    void removeAircraft();
    void displayAircrafts() const;
    void logMaintenance() const;
};
