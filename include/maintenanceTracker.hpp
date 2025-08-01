#pragma once

#include <chrono>
#include <fstream>
#include <memory>
#include <string>

// Forward declaration
class Aircraft;

class maintenanceTracker {
private:
    using timeType = std::chrono::system_clock::time_point;
    std::fstream file;

    const std::string formatDateTime(const timeType& tp);

public:
    struct maintenanceObject {
        std::string maintenance_description;
        std::string part_replaced;
        std::string issues_encoutered;
    };
    maintenanceTracker();
    void makeMaintenance(std::shared_ptr<Aircraft>& aircraft, maintenanceObject& maintenance);
    ~maintenanceTracker();
};
