#include "../include/Flight.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <cmath>

#include "../include/reports.hpp"
#include "../include/waitList.hpp"

Flight::Flight(const std::string& flight_num, const std::string& o, const std::string& d,
               const std::shared_ptr<Aircraft>& air_craft, flightStatus s,
               const timeType& dep, const timeType& arr, int c)
    : flightNum(flight_num), origin(o), destination(d), aircraft(nullptr),
      status(s), departureTime(dep), arrivalTime(arr),
      Seats(air_craft->get_num_seats()), cost(c) 
{
    if(air_craft->is_maintained())
    {
        aircraft = air_craft;
    }
    else throw std::runtime_error("Aircraft needs maintaining, Can't assign it to the flight");
}

const std::string Flight::formatDateTime(const timeType& tp) {
    std::time_t timeT = std::chrono::system_clock::to_time_t(tp);
    std::tm* tm = std::localtime(&timeT);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d-%H:%M");
    return oss.str();
}

bool Flight::book_seat(int seat_num) { return Seats.book_seat(seat_num); }
bool Flight::unbook_seat(int seat_num) { return Seats.unbook_seat(seat_num); }

std::string Flight::get_flightNum() const { return flightNum; }
int Flight::get_flightSize() const { return aircraft->get_num_seats(); }

std::string Flight::get_flight_string() {
    std::string flight_status;
    switch (status) {
        case flightStatus::Delayed: flight_status = "Delayed"; break;
        case flightStatus::Scheduled: flight_status = "Scheduled"; break;
        case flightStatus::Canceled: flight_status = "Canceled"; break;
    }
    return flightNum + "," + origin + "," + destination + "," +
           formatDateTime(departureTime) + "," + formatDateTime(arrivalTime) + "," +
           aircraft->get_aircraft_string() + "," + flight_status + "," + std::to_string(cost);
}

void Flight::set_crew(std::shared_ptr<Crew_Member> member) {
    if (member->isCrewAvailable()) {
        Crew.push_back(member);
        member->setCrewAvailable(false);
    } else {
        throw std::runtime_error("Crew member is not available");
    }
}

void Flight::displayFlight() {
    std::cout << "Flight Number: " << flightNum << std::endl;
    std::cout << "Origin: " << origin << std::endl;
    std::cout << "Destination: " << destination << std::endl;
    std::cout << "Departure: " << formatDateTime(departureTime) << std::endl;
    std::cout << "Arrival: " << formatDateTime(arrivalTime) << std::endl;
    std::cout << "Aircraft: " << aircraft->get_type() << std::endl;
    
    if(Seats.seats_count() > 0) std::cout << "Available Seats: " << Seats.seats_count() << std::endl;
    else                        std::cout << "Available Seats: " << "-- Waiting List --" << std::endl;
    std::cout << "Price: $" << cost << std::endl;
}

bool Flight::isFlightMatch(const std::string& orgi, const std::string& desti, const timeType& time) const {
    std::time_t raw_time = std::chrono::system_clock::to_time_t(departureTime);
    std::tm tm = *std::localtime(&raw_time);
    tm.tm_hour = 0; tm.tm_min = 0; tm.tm_sec = 0;
    std::time_t floored_time = std::mktime(&tm);
    timeType flight_time = std::chrono::system_clock::from_time_t(floored_time);
    return (origin == orgi && destination == desti && flight_time == time);
}

