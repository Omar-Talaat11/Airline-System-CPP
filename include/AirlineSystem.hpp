#pragma once

#include "Flight.hpp"
#include "reports.hpp"
#include "boardingPass.hpp"

class AirlineSystem
{
private:
    FlightSystem flightSystem;
    AircraftsManager aircraftSystem;
    userManager currentUser;
    Reports logSystem;
    boardingPassManager BoardingSystem;

    int main_menu() const;

    // Passenger Operations
    void passengerLoop();
    void passenger_search_flights();
    void passenger_displayReservations() const;
    void passenger_checkin();
    void passenger_cancelReservation();

    // Admin Operations
    void adminLoop();
    void admin_manageFligts();
    void adminManageAircrafts();
    void adminManageUsers();
    void adminUserOperations(int operation);
    void adminGenerateReports();

    // Agent Operations
    void agentLoop();
    void agentBookFlight();
    void agentRemoveBooking();
    void agentModifyBooking();

public:
    void userLoop();
};
