#include "../include/waitList.hpp"
#include <stdexcept>

waitList::waitList()
{
    file.open("database/Waitlist.csv", std::ios::in | std::ios::out | std::ios::app);
    if (!file.is_open())
        throw std::runtime_error("WaitList file error");
}

void waitList::addWaitList(const std::string& flight_id, const std::string& pass_id,
                           const std::string& payMethod, const std::string& payDetails,
                           const std::string& cost)
{
    file << flight_id + "," + pass_id + "," + payMethod + "," + payDetails + "," + cost + "\n";
}

std::optional<waitList::retType> waitList::checkWaitList(const std::string& flight_id)
{
    file.clear();
    file.seekg(0);

    std::optional<retType> found = std::nullopt;
    std::ofstream tempfile("database/temp.csv");

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string F_ID, P_ID, payMethod, payDetails, cost;
        std::getline(ss, F_ID, ',');

        if (flight_id != F_ID)
        {
            tempfile << line << '\n';
        }
        else
        {
            std::getline(ss, P_ID, ',');
            std::getline(ss, payMethod, ',');
            std::getline(ss, payDetails, ',');
            std::getline(ss, cost, ',');

            found = std::make_tuple(F_ID, P_ID, payMethod, payDetails, cost);
        }
    }

    tempfile.close();
    file.close();

    std::remove("database/Waitlist.csv");
    std::rename("database/temp.csv", "database/Waitlist.csv");

    file.open("database/Waitlist.csv", std::ios::in | std::ios::out | std::ios::app);

    return found;
}