void Flight::updateStatus(flightStatus newStatus) { 
    status = newStatus; 
    Reports::OpLogTypes opLog;
    std::string line;
    if(newStatus == flightStatus::Canceled)
    {
        opLog = Reports::OpLogTypes::Flight_Canceled;
        int num_bookings = aircraft->get_num_seats() - Seats.seats_count();
        line = "Flight " + flightNum + ": Canceled (" + std::to_string(num_bookings) + ", " + std::to_string(num_bookings*cost) +")";
    }
    else if(newStatus == flightStatus::Delayed)
    {
        opLog = Reports::OpLogTypes::Flight_Delayed;
        int num_bookings = aircraft->get_num_seats() - Seats.seats_count();
        line = "Flight " + flightNum + ": Delayed (" + std::to_string(num_bookings) + ", " + std::to_string(num_bookings*cost) +")";
    }
    else if(newStatus == flightStatus::Scheduled)
    {
        opLog = Reports::OpLogTypes::Flight_Scheduled;
        int num_bookings = aircraft->get_num_seats() - Seats.seats_count();
        line = "Flight " + flightNum + ": Scheduled (" + std::to_string(num_bookings) + ", " + std::to_string(num_bookings*cost) +")";
    }    
    else if(newStatus == flightStatus::On_Time)
    {
        opLog = Reports::OpLogTypes::Flight_On_Time;
        int num_bookings = aircraft->get_num_seats() - Seats.seats_count();
        line = "Flight " + flightNum + ": On Time (" + std::to_string(num_bookings) + ", " + std::to_string(num_bookings*cost) +")";
    }
    Reports logSystem;
    logSystem.logOperatoinalReport(opLog);
    logSystem.logOperatoinalReport(Reports::OpLogTypes::Flight_Performance,line);
}
std::string Flight::get_travel_details() const { return flightNum + " from " + origin + " to " + destination; }
int Flight::get_flight_cost() const { return cost; }

// ---- seatMap class definitions ----
Flight::seatMap::seatMap(int seats_num) {
    for (int i = 1; i <= seats_num; ++i) seats_availability.emplace(i, true);
    // std::cout<<seats_num<<" all seats booked\n";
}

bool Flight::seatMap::book_seat(int num) {
    auto it = seats_availability.find(num);
    // std::cout<<"Enter func: "<<num<<std::endl;
    if (it != seats_availability.end() && it->second){
        // std::cout<<"Seat available"<<std::endl;
        it->second = false;
        return true;
    }
    return false;
}

bool Flight::seatMap::unbook_seat(int num) 
{
    auto it = seats_availability.find(num);
    if (it != seats_availability.end()) {

        it->second = true;
        return true;
    }

    return false;
}

int Flight::seatMap::seats_count() {
    return std::count_if(seats_availability.begin(), seats_availability.end(),
                         [](const std::pair<int, bool>& entry) { return entry.second; });
}

void Flight::seatMap::resetMap()
{
    for(auto & seat: seats_availability)
    {
        seat.second = true;
    }
}

std::string Flight::get_flight_departure()
{
    return formatDateTime(departureTime);
}

std::string Flight::get_flight_arrival_destination() const
{
    return destination;
}

std::string Flight::get_flight_boarding()
{

    return formatDateTime(departureTime - std::chrono::minutes(90) );
}

int Flight::get_flight_hours() const
{
    std::chrono::duration<double, std::ratio<60>> duration_minutes = arrivalTime - departureTime;
    return duration_minutes.count();
}

void Flight::reset_Seats_av()
{
    Seats.resetMap();
}


bool Flight::isFlightFull()
{
    return Seats.seats_count() == 0;
}


std::vector<std::shared_ptr<Flight>> FlightSystem::flights;

FlightSystem::FlightSystem() {
    flights_file.open("database/Flights.csv", std::ios::in | std::ios::out | std::ios::app);
    crew_file.open("database/Crew.csv", std::ios::in | std::ios::out | std::ios::app);
    std::string line;

    try {
        while (std::getline(flights_file, line)) {
            std::stringstream ss(line);
            std::string flightNo, origin, departure, dep_date, arr_date, type, seats, status, cost;
            std::getline(ss, flightNo, ',');
            std::getline(ss, origin, ',');
            std::getline(ss, departure, ',');
            std::getline(ss, dep_date, ',');
            std::getline(ss, arr_date, ',');
            std::getline(ss, type, ',');
            std::getline(ss, seats, ',');
            std::getline(ss, status, ',');
            std::getline(ss, cost, ',');
            add_flight_priv(flightNo, origin, departure, dep_date, arr_date, type, seats, status, cost);
        }

        while (std::getline(crew_file, line)) {
            std::stringstream ss(line);
            std::string name, id, role, av;
            std::getline(ss, id, ',');
            std::getline(ss, name, ',');
            std::getline(ss, role, ',');
            std::getline(ss, av, ',');

            Crew_Member::Role r = (role == "Pilot") ? Crew_Member::Role::Pilot : Crew_Member::Role::Attendant;
            bool a = (av == "True");
            crew.push_back(std::make_shared<Crew_Member>(name, id, r, a));
        }

        update_flights();

    } catch (...) {
        std::cout << "Error in reading CSV files";
    }
}



