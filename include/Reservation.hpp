#pragma once

#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <optional>
class Flight;
class Passenger;


class Reservation
{
private:
    static int reservationCount;
    int reservationID;
    std::shared_ptr<Passenger> passenger;
    friend class ReservationManager;
    friend class boardingPassManager;

    int SeatNum;

    struct Payment
    {
        std::string method;
        std::string details;
        int amount;

        Payment(std::string& m, std::string& d, int a);
    } payment;

public:
    std::shared_ptr<Flight> flight;
    Reservation(const std::shared_ptr<Passenger>& p, const std::shared_ptr<Flight>& f, int s, std::string& method, std::string& details, int amount,bool ifCancel=false);
    
    void modifyBooking(int s);
    void confirm_reservation() const;
    int getReservationID() const;
    int getCost() const;
    void displayReservation() const;
    void checkinReservation() const;
    void cancelReservation();
    std::string get_reservation_string() const;
};


class ReservationManager
{
private:
    std::fstream file;

public:
    ReservationManager();
    void setReservationID();
    void addBooking(std::shared_ptr<Reservation> reservation);
    void removeBooking(const std::string& rem_id);
    int deleteReservation(const std::string& id) ;
    void displayReservations(const std::string& id);
    std::optional<std::pair<std::string, std::string>> checkReservation(const std::string& R_id,const std::string& P_id);
    ~ReservationManager();
};