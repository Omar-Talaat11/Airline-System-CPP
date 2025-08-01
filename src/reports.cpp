#include "../include/Reports.hpp"


std::string Reports::get_date()
{
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm* now_tm = std::localtime(&now_c);
    std::ostringstream oss;
    oss << std::put_time(now_tm, "%Y-%m");
    return oss.str();
}

void Reports::logOperatoinalReport(OpLogTypes type, std::string details)
{
    file.open("database/reports/operational.csv", std::ios::app);
    if (!file.is_open()) throw std::runtime_error("File is not opened");

    switch (type)
    {
        case OpLogTypes::Flight_Scheduled:
            file << get_date() << ",Scheduled" << "\n";
            break;
        case OpLogTypes::Flight_Completed:
            file << get_date() << ",Completed" << "\n";
            break;
        case OpLogTypes::Flight_Delayed:
            file << get_date() << ",Delayed" << "\n";
            break;
        case OpLogTypes::Flight_Canceled:
            file << get_date() << ",Canceled" << "\n";
            break;
        case OpLogTypes::Flight_On_Time:
            file << get_date() << ",On Time" << "\n";
            break;
        case OpLogTypes::Reservation_Made:
            file << get_date() << ",Reservation" << "\n";
            break;
        case OpLogTypes::Revenue_Income:
            file << get_date() << ",Revenue," << details << "\n";
            break;
        case OpLogTypes::Flight_Performance:
            file << get_date() << ",Performance," << details << "\n";
            break;
    }
    file.close();
}

void Reports::displayOperationalReport(std::string &month)
{
    file.open("database/reports/operational.csv", std::ios::in);
    if (!file.is_open()) throw std::runtime_error("File is not opened");

    int complete_count = 0, delay_count = 0, schedule_count = 0,onTime_count = 0;;
    int cancel_count = 0, reservation_count = 0, revenue_count = 0;
    std::vector<std::string> Flights_Performance;

    std::string line;
    while (std::getline(file, line))
    {
        std::string date, type, value;
        std::stringstream ss(line);

        std::getline(ss, date, ',');
        std::getline(ss, type, ',');
        if (type == "Revenue" || type == "Performance")
            std::getline(ss, value);
        if (date != month) continue;

        if (type == "Completed")         complete_count++;
        else if (type == "Scheduled")    schedule_count++;
        else if (type == "Delayed")      delay_count++;
        else if (type == "Canceled")     cancel_count++;
        else if (type == "On Time")      onTime_count++;
        else if (type == "Reservation")  reservation_count++;
        else if (type == "Revenue")      revenue_count += std::stoi(value);
        else if (type == "Performance")  Flights_Performance.push_back(value);
        else                              throw std::runtime_error("unknown log type");
    }

    std::cout << "\nGenerating Operational Report \n\n";
    std::cout << "Report Summary:\n"
              << "- Total Flights Scheduled: " << schedule_count << "\n"
              << "- Flights Completed: " << complete_count << "\n"
              << "- Flights Delayed: " << delay_count << "\n"
              << "- Flights Canceled: " << cancel_count << "\n"
              << "- Flights On Time: " << onTime_count << "\n"
              << "- Total Reservations Made: " << reservation_count << "\n"
              << "- Total Revenue: " << revenue_count << "\n\n";

    int i = 1;
    for (const auto &flight : Flights_Performance)
    {
        std::cout << i++ << ". Flight " << flight << std::endl;
    }
    file.close();
}

void Reports::logMaintenanceReport(MaintLogTypes type, std::string details)
{
    file.open("database/reports/maintenance.csv", std::ios::app);
    if (!file.is_open()) throw std::runtime_error("File is not opened");

    switch (type)
    {
        case MaintLogTypes::Maintenance:
            file << get_date() << ",Maintenance," << details << "\n";
            break;
        case MaintLogTypes::Utilization:
            file << get_date() << ",Utilization," << details << "\n";
            break;
    }
    file.close();
}

void Reports::displayMaintenanceReport(std::string &month)
{
    file.open("database/reports/maintenance.csv", std::ios::in);
    if (!file.is_open()) throw std::runtime_error("File is not opened");

    std::vector<std::string> Maintenance_Performance;
    std::vector<std::string> Utilization_Performance;
    std::string line;
    while (std::getline(file, line))
    {
        std::string date, type, value;
        std::stringstream ss(line);

        std::getline(ss, date, ',');
        std::getline(ss, type, ',');
        std::getline(ss, value);
        if (date != month) continue;

        if (type == "Maintenance")       Maintenance_Performance.push_back(value);
        else if (type == "Utilization")  Utilization_Performance.push_back(value);
        else                              throw std::runtime_error("unknown log type");
    }

    std::cout << "\nGenerating Maintenance Report \n\n";
    std::cout << "Report Summary:\n"
              << "- Maintenances Performed (" << Maintenance_Performance.size() << ") :\n";
    int i = 1;
    for (const auto &maint : Maintenance_Performance)
    {
        std::cout << i++ << ". " << maint << std::endl;
    }

    std::cout << "- Utlizations Performed (" << Utilization_Performance.size() << ") :\n";
    i = 1;
    for (const auto &uti : Utilization_Performance)
    {
        std::cout << i++ << ". " << uti << std::endl;
    }
    file.close();
}

void Reports::logUserReport(UserLogTypes type, std::string ID)
{
    file.open("database/reports/user.csv", std::ios::app);
    if (!file.is_open()) throw std::runtime_error("File is not opened");

    switch (type)
    {
        case UserLogTypes::Book:
            file << get_date() << "," << ID << ",Book\n";
            break;
        case UserLogTypes::Cancel:
            file << get_date() << "," << ID << ",Cancel\n";
            break;
    }
    file.close();
}

void Reports::displayUserReport(std::string &month)
{
    file.open("database/reports/user.csv", std::ios::in);
    if (!file.is_open()) throw std::runtime_error("File is not opened");

    std::map<std::string, std::pair<int, int>> user_statistics;
    std::string line;
    while (std::getline(file, line))
    {
        std::string date, type, ID;
        std::stringstream ss(line);

        std::getline(ss, date, ',');
        std::getline(ss, ID, ',');
        std::getline(ss, type);
        if (date != month) continue;

        if (type == "Book")               user_statistics[ID].first++;
        else if (type == "Cancel")        user_statistics[ID].second++;
        else                               throw std::runtime_error("unknown log type");
    }
    file.close();

    std::cout << "\nGenerating Users Report \n\n";
    std::cout << "Report Summary:\n";
    int i = 1;
    for (const auto &user : user_statistics)
    {
        std::cout << i++ << ". User: " << user.first
                  << "\nBookings count: " << user.second.first
                  << "\nCancelations count: " << user.second.second << std::endl;
    }
}

Reports::~Reports()
{
    if (file.is_open())
        file.close();
}