FlightSystem::~FlightSystem() {
    flights_file.close();
    flights_file.open("database/Flights.csv", std::ios::out | std::ios::trunc);
    for (auto flight : flights)
        flights_file << flight->get_flight_string() << "\n";

    crew_file.close();
    crew_file.open("database/Crew.csv", std::ios::out | std::ios::trunc);
    for (auto member : crew)
        crew_file << member->get_crew_string() << "\n";

    if (flights_file.is_open()) flights_file.close();
    if (crew_file.is_open()) crew_file.close();
}

std::shared_ptr<Aircraft> FlightSystem::add_flight() {
    std::cin.ignore();
    std::string flightNo, origin, departure, dep_date, arr_date, type, seats, status, cost;
    std::cout << "Enter Flight Number: "; std::getline(std::cin, flightNo);
    std::cout << "Enter Origin: "; std::getline(std::cin, origin);
    std::cout << "Enter Destination: "; std::getline(std::cin, departure);
    std::cout << "Enter Departure Date and Time (YYYY-MM-DD-HH:MM): "; std::getline(std::cin, dep_date);
    std::cout << "Enter Arrival Date and Time (YYYY-MM-DD-HH:MM): "; std::getline(std::cin, arr_date);
    std::cout << "Enter Aircraft Type: "; std::getline(std::cin, type);
    std::cout << "Enter Total Seats: "; std::getline(std::cin, seats);
    std::cout << "Enter Status (Scheduled/Delayed/Canceled): "; std::getline(std::cin, status);
    std::cout << "Enter Flight Cost in (USD): "; std::getline(std::cin, cost);

    Reports::OpLogTypes opLog;
    if (status == "Scheduled") 
    {
        opLog = Reports::OpLogTypes::Flight_Scheduled;
    }
    else if (status == "Delayed")
    {
        opLog = Reports::OpLogTypes::Flight_Delayed;
    } 
    else if (status == "Canceled") 
    {
        opLog = Reports::OpLogTypes::Flight_Canceled;
    }

    Reports logSystem;
    logSystem.logMaintenanceReport(Reports::MaintLogTypes::Utilization,type+" in flight "+flightNo);
    logSystem.logOperatoinalReport(opLog);

    return add_flight_priv(flightNo, origin, departure, dep_date, arr_date, type, seats, status, cost);
}

void FlightSystem::remove_flight(bool user_input, std::string flightNo) {
    if (user_input) {
        std::cout << "Enter Flight Number: ";
        std::cin >> flightNo;
    }
    auto old_size = flights.size();
    flights.erase(std::remove_if(flights.begin(), flights.end(),
        [&flightNo](const std::shared_ptr<Flight>& f) { return f->get_flightNum() == flightNo; }),
        flights.end());

    if (flights.size() == old_size) 
    {
        throw std::runtime_error("Flight number entered is not correct");
    }
}

std::shared_ptr<Aircraft> FlightSystem::update_flight() {
    std::string num;
    std::cout << "Enter Flight Number to Update: "; std::cin >> num;
    std::cout << "Select update option:\n1. Flight Details\n2. Crew Assignments\n3. Status\n4. Back\nEnter choice: ";
    int choice; std::cin >> choice;
    switch (choice) {
        case 1: remove_flight(false, num); return add_flight();
        case 2: assign_crew(num); break;
        case 3: update_flight_status(num); break;
        default: break;
    }
    return nullptr;
}

