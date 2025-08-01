#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <memory>
#include <fstream>
#include <sstream>
#include <set>
#include <vector>

class User {
public:
    enum class accessLevel { Admin, Agent, Passenger, None };

    User(const std::string& n, const std::string& i, accessLevel l);
    virtual bool checkAccessLevel(accessLevel level) const = 0;
    virtual void displayUser() const = 0;
    const std::string& get_name() const;
    const std::string& get_id() const;
protected:
    std::string name;
    std::string id;
    accessLevel access_level;
};

class Administrator : public User {
public:
    Administrator(const std::string& name, const std::string& id);
    bool checkAccessLevel(accessLevel level) const override;
    void displayUser() const override;
};

class BookingAgent : public User {
public:
    BookingAgent(const std::string& name, const std::string& id);
    bool checkAccessLevel(accessLevel level) const override;
    void displayUser() const override;
};

class Passenger : public User {
public:
    Passenger(const std::string& name, const std::string& id);
    bool checkAccessLevel(accessLevel level) const override;
    void displayUser() const override;
};

class Crew_Member : public User {
public:
    enum class Role { Pilot, Attendant };

    Crew_Member(const std::string& name, const std::string& id, Role r, bool av = true);
    bool checkAccessLevel(accessLevel level) const override;
    void displayUser() const override;

    bool isCrewAvailable() const;
    const std::string getRole() const;
    void setCrewAvailable(bool a);
    const std::string& getID() const;
    const std::string get_crew_string() const;

private:
    Role role;
    bool isAvailable;
};

class userManager {
private:
    std::shared_ptr<User> currentUser;
    std::fstream file;

    std::string hashPassword(const std::string& password);
    std::shared_ptr<User> checkLogin(std::string& username, std::string& password);

public:
    userManager();
    ~userManager();

    bool loginUser(User::accessLevel level);
    void create_user(std::string& username, std::string& password, User::accessLevel level,
                     std::string& name, std::string& id);
    void remove_user(const std::string& rem_username);
    void update_user(const std::string& upd_username, std::string& username, std::string& password,
                     User::accessLevel level, std::string& name, std::string& id);
    std::shared_ptr<Passenger> get_user_object() const;

    static std::shared_ptr<Passenger> get_user(const std::string& id);
};

class loyalityManager
{
    private:
    std::shared_ptr<Passenger> currentUser;
    std::fstream file;
    int discount_points;
    struct Contact
    {
        std::string number;
        std::string email;
    }contact_details;
    
    std::set<std::string> preferences;
    std::vector<std::string> history;
    
    public:
    loyalityManager(std::shared_ptr<Passenger> user);
    
    int get_discount_points() const;

    void add_discount_points(int value);

    void add_preference(const std::string & pref);

    void add_history(const std::string & hist);

    ~loyalityManager();
};