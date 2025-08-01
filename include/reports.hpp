#ifndef REPORTS_HPP
#define REPORTS_HPP

#include <fstream>
#include <sstream>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <vector>
#include <map>
#include <string>

class Reports
{
private:
    std::fstream file;
    std::string get_date();

public:
    enum class OpLogTypes {
        Flight_Scheduled,
        Flight_Completed,
        Flight_Delayed,
        Flight_Canceled,
        Flight_On_Time,
        Reservation_Made,
        Revenue_Income,
        Flight_Performance
    };

    enum class MaintLogTypes {
        Maintenance,
        Utilization
    };

    enum class UserLogTypes {
        Book,
        Cancel
    };

    void logOperatoinalReport(OpLogTypes type, std::string details = "");
    void displayOperationalReport(std::string & month);

    void logMaintenanceReport(MaintLogTypes type, std::string details);
    void displayMaintenanceReport(std::string & month);

    void logUserReport(UserLogTypes type, std::string ID);
    void displayUserReport(std::string & month);
    ~Reports();
};

#endif