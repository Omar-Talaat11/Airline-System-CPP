#pragma once

#include <fstream>
#include <sstream>
#include <list>
#include <optional>
#include <tuple>
#include <string>

class waitList
{
private:
    std::fstream file;
    using retType = std::tuple<std::string, std::string, std::string, std::string, std::string>;

public:
    waitList();
    void addWaitList(const std::string& flight_id, const std::string& pass_id,
                     const std::string& payMethod, const std::string& payDetails,
                     const std::string& cost);

    std::optional<retType> checkWaitList(const std::string& flight_id);
};

