#include "../include/Reservation.hpp"
#include "../include/Flight.hpp"
#include <iostream>
#include "../include/waitList.hpp"
int Reservation::reservationCount = 0;


Reservation::Payment::Payment(std::string& m, std::string& d, int a)
    : method(m), details(d), amount(a) {}

Reservation::Reservation(const std::shared_ptr<Passenger>& p, const std::shared_ptr<Flight>& f, int s, std::string& method, std::string& details, int amount,bool ifCancel)
    : passenger(p), flight(f), SeatNum(s), payment(method, details, amount)
{
    reservationID = ++reservationCount;
    if(!ifCancel)
        confirm_reservation();
}


void Reservation::modifyBooking(int s)
{
    if (!flight->book_seat(s))
        throw std::runtime_error("Seat is not available");

    if (!flight->unbook_seat(SeatNum))
        throw std::runtime_error("Unbook Seat is not available");

    SeatNum = s;
}

void Reservation::confirm_reservation() const
{
    std::cout << "\nBooking successful!\n";
    std::cout << "Reservation ID: " << reservationID << std::endl;
    std::cout << "Flight: " << flight->get_travel_details() << std::endl;
    std::cout << "Seat: " << SeatNum << std::endl;
    std::cout << "Total Cost: " << payment.amount << std::endl;
    std::cout << "Payment Method: " << payment.method << std::endl;
}


void Reservation::displayReservation() const
{
    std::cout << "Reservation ID: " << reservationID << std::endl;
    std::cout << "Flight: " << flight->get_travel_details() << std::endl;
    std::cout << "Seat: " << SeatNum << std::endl;
    std::cout << "Total Cost: " << payment.amount << std::endl;
    std::cout << "Payment Method: " << payment.method << std::endl;
};

void Reservation::checkinReservation() const
{
    std::cout<<"Reservation ID: "<<reservationID<<std::endl;
    std::cout<<"Passenger: "<<passenger->get_name()<<std::endl;
    std::cout<<"Flight: "<<flight->get_travel_details()<<std::endl;
    std::cout<<"Departure: "<<flight->get_flight_departure()<<std::endl;
    std::cout<<"Seat: "<<SeatNum<<std::endl;
    std::cout<<"Gate: "<<"B12"<<std::endl;
    std::cout<<"Boarding Time: "<<flight->get_flight_boarding()<<std::endl;
}

int Reservation::getReservationID() const
{
    return reservationID;
}

void Reservation::cancelReservation()
{
    std::cout<<"Reservation ID: "<<reservationID;
    std::cout<<" is canceled\n";
    std::cout << "Total Cost: " << payment.amount << " is refunded through ";
    std::cout << "Payment Method: " << payment.method << std::endl;
}


int Reservation::getCost() const
{
    return payment.amount;
}

std::string Reservation::get_reservation_string() const
{
    return std::to_string(reservationID) + "," + passenger->get_id() + "," + flight->get_flightNum() + "," + std::to_string(SeatNum) + "," + payment.method + "," + payment.details + "," + std::to_string(payment.amount) + "\n";
}


ReservationManager::ReservationManager()
{
    file.open("database/Reservations.csv", std::ios::in | std::ios::out | std::ios::app);
}

void ReservationManager::addBooking(std::shared_ptr<Reservation> reservation)
{
    if (!file.is_open())
        file.open("database/Reservations.csv", std::ios::in | std::ios::out | std::ios::app);

    file << reservation->get_reservation_string();
}

