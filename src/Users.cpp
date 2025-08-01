
#include "../include/Users.hpp"
#include <iostream>
#include <sstream>
#include <functional>
#include <fstream>
#include <cstdio>
#include <conio.h>

// --- User Base Implementation ---
User::User(const std::string& n, const std::string& i, accessLevel l)
    : name(n), id(i), access_level(l) {}


const std::string& User::get_name() const
{
    std::cout<<"test "<<name<<std::endl;
    return name;
}

const std::string& User::get_id() const
{
    return id;
}

// --- Administrator ---
Administrator::Administrator(const std::string& name, const std::string& id)
    : User(name, id, User::accessLevel::Admin) {}

bool Administrator::checkAccessLevel(accessLevel level) const {
    return level == access_level;
}

void Administrator::displayUser() const {
    std::cout << "User " << name << " is an Administrator"
              << ", with ID: " << id << std::endl;
}

// --- BookingAgent ---
BookingAgent::BookingAgent(const std::string& name, const std::string& id)
    : User(name, id, User::accessLevel::Agent) {}

bool BookingAgent::checkAccessLevel(accessLevel level) const {
    return level == access_level;
}

void BookingAgent::displayUser() const {
    std::cout << "User " << name << " is a Booking Agent"
              << ", with ID: " << id << std::endl;
}

// --- Passenger ---
Passenger::Passenger(const std::string& name, const std::string& id)
    : User(name, id, User::accessLevel::Passenger) {}

bool Passenger::checkAccessLevel(accessLevel level) const {
    return level == access_level;
}

void Passenger::displayUser() const {
    std::cout << "User " << name << " is a Passenger"
              << ", with ID: " << id << std::endl;
}

// --- Crew_Member ---
Crew_Member::Crew_Member(const std::string& name, const std::string& id, Role r, bool av)
    : User(name, id, User::accessLevel::None), role(r), isAvailable(av) {}

bool Crew_Member::checkAccessLevel(accessLevel) const {
    return false;
}

void Crew_Member::displayUser() const {
    if (role == Role::Pilot)
        std::cout << "Pilot ID: " << id << " - Captain " << name << std::endl;
    else
        std::cout << id << " - " << name << std::endl;
}

bool Crew_Member::isCrewAvailable() const {
    return isAvailable;
}

const std::string Crew_Member::getRole() const {
    return (role == Role::Attendant) ? "Attendant" : "Pilot";
}

void Crew_Member::setCrewAvailable(bool a) {
    isAvailable = a;
}

const std::string& Crew_Member::getID() const {
    return id;
}

const std::string Crew_Member::get_crew_string() const {
    std::string r = (role == Role::Attendant) ? "Attendant" : "Pilot";
    std::string i = (isAvailable) ? "True" : "False";
    return id + "," + name + "," + r + "," + i;
}

// --- userManager ---
userManager::userManager() {
    file.open("database/Users.csv", std::ios::in | std::ios::out | std::ios::app);
}

userManager::~userManager() {
    if (file.is_open())
        file.close();
}

std::string userManager::hashPassword(const std::string& password) {
    std::hash<std::string> hasher;
    std::size_t hashValue = hasher(password);
    return std::to_string(hashValue);
}

std::shared_ptr<User> userManager::checkLogin(std::string& username, std::string& password) {
    file.clear();
    file.seekg(0);

    auto hashedPassword = hashPassword(password);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string uname, pword, level, name, id;

        std::getline(ss, uname, ',');
        std::getline(ss, pword, ',');
        std::getline(ss, level, ',');
        std::getline(ss, name, ',');
        std::getline(ss, id, ',');

        if (uname == username && pword == hashedPassword) {
            if (level == "admin") return std::make_shared<Administrator>(name, id);
            if (level == "agent") return std::make_shared<BookingAgent>(name, id);
            if (level == "passenger") return std::make_shared<Passenger>(name, id);
        }
    }
    return nullptr;
}

bool userManager::loginUser(User::accessLevel level) {
    std::string username, password;
    char ch;

    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Password: ";

    while ((ch = _getch()) != '\r') {
        password += ch;
        std::cout << "*";
    }
    std::cout << std::endl;

    auto user = checkLogin(username, password);
    if (user && user->checkAccessLevel(level)) {
        user->displayUser();
        currentUser = user;
        return true;
    }
    return false;
}

std::shared_ptr<Passenger> userManager::get_user_object() const {
    return std::dynamic_pointer_cast<Passenger>(currentUser);
}

