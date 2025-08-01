#include "../include/Aircraft.hpp"
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include "../include/reports.hpp"
#include "../include/maintenanceTracker.hpp"



Aircraft::Aircraft(const std::string& t, int num, bool av,
                   const timeType& last, const timeType& next)
    : type(t),
      numPassengers(num),
      available(av),
      lastMaintenance(last),
      nextMaintenance(next) {}

bool Aircraft::is_maintained() const
{
    if (std::chrono::system_clock::now() > nextMaintenance)
    {
        std::cout << "Air plane needs maintenance, Please attend to it or update maintenance schedule if already maintained" << std::endl;
        return false;
    }
    return true;
}

bool Aircraft::is_available() const
{
    return (is_maintained() && available);
}

void Aircraft::update_maintenanceSchedule(const timeType& new_last, const timeType& new_next)
{
    try
    {
        if (new_last < lastMaintenance || new_last > new_next)
            throw std::runtime_error("Incorrect new maintenance schedule");
        lastMaintenance = new_last;
        nextMaintenance = new_next;
    }
    catch (const std::exception& e)
    {
        std::cerr << "exception: " << e.what() << '\n';
    }
}



int Aircraft::get_num_seats() const
{
    return numPassengers;
}

const std::string& Aircraft::get_type() const
{
    return type;
}

std::string Aircraft::get_aircraft_string() const
{
    return type + "," + std::to_string(numPassengers);
}



const std::string Aircraft::formatDateTime(const timeType& tp) const 
{
    std::time_t timeT = std::chrono::system_clock::to_time_t(tp);
    std::tm* tm = std::localtime(&timeT);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d");
    return oss.str();
}

std::string Aircraft::get_aircraft_Filestring() const
{
    std::string av;
    if(available == true) av = "True";
    else                  av = "False";
    return type + "," + std::to_string(numPassengers) + "," +  av + "," + formatDateTime(lastMaintenance) + "," + formatDateTime(nextMaintenance) + "\n";
}

void Aircraft::display_aircraft() const
{
    std::cout<<"Aircraft type: "<<type<<", Number of seats: "<<numPassengers<<std::endl;
}


AircraftsManager::timeType AircraftsManager::parseDate(const std::string& str)
{
    std::tm tm = {};
    std::istringstream ss(str);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    if (ss.fail()) throw std::runtime_error("Invalid date: " + str);
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

int AircraftsManager::selectAircraft() const
{
    std::cout << "Aircrafts:\n";
    int i = 1;
    for (auto& aircraft : aircrafts)
    {
        std::cout << i++ << ". ";
        aircraft->display_aircraft();
    }
    std::cout << "Please enter the number of the aircraft you want to select\nEnter choice: ";
    std::string choice;
    std::cin >> choice;

    return std::stoi(choice) - 1;
}

AircraftsManager::AircraftsManager()
{
    file.open("database/Aircrafts.csv", std::ios::in | std::ios::out | std::ios::app);

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string type, numPass, available, lastMain, nextMain;

        std::getline(ss, type, ',');
        std::getline(ss, numPass, ',');
        std::getline(ss, available, ',');
        std::getline(ss, lastMain, ',');
        std::getline(ss, nextMain, ',');

        bool av = (available == "True");

        aircrafts.push_back(std::make_shared<Aircraft>(type, stoi(numPass), av, parseDate(lastMain), parseDate(nextMain)));
    }
}

void AircraftsManager::addAircraft(std::shared_ptr<Aircraft> aircraft)
{
    if(!aircraft)
    {
        std::string type, numPass;

        std::cout << "Please enter the following details:\n"
                << "Aircraft Type: ";
        std::cin >> type;
        std::cout << "Number of seats: ";
        std::cin >> numPass;

        int num = std::stoi(numPass);

        aircrafts.push_back(std::make_shared<Aircraft>(type, num));
    }
    else
    {
        for(auto craft:aircrafts)
        {
            if(craft->get_aircraft_string() == aircraft->get_aircraft_string()) return;
        }
        aircrafts.push_back(aircraft);
    }
}

void AircraftsManager::logMaintenance() const
{
    std::cin.ignore();
    maintenanceTracker::maintenanceObject maintenance;
    std::cout << "Please enter Maintenance Description: "; std::getline(std::cin, maintenance.maintenance_description);
    std::cout << "Please enter Part Replaced: "; std::getline(std::cin, maintenance.part_replaced);
    std::cout << "Please enter any issues encoutered or NA: "; std::getline(std::cin, maintenance.issues_encoutered);
    int choice = selectAircraft();
    auto aircraft = aircrafts[choice];
    maintenanceTracker tracker;
    Reports logSystem;
    logSystem.logMaintenanceReport(Reports::MaintLogTypes::Maintenance,maintenance.maintenance_description + " - Replaced: "+maintenance.part_replaced);
    tracker.makeMaintenance(aircraft, maintenance);
}

void AircraftsManager::removeAircraft()
{
    int choice = selectAircraft();

    aircrafts.erase(aircrafts.begin() + choice);
}

void AircraftsManager::displayAircrafts() const
{
    std::cout << "Aircrafts:\n";
    int i = 1;
    for (auto& aircraft : aircrafts)
    {
        std::cout << i++ << ". ";
        aircraft->display_aircraft();
    }
}

AircraftsManager::~AircraftsManager()
{
    file.close();
    file.open("database/Aircrafts.csv", std::ios::out | std::ios::trunc);

    for (auto& aircraft : aircrafts)
    {
        file << aircraft->get_aircraft_Filestring();
    }
}