void ReservationManager::removeBooking(const std::string& rem_id)
{
    if (file.is_open()) file.close();

    std::ifstream infile("database/Reservations.csv");
    std::ofstream tempfile("database/temp.csv");

    std::string line;
    bool found = false;
    
    std::string res_id,pass_id,flightID,seatNum;

    while (std::getline(infile, line))
    {
        std::stringstream ss(line);
        std::getline(ss, res_id, ',');

        if (res_id != rem_id)
        {
            tempfile << line << '\n';
        }
        else
        {
            std::cout << "\nReservation is removed\n";
            found = true;
            std::getline(ss, pass_id, ',');
            std::getline(ss, flightID, ',');
            std::getline(ss, seatNum, ',');
        }
    }

    infile.close();
    tempfile.close();

    if (found)
    {
        std::remove("database/Reservations.csv");
        std::rename("database/temp.csv", "database/Reservations.csv");
        waitList list;
        auto reserv = list.checkWaitList(flightID);
        if(reserv)
        {
            auto [F_ID,P_ID,payMethod,payDetails,cost] = reserv.value();

            auto p = userManager::get_user(P_ID);
            auto myflight = FlightSystem::get_flight(F_ID);
            ReservationManager R;
            auto booking = std::make_shared<Reservation>(p, myflight, std::stoi(seatNum), payMethod, payDetails, myflight->get_flight_cost());
            R.addBooking(booking);
        }
    }
    else
    {
        std::cout << "\nBooking ID is not found\n";
        std::remove("database/temp.csv");
    }

    file.open("database/Reservations.csv", std::ios::in | std::ios::out | std::ios::app);
}

void ReservationManager::setReservationID()
{        
    std::string line;
    int max_id = 0;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string id;
        std::getline(ss, id, ',');

        if (stoi(id) > max_id)
        {
            max_id = stoi(id);
        }
    }
    Reservation::reservationCount = max_id;
}

int ReservationManager::deleteReservation(const std::string& id)
{
    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string res_id,pass_id,flight_id,seatNum,payMethod,payDetails,payAmount;
        std::getline(ss, res_id, ',');
        std::getline(ss, pass_id, ',');
        std::getline(ss, flight_id, ',');
        std::getline(ss, seatNum, ',');
        std::getline(ss, payMethod, ',');
        std::getline(ss, payDetails, ',');
        std::getline(ss, payAmount, ',');
        
        if (res_id == id)
        {
            std::cout<<"Cancellation Successful!\n"
            <<"-----------------------------\n";
            std::cout<<"Reservation ID: "<<res_id;
            std::cout<<" is canceled\n";
            std::cout << "Total Cost: " << payAmount << " is refunded through ";
            std::cout << "Payment Method: " << payMethod << std::endl;
            std::cout<<"-----------------------------\n";
            removeBooking(id);
            return stoi(payAmount);
        }
    }
    return -1;
}
void ReservationManager::displayReservations(const std::string& id)
{
    std::string line;
    int i = 1;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string res_id,pass_id,flight_id,seatNum,payMethod,payDetails,payAmount;
        std::getline(ss, res_id, ',');
        std::getline(ss, pass_id, ',');
        std::getline(ss, flight_id, ',');
        std::getline(ss, seatNum, ',');
        std::getline(ss, payMethod, ',');
        std::getline(ss, payDetails, ',');
        std::getline(ss, payAmount, ',');
        

        if (pass_id == id)
        {
            std::cout<<i++<<". ";
            std::cout << "Reservation ID: " << res_id << std::endl;
            std::cout << "Flight: " << flight_id << std::endl;
            std::cout << "Seat: " << seatNum << std::endl;
            std::cout << "Total Cost: " << payAmount << std::endl;
            std::cout << "Payment Method: " << payMethod << std::endl;
        }
    }
    if(i==1)
        std::cout<<"\n--- You don't have any reservations yet!! ---\n";
}


std::optional<std::pair<std::string, std::string>> ReservationManager::checkReservation(const std::string& R_id,const std::string& P_id) 
{
    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string res_id,pass_id,flight_id,seatNum;
        std::getline(ss, res_id, ',');
        std::getline(ss, pass_id, ',');
        std::getline(ss, flight_id, ',');
        std::getline(ss, seatNum, ',');
        

        if (pass_id == P_id && res_id == R_id)
        {
            return std::make_pair(flight_id, seatNum);
        }
    }

    return std::nullopt;
}

ReservationManager::~ReservationManager()
{
    if (file.is_open())
        file.close();
}