void userManager::create_user(std::string& username, std::string& password,
                              User::accessLevel level, std::string& name, std::string& id) {
    if (!currentUser || !currentUser->checkAccessLevel(User::accessLevel::Admin))
        throw std::runtime_error("Incorrect access level");

    std::string password_hash = hashPassword(password);
    file.clear();
    file.seekg(0);

    std::string access;
    switch (level) {
        case User::accessLevel::Admin: access = "admin"; break;
        case User::accessLevel::Agent: access = "agent"; break;
        case User::accessLevel::Passenger: access = "passenger"; break;
        default: throw std::runtime_error("Invalid access level");
    }

    file << username << "," << password_hash << "," << access << "," << name << "," << id << "\n";
}

void userManager::remove_user(const std::string& rem_username) {
    if (!currentUser || !currentUser->checkAccessLevel(User::accessLevel::Admin))
        throw std::runtime_error("Incorrect access level");

    file.clear();
    file.seekg(0);
    std::ofstream tempfile("database/temp.csv");

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string username;
        std::getline(ss, username, ',');

        if (username != rem_username)
        {
            tempfile << line << '\n';
        }
        else{
            std::cout<<"\nUser is removed\n";
        }
    }
    tempfile.close();
    file.close();

    std::remove("database/Users.csv");
    std::rename("database/temp.csv", "database/Users.csv");

    file.open("database/Users.csv", std::ios::in | std::ios::out | std::ios::app);
}

void userManager::update_user(const std::string& upd_username,
                              std::string& username, std::string& password,
                              User::accessLevel level, std::string& name, std::string& id) {
    remove_user(upd_username);
    create_user(username, password, level, name, id);
}

std::shared_ptr<Passenger> userManager::get_user(const std::string& user_id)
{
    std::fstream myFile;
    myFile.open("database/Users.csv", std::ios::in);
    std::string line;
    while (std::getline(myFile, line)) 
    {
        std::stringstream ss(line);
        std::string uname, pword, level, name, id;

        std::getline(ss, uname, ',');
        std::getline(ss, pword, ',');
        std::getline(ss, level, ',');
        std::getline(ss, name, ',');
        std::getline(ss, id, ',');

        if (id == user_id && level == "passenger")
        {
            return std::make_shared<Passenger>(name,id);
        }
    }

    throw std::runtime_error("User not found");

}


loyalityManager::loyalityManager(std::shared_ptr<Passenger> user):currentUser(user)
{
    std::string discount;
    std::string user_name = currentUser->get_name();
    std::replace(user_name.begin(), user_name.end(), ' ', '_');
    std::string file_name = "database/loyality_programs/"+user_name+ "_loyality.csv";
    
    file.open(file_name, std::ios::in | std::ios::out | std::ios::app);

    // Check if file is empty
    file.seekg(0, std::ios::end);
    if (file.tellg() == 0) {
        // File is empty
        discount_points = 0;
        std::cout<<"Please enter your email: ";
        std::cin>>contact_details.email;
        std::cout<<"Please enter your mobile number: ";
        std::cin>>contact_details.number;
        file.clear(); // Clear eof flags
        file.seekg(0); // Reset to beginning
        return;
    }

    // File is not empty, proceed to read
    file.clear();
    file.seekg(0); // Go back to the beginning
    std::getline(file, contact_details.number);
    std::getline(file, contact_details.email);
    std::getline(file, discount);

    try {
        discount_points = std::stoi(discount);
    } catch (...) {
        discount_points = 0; 
    }

    std::string line;
    while (std::getline(file, line)) 
    {
        std::string title,content;
        
        std::stringstream ss(line);
        std::getline(ss, title, ',');
        std::getline(ss, content);
        if(title == "Preference")
            preferences.emplace(content);
        else if(title == "History")
            history.push_back(content);
    }
}

void loyalityManager::add_discount_points(int value)
{
    discount_points += value;
}

void loyalityManager::add_preference(const std::string & pref)
{
    preferences.emplace(pref);
}

void loyalityManager::add_history(const std::string & hist)
{
    history.push_back(hist);
}

int loyalityManager::get_discount_points() const
{
    return discount_points;
}

loyalityManager::~loyalityManager()
{
    std::string user_name = currentUser->get_name();
    std::replace(user_name.begin(), user_name.end(), ' ', '_');
    std::string file_name = "database/loyality_programs/"+user_name + "_loyality.csv";
    
    file.close();
    file.open(file_name,  std::ios::out | std::ios::trunc);

    file<<contact_details.number<<"\n";
    file<<contact_details.email<<"\n";
    file<<discount_points<<"\n";

    for(auto&pref:preferences)
    {
        file<<"Preference,"<<pref<<"\n";
    }
    for(auto&hist:history)
    {
        file<<"History,"<<hist<<"\n";
    }

    file.close();
}
