#include "../include/maintenanceTracker.hpp"
#include <iomanip>
#include <sstream>
#include <iostream>

#include "../include/Aircraft.hpp"


const std::string maintenanceTracker::formatDateTime(const timeType& tp) {
    std::time_t timeT = std::chrono::system_clock::to_time_t(tp);
    std::tm* tm = std::localtime(&timeT);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d-%H:%M");
    return oss.str();
}

maintenanceTracker::maintenanceTracker() {
    file.open("database/MaintenanceLog.csv", std::ios::app);
}


void maintenanceTracker::makeMaintenance(std::shared_ptr<Aircraft>& aircraft, maintenanceObject& maintenance) {
    timeType next_maintenance = std::chrono::system_clock::now() + std::chrono::hours(24 * 30);
    aircraft->update_maintenanceSchedule(std::chrono::system_clock::now(), next_maintenance);

    std::string log_line =
        "Aircraft " + aircraft->get_type() + " Performed maintenance at: " + formatDateTime(std::chrono::system_clock::now()) + "\n" +
        "With the following details:\n" +
        "1. Maintenance performed: " + maintenance.maintenance_description + "\n" +
        "2. Parts replaced: " + maintenance.part_replaced + "\n" +
        "3. Issues encountered: " + maintenance.issues_encoutered + "\n" +
        "4. Next maintenance: " + formatDateTime(next_maintenance) + "\n" +
        " ----------------------------------------------------------------- \n";

    file << log_line;
}

maintenanceTracker::~maintenanceTracker() {
    if (file.is_open())
        file.close();
}