void FlightSystem::update_flight_status(std::string& num) {
    std::string status;
    std::cout << "Enter New Status (Scheduled/Delayed/Canceled): ";
    std::cin >> status;
    Flight::flightStatus s;
    if (status == "Scheduled") s = Flight::flightStatus::Scheduled;
    else if (status == "Delayed") s = Flight::flightStatus::Delayed;
    else if (status == "Canceled") s = Flight::flightStatus::Canceled;
    else throw std::runtime_error("Invalid flight status");
    for (auto& flight : flights)
        if (flight->get_flightNum() == num)
        {
            flight->updateStatus(s);
            return;            
        }
    
        throw std::runtime_error("flight number incorrect");

}

void FlightSystem::assign_crew(std::string& num) {
    std::shared_ptr<Flight> myflight;
    for (auto& f : flights)
        if (f->get_flightNum() == num) myflight = f;

    if (!myflight) throw std::runtime_error("Flight not found");

    float MAX_MINUS_PER_PILOT = 5 * 60;
    float num_pilots = 1.0*myflight->get_flight_hours() / MAX_MINUS_PER_PILOT;
    num_pilots = std::ceil(num_pilots);

    std::cout<<"Flight hours = "<<myflight->get_flight_hours()/60.0<<" , You have to assign "<<num_pilots<<" pilot/s:\n";
    std::string id;

    for(int i = 0 ; i < num_pilots;i++)
    {
        std::cout << "Available Pilots:\n";
        for (auto& c : crew)
            if (c->getRole() == "Pilot" && c->isCrewAvailable())
                c->displayUser();

        std::cout << "Select Pilot by ID: "; std::cin >> id;
        for (auto& c : crew)
            if (c->getID() == id) myflight->set_crew(c);
    }

    std::cout << "Available Attendants:\n";
    for (auto& c : crew)
        if (c->getRole() == "Attendant" && c->isCrewAvailable())
            c->displayUser();

    std::cout << "Select Attendant by ID: "; std::cin >> id;
    for (auto& c : crew)
        if (c->getID() == id) myflight->set_crew(c);
}

