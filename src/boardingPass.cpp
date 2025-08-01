#include "../include/boardingPass.hpp"

boardingPass::boardingPass(int res, const std::string& p, const std::string& f, int s, int g, const std::string& dep_t, const std::string& board_t)
    : res_id(res), pass_name(p), flight_str(f), seat(s), gate(g), departure_time(dep_t), boarding_time(board_t) {}

void boardingPass::display_pass() const
{
    std::cout << "Check-In Successful!\n"
              << "\nBoarding Pass:\n"
              << "-----------------------------\n";
    std::cout << "Reservation ID: " << res_id << "\n"
              << "Passenger: " << pass_name << "\n"
              << "Flight: " << flight_str << "\n"
              << "Departure: " << departure_time << "\n"
              << "Seat: " << seat << "\n"
              << "Gate: " << gate << "\n"
              << "Boarding Time: " << boarding_time << "\n"
              << "-----------------------------\n";
}

std::string boardingPass::get_board_string() const
{
    return std::to_string(res_id) + "," + pass_name + "," + flight_str + "," + departure_time + "," + std::to_string(seat) + "," + std::to_string(gate) + "," + boarding_time + "\n";
}


boardingPassManager::boardingPassManager()
{
    file.open("database/boardings.csv", std::ios::in | std::ios::out | std::ios::app);

    if (!file.is_open())
        throw std::runtime_error("Boarding file is not opened");
}

bool boardingPassManager::check_pass(const std::string& res)
{
    file.clear();
    file.seekg(0);

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string res_id;
        std::getline(ss, res_id, ',');

        if (res_id == res)
            return false;
    }
    return true;
}

std::shared_ptr<Flight> boardingPassManager::add_new_pass(const std::string& res, const std::string& pass)
{
    ReservationManager R;
    auto res_is_found = R.checkReservation(res, pass);

    if (!res_is_found)
    {
        std::cout << "Reservation ID is not correct\n";
        return nullptr;
    }

    bool not_checkedIn = check_pass(res);

    if (!not_checkedIn)
    {
        std::cout << "Reservation ID is already checked-in\n";
        return nullptr;
    }

    auto [flight_id, seatNum] = res_is_found.value();

    auto user = userManager::get_user(pass);
    auto flight = FlightSystem::get_flight(flight_id);

    if (!flight)
        throw std::runtime_error("Incorrect flight ID");

    boardingPass Boarding(
        std::stoi(res),
        user->get_name(),
        flight->get_travel_details(),
        std::stoi(seatNum),
        12,
        flight->get_flight_departure(),
        flight->get_flight_boarding()
    );

    Boarding.display_pass();

    file.clear();
    file.seekp(0, std::ios::end);
    file << Boarding.get_board_string();

    return flight;
}

boardingPassManager::~boardingPassManager()
{
    if (file.is_open())
        file.close();
}
