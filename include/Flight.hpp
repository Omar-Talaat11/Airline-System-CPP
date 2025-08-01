
#pragma once
#include <chrono>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include "Aircraft.hpp"
#include "Users.hpp"

#include "Reservation.hpp"

class Flight {
public:

    enum class flightStatus { Scheduled, Delayed, Canceled, On_Time };
    using timeType = std::chrono::system_clock::time_point;

    Flight(const std::string& flight_num, const std::string& o, const std::string& d,
           const std::shared_ptr<Aircraft>& air_craft, flightStatus s,
           const timeType& dep, const timeType& arr, int c);

    std::string get_flightNum() const;
    int get_flightSize() const;
    bool book_seat(int seat_num);
    bool unbook_seat(int seat_num);
    std::string get_flight_string();
    void set_crew(std::shared_ptr<Crew_Member> member);
    void displayFlight();
    bool isFlightMatch(const std::string& orgi, const std::string& desti, const timeType& time) const;
    void updateStatus(flightStatus newStatus);
    std::string get_travel_details() const;
    int get_flight_cost() const;
    const std::string formatDateTime(const timeType& tp);
    std::string get_flight_departure();
    std::string get_flight_arrival_destination() const;
    std::string get_flight_boarding();
    int get_flight_hours() const;
    void reset_Seats_av();
    bool isFlightFull();

private:
    std::string flightNum;
    std::string origin;
    std::string destination;
    std::shared_ptr<Aircraft> aircraft;
    flightStatus status;
    int cost;
    timeType departureTime;
    timeType arrivalTime;
    std::vector<std::shared_ptr<Crew_Member>> Crew;

    class seatMap {
    public:
        seatMap(int seats_num);
        bool book_seat(int num);
        bool unbook_seat(int num);
        int seats_count();
        void resetMap();
    private:
        std::map<int, bool> seats_availability;
    } Seats;

};

class FlightSystem {
public:
    FlightSystem();
    ~FlightSystem();
    std::shared_ptr<Aircraft> add_flight();
    void remove_flight(bool user_input = true, std::string flightNo = "");
    std::shared_ptr<Aircraft> update_flight();
    void display_all_flights() const;
    std::shared_ptr<Reservation> bookFlight(const std::shared_ptr<Passenger>& p,bool agent = false);
    bool searchFlight() const;

    void update_flights();
    static std::shared_ptr<Flight> get_flight(const std::string& fNum);
    
private:
    static std::vector<std::shared_ptr<Flight>> flights;
    std::vector<std::shared_ptr<Crew_Member>> crew;
    std::fstream flights_file;
    std::fstream crew_file;

    std::shared_ptr<Aircraft> add_flight_priv(const std::string& flightNo, const std::string& origin, const std::string& departure,
                         const std::string& dep_date, const std::string& arr_date,
                         const std::string& type, const std::string& seats,
                         const std::string& status, const std::string& c);

    std::chrono::system_clock::time_point parseDateTime(const std::string& dateTimeStr);
    std::chrono::system_clock::time_point parseDate(const std::string& dateStr) const;
    void assign_crew(std::string& num);
    void update_flight_status(std::string& num);
};