std::chrono::system_clock::time_point FlightSystem::parseDateTime(const std::string& str) {
    std::tm tm = {};
    std::istringstream ss(str);
    ss >> std::get_time(&tm, "%Y-%m-%d-%H:%M");
    if (ss.fail()) throw std::runtime_error("Invalid datetime: " + str);
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

std::chrono::system_clock::time_point FlightSystem::parseDate(const std::string& str) const {
    std::tm tm = {};
    std::istringstream ss(str);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    if (ss.fail()) throw std::runtime_error("Invalid date: " + str);
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

std::shared_ptr<Aircraft> FlightSystem::add_flight_priv(const std::string& flightNo, const std::string& origin, const std::string& departure,
                                   const std::string& dep_date, const std::string& arr_date,
                                   const std::string& type, const std::string& seats,
                                   const std::string& status, const std::string& c) {
    std::shared_ptr<Aircraft> aircraft = std::make_shared<Aircraft>(type, std::stoi(seats),false);
    
    Flight::flightStatus s;
    if (status == "Scheduled") 
    {
        s = Flight::flightStatus::Scheduled;
    }
    else if (status == "Delayed")
    {
        s = Flight::flightStatus::Delayed;
    } 
    else if (status == "Canceled") 
    {
        s = Flight::flightStatus::Canceled;
    }
    else throw std::runtime_error("Invalid status");

    flights.push_back(std::make_shared<Flight>(flightNo, origin, departure, aircraft, s,
                                               parseDateTime(dep_date), parseDateTime(arr_date), std::stoi(c)));
    
    return aircraft;

}
bool FlightSystem::searchFlight() const
{
    std::string ori, desti, date;
    std::cin.ignore();
    std::cout << "Enter Origin: "; std::getline(std::cin,ori);
    std::cout << "Enter Destination: "; std::getline(std::cin,desti);
    std::cout << "Enter Departure Date (YYYY-MM-DD): "; std::getline(std::cin,date);
    auto date_formatted = parseDate(date);

    std::cout << "Available Flights:\n";
    int i = 0;
    for (auto& flight : flights) {
        if (flight->isFlightMatch(ori, desti, date_formatted)) {
            std::cout << ++i << ". ";
            flight->displayFlight();
        }
    }
    if (i == 0) {
        std::cout << "No Flights available.\n";
        return false;
    }
    return true;
}
std::shared_ptr<Reservation> FlightSystem::bookFlight(const std::shared_ptr<Passenger>& p,bool agent) 
{
    if(!agent)
    {
        if (!searchFlight()) 
        {
            return nullptr;
        }
    }

    std::string flightNum, seatNum, payMethod, payDetails;
    std::cout << "Enter Flight Number: "; std::cin >> flightNum;

    std::shared_ptr<Flight> myflight;
    for (auto& flight : flights) {
        if (flight->get_flightNum() == flightNum) {
            myflight = flight;
            break;
        }
    }
    if (!myflight) return nullptr;

    bool Wlist = false;

    if(myflight->isFlightFull())
    {
        std::string choice;
        while(true)
        {
            std::cout << "Flight is full, Enter 1 to be listed on the waiting list or 0 to quit\nYour choice: ";
            std::cin>>choice;
            if (choice == "0") {
                return nullptr;
            }
            else if(choice == "1")
            {   
                Wlist = true;
                std::cout<<"You will be listed on the waiting list\n";
                break;
            }
            else
            {
                std::cout<<"Wrong Input!!\n";
            }
        }
    }
    else
    {
        while (true) 
        {
            std::cout << "Enter Seat Number (1 to " << myflight->get_flightSize() << "): ";
            std::cin >> seatNum;
            if (!(myflight->book_seat(std::stoi(seatNum)))) {
                std::cout << "Seat not available.\n";
                continue;
            }
            break;
        }
    }


    while (true) {
        std::cout << "Enter Payment Method (Credit Card/Cash/PayPal): ";
        std::cin.ignore();
        std::getline(std::cin,payMethod);
        if (payMethod != "Credit Card" && payMethod != "Cash" && payMethod != "PayPal") {
            std::cout << "Invalid method.\n";
            continue;
        }
        break;
    }
    std::cout << "Enter Payment Details: (N/A if Cash): "; std::cin >> payDetails;

    if(Wlist)
    {
        waitList list;
        list.addWaitList(myflight->get_flightNum(),p->get_id(),payMethod,payDetails,std::to_string(myflight->get_flight_cost()));
        return nullptr;
    }
    
    ReservationManager R;
    auto booking = std::make_shared<Reservation>(p, myflight, std::stoi(seatNum), payMethod, payDetails, myflight->get_flight_cost());

    R.addBooking(booking);
    return booking;
    // return nullptr;
}


void FlightSystem::display_all_flights() const
{   
    int i = 1;
    for(auto&flight : flights)
    {   
        std::cout<<"\n------------------------\n"<<i++<<". \n";
        flight->displayFlight();
    }
}


void FlightSystem::update_flights()
{
    for(auto & flight:flights) flight -> reset_Seats_av();

    std::fstream reservations_file;
    reservations_file.open("database/reservations.csv");

    if(!reservations_file.is_open())
    {
        std::cout<<"Error";
        while(1);
    }

    std::string line;
    while(std::getline(reservations_file,line))
    {
        std::stringstream ss(line);
        std::string temp,flight_id,seat_num;
        std::getline(ss,temp,',');
        std::getline(ss,temp,',');
        std::getline(ss,flight_id,',');
        std::getline(ss,seat_num,',');
        
        for(auto & flight:flights)
        {
            if(flight->get_flightNum() == flight_id)
            {
                flight->book_seat(stoi(seat_num));
            }
        }

    }
}


std::shared_ptr<Flight> FlightSystem::get_flight(const std::string& fNum)
{
    for(auto & flight : flights)
    {
        if(flight->get_flightNum() == fNum)
            return flight;
    }
    return nullptr;
}