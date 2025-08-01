#pragma once

#include <string>
#include <chrono>
#include <iostream>
#include <fstream>
#include <memory>
#include "Reservation.hpp"
#include "Flight.hpp"
#include "Users.hpp"

class boardingPass
{
public:
    using TimeType = std::chrono::system_clock::time_point;

private:
    int res_id;
    std::string pass_name;
    std::string flight_str;
    int seat;
    int gate;
    std::string departure_time;
    std::string boarding_time;

public:
    boardingPass(int res, const std::string& p, const std::string& f, int s, int g, const std::string& dep_t, const std::string& board_t);

    void display_pass() const;
    std::string get_board_string() const;
};


class boardingPassManager
{
private:
    std::fstream file;

public:
    boardingPassManager();
    ~boardingPassManager();

    bool check_pass(const std::string& res);
    std::shared_ptr<Flight> add_new_pass(const std::string& res, const std::string& pass);
};