#include "../include/AirlineSystem.hpp"

int AirlineSystem::main_menu() const
{
    std::string choice;

    std::cout<<"Welcome to Airline Reservation and Management System\n"<<
            "Please select your role:\n"<<
            "1. Administrator\n"<<
            "2. Booking Agent\n"<<
            "3. Passenger\n"
            <<"Enter Choice: ";

    std::cin>>choice;

    if(choice != "1" && choice != "2" && choice != "3") throw std::runtime_error("Incorrect first choice");

    ReservationManager R;
    R.setReservationID();

    return stoi(choice);
}

void AirlineSystem::passenger_search_flights()
{
    loyalityManager userLoyality(currentUser.get_user_object());
    std::cout<<"\n--- Search Flights ---\n";
    auto reservation = flightSystem.bookFlight(currentUser.get_user_object());

    if(reservation != nullptr)
    {
        int discount = userLoyality.get_discount_points();
        if(discount)
        {
            std::string choice;
            std::cout<<"You have: "<<discount<<" Discount Points\n";            
            while(true)
            {
                std::cout<<"Enter 1 to redeem them or 0 to save them: ";
                std::cin>>choice;
                if(choice == "1")
                {
                    std::cout<<discount<<" Discount is applied!\n";
                    userLoyality.add_discount_points(-discount);
                    break;
                }
                else if(choice == "0")
                {
                    break;
                }
                else
                {
                    std::cout<<discount<<"Wrong Input\n";
                }
            }
        }
        logSystem.logUserReport(Reports::UserLogTypes::Book,currentUser.get_user_object()->get_id());
        logSystem.logOperatoinalReport(Reports::OpLogTypes::Reservation_Made);
        logSystem.logOperatoinalReport(Reports::OpLogTypes::Revenue_Income,std::to_string(reservation->getCost()));
        userLoyality.add_discount_points((reservation->flight->get_flight_cost())/10);
        flightSystem.update_flights();
    }
}

void AirlineSystem::passenger_displayReservations() const
{
    ReservationManager R;
    R.displayReservations(currentUser.get_user_object()->get_id());
}

void AirlineSystem::passenger_checkin()
{
    std::string res,pass;
    std::cout<<"\n--- Check-In ---\n";
    ReservationManager R;
    std::cout<<"Enter Reservation ID: ";
    std::cin>>res;
    std::cout<<"Enter Passenger ID: ";
    std::cin>>pass;

    auto flight = BoardingSystem.add_new_pass(res,pass);

    if(!flight)
    {
        throw std::runtime_error("Error during boarding");
    }

    
    loyalityManager userLoyality(currentUser.get_user_object());
    userLoyality.add_history(flight->get_flight_string());
    userLoyality.add_preference(flight->get_flight_arrival_destination());
}

void AirlineSystem::passenger_cancelReservation()
{
    std::string res;
    std::cout<<"\n--- Cancel Reservation ---\n"
                <<"Enter Reservation ID: ";
    std::cin>>res;

    ReservationManager R;
    int amount = R.deleteReservation(res);

    if(amount != -1)
    {
        loyalityManager userLoyality(currentUser.get_user_object());
        userLoyality.add_discount_points(-amount);
        logSystem.logUserReport(Reports::UserLogTypes::Cancel,currentUser.get_user_object()->get_id());
        flightSystem.update_flights();
    }
    else
        std::cout<<"Reservation id is not found\n";

}

void AirlineSystem::passengerLoop()
{
    std::cout<<"\n--- Passenger Login ---\n";
    while(currentUser.loginUser(User::accessLevel::Passenger) == false)
    {
        std::cout<<"Username and password are incorrect, please try again\n";
    }
    std::cout<<"\n--- Login successful!! ---\n";

    std::string c;
    while(true)
    {
        try
        {
        std::cout<<"\n--- Passenger Menu ---\n"
                    <<"1. Search Flights\n"
                    <<"2. View My Reservations\n"
                    <<"3. Check-In\n"
                    <<"4. Cancel Reservation\n"
                    <<"5. Logout\n"
                    <<"Enter choice: ";
        std::cin>>c;

        int choice = stoi(c);

        switch(choice)
        {
        case(1): // Search Flights
            passenger_search_flights();
            break;
        case(2): // View My Reservations
            passenger_displayReservations();
            break;
        case(3): // Check-In
            passenger_checkin();
            break;
        case(4): // Cancel Reservation
            passenger_cancelReservation();
            break;
        case(5): // Logout
            std::cout<<"Thank you for using Airline System, see you next time!! <3\n";
            return;
        default:
            std::cout<<"Incorrect choice, please try again\n";
        };
            }
        catch(std::runtime_error& e)
        {
            std::cerr<<"Error: "<<e.what()<<std::endl;
        }
    }

}

void AirlineSystem::admin_manageFligts()
{
    while(true)
    {
        std::cout<<"\n--- Manage Flights ---\n"
                    <<"1. Add New Flight\n"
                    <<"2. Update Existing Flight\n"
                    <<"3. Remove Flight\n"
                    <<"4. View All Flights\n"
                    <<"5. Back to Main Menu\n"
                    <<"Enter choice: ";

        std::string c;

        std::cin>>c;

        int choice = stoi(c);

        switch(choice)
        {
        case(1): // Add New Flight
        {
            auto aircraft = flightSystem.add_flight();
            aircraftSystem.addAircraft(aircraft);
            break;
        }
        case(2): // Update Existing Flight
        {
            auto aircraft = flightSystem.update_flight();
            if(aircraft)    aircraftSystem.addAircraft(aircraft);
            break;
        }
        case(3): // Remove Flight
            flightSystem.remove_flight();
            break;
        case(4): // View All Flights
            flightSystem.display_all_flights();
            break;
        case(5): // Back to Main Menu
            return;
        default:
            std::cout<<"Incorrect choice, please try again\n";
        };
    }
}

void AirlineSystem::adminManageAircrafts()
{
    while(true)
    {
        std::cout<<"\n--- Manage Aircrafts ---\n"
                    <<"1. Add New Aircraft\n"
                    <<"2. Remove Aircraft\n"
                    <<"3. Log Aircraft Maintenance\n"
                    <<"4. Display all aircrafts\n"
                    <<"5. Back to Main Menu\n"
                    <<"Enter choice: ";

        std::string c;

        std::cin>>c;

        int choice = stoi(c);

        switch(choice)
        {
        case(1): // Add New Aircraft
            std::cout<<"\n--- Add New Aircraft ---\n";
            aircraftSystem.addAircraft();
            std::cout<<"\n--- Aircraft Added successfully ---\n";
            break;
        case(2): // Remove Aircraft
            std::cout<<"\n--- Remove Aircraft ---\n";
            aircraftSystem.removeAircraft();
            std::cout<<"\n--- Aircraft Removed successfully ---\n";
            break;
        case(3): // Log Aircraft Maintenance
        {
            std::cout<<"\n--- Log Aircraft Maintenance ---\n";
            aircraftSystem.logMaintenance();
            std::cout<<"\n--- Maintenance Logged successfully ---\n";
            break;
        }
        case(4): // View All Aircrafts
            std::cout<<"\n--- View All Aircrafts ---\n";
            aircraftSystem.displayAircrafts();
            break;
        case(5): // Back to Main Menu
            return;
        default:
            std::cout<<"Incorrect choice, please try again\n";
        };
    }
}


void AirlineSystem::adminUserOperations(int operation)
{
    std::string olduname,username, password,name,id, level;
    User::accessLevel lev;
    std::cin.ignore();
    switch(operation)
    {   
        ///////////////////////////Create new User Account///////////////////////////////
        case(1):
        std::cout<<"Please enter the following information:\n"; 
        std::cout<<"Username: ";                                std::getline(std::cin,username);
        std::cout<<"Password: ";                                std::getline(std::cin,password);
        std::cout<<"Name: ";                                    std::getline(std::cin,name);
        std::cout<<"ID: ";                                      std::getline(std::cin,id);
        std::cout<<"Access Level (Admin,Agent,Passenger): ";    std::getline(std::cin,level);
        if(level == "Admin")          lev = User::accessLevel::Admin;
        else if(level == "Agent")     lev = User::accessLevel::Agent;
        else if(level == "Passenger") lev = User::accessLevel::Passenger;
        else                          lev = User::accessLevel::None;
        currentUser.create_user(username,password,lev,name,id);
        std::cout<<"\nUser Added Succesfully\n"; 
        break;

        ///////////////////////////Update User Account///////////////////////////////
        case(2):
        std::cout<<"Please enter the following information:\n";
        std::cout<<"Current Username: ";                        std::getline(std::cin,olduname);
        std::cout<<"New Username: ";                            std::getline(std::cin,username);
        std::cout<<"Password: ";                                std::getline(std::cin,password);
        std::cout<<"Name: ";                                    std::getline(std::cin,name);
        std::cout<<"ID: ";                                      std::getline(std::cin,id);
        std::cout<<"Access Level (Admin,Agent,Passenger): ";    std::getline(std::cin,level);
        if(level == "Admin")          lev = User::accessLevel::Admin;
        else if(level == "Agent")     lev = User::accessLevel::Agent;
        else if(level == "Passenger") lev = User::accessLevel::Passenger;
        else                          lev = User::accessLevel::None;
        currentUser.update_user(olduname,username,password,lev,name,id);
        std::cout<<"\nUser Updated Succesfully\n"; 
        break;

        ///////////////////////////Delete User Account///////////////////////////////
        case(3):
        std::cout<<"Please enter the following information:\n";
        std::cout<<"Current Username: ";                        std::cin.ignore();std::getline(std::cin,olduname);
        currentUser.remove_user(olduname);
        std::cout<<"\nUser Removed Succesfully\n"; 
        break;
    }
}

void AirlineSystem::adminManageUsers()
{
    std::cout<<"\n--- Manage Users ---\n"
                <<"1. Create new User Account\n"
                <<"2. Update User Account\n"
                <<"3. Delete User Account\n"
                <<"4. Back to Main Menu\n"
                <<"Enter choice: ";

    std::string c;

    std::cin>>c;

    int choice = stoi(c);

    switch(choice)
    {
    case(1): // Create new User Account
        std::cout<<"\nCreate new User Account\n";
        adminUserOperations(1);
        break;
    case(2): // Update User Account
        std::cout<<"\nUpdate User Account\n";
        adminUserOperations(2);
        break;
    case(3): // Delete User Account
        std::cout<<"\nDelete User Account\n";
        adminUserOperations(3);
        break;
    case(4): // Back to Main Menu
        return;
    default:
        std::cout<<"Incorrect choice, please try again\n";
    };
}

void AirlineSystem::adminGenerateReports()
{
    std::cout<<"\n--- Generate Reports ---\n"
                <<"1. Operational Reports\n"
                <<"2. Maintenance Reports\n"
                <<"3. User Activity Reports\n"
                <<"4. Back to Main Menu\n"
                <<"Enter choice: ";

    std::string c;

    std::cin>>c;

    int choice = stoi(c);

    std::string month;
    switch(choice)
    {
    case(1): // Operational Reports
        std::cout<<"\n--- Operational Reports ---\nEnter Month and Year for Report (YYYY-MM): ";std::cin>>month;
        logSystem.displayOperationalReport(month);
        break;
    case(2): // Maintenance Reports
        std::cout<<"\n--- Maintenance Reports ---\nEnter Month and Year for Report (YYYY-MM): ";std::cin>>month;
        logSystem.displayMaintenanceReport(month);
        break;
    case(3): // User Activity Reports
        std::cout<<"\n--- User Activity Reports ---\nEnter Month and Year for Report (YYYY-MM): ";std::cin>>month;
        logSystem.displayUserReport(month);
        break;
    case(4): // Back to Main Menu
        return;
    default:
        std::cout<<"Incorrect choice, please try again\n";
    };

}

void AirlineSystem::adminLoop()
{
    std::cout<<"\n--- Administrator Login ---\n";
    while(currentUser.loginUser(User::accessLevel::Admin) == false)
    {
        std::cout<<"Username and password are incorrect, please try again\n";
    }
    std::cout<<"\n--- Login successful!! ---\n";

    std::string c;
    while(true)
    {
        try{
        std::cout<<"\n--- Administrator Menu ---\n"
                    <<"1. Manage Flights\n"
                    <<"2. Manage Aircraft\n"
                    <<"3. Manage Users\n"
                    <<"4. Generate Reports\n"
                    <<"5. Logout\n"
                    <<"Enter choice: ";

        std::cin>>c;

        int choice = stoi(c);

        switch(choice)
        {
        case(1): // Manage Flights
            admin_manageFligts();
            break;
        case(2): // Manage Aircraft
            adminManageAircrafts();
            break;
        case(3): // Manage Users
            adminManageUsers();
            break;
        case(4): // Generate Reports
            adminGenerateReports();
            break;
        case(5): // Logout
            return;
        default:
            std::cout<<"Incorrect choice, please try again\n";     
        };
        }
        catch(std::runtime_error& e)
        {
            std::cerr<<"Error: "<<e.what()<<std::endl;
        }
    }
}

void AirlineSystem::AirlineSystem::agentBookFlight()
{
    std::string id;
    std::cout<<"\n--- Book a Flight ---\n";
    std::cout<<"Enter Passenger ID: ";std::cin>>id;
    
    auto user = userManager::get_user(id);

    auto reservation = flightSystem.bookFlight(user,true);
    flightSystem.update_flights();
    
    loyalityManager userLoyality(currentUser.get_user_object());
    logSystem.logUserReport(Reports::UserLogTypes::Book,currentUser.get_user_object()->get_id());
    logSystem.logOperatoinalReport(Reports::OpLogTypes::Reservation_Made);
    logSystem.logOperatoinalReport(Reports::OpLogTypes::Revenue_Income,std::to_string(reservation->getCost()));
    userLoyality.add_discount_points((reservation->flight->get_flight_cost())/10);
}

void AirlineSystem::agentRemoveBooking()
{
    std::string id;
    std::cout<<"\n--- Remove a Booking ---\n";
    std::cout<<"Enter Booking ID: ";std::cin>>id;
    ReservationManager R;
    R.removeBooking(id);
    flightSystem.update_flights();
    logSystem.logUserReport(Reports::UserLogTypes::Cancel,currentUser.get_user_object()->get_id());
}

void AirlineSystem::agentModifyBooking()
{
    agentBookFlight();
    std::string id;
    std::cout<<"\n--- Modify a Booking ---\n";
    std::cout<<"Enter Old Booking ID: ";std::cin>>id;
    ReservationManager R;
    R.removeBooking(id); 
    flightSystem.update_flights();
}

void AirlineSystem::agentLoop()
{
    std::cout<<"\n--- Booking Agent Login ---\n";
    while(currentUser.loginUser(User::accessLevel::Agent) == false)
    {
        std::cout<<"Username and password are incorrect, please try again\n";
    }
    std::cout<<"\n--- Login successful!! ---\n";

    std::string c;
    while(true)
    {
        try
        {
        std::cout<<"\n--- Booking Agent Menu ---\n"
                    <<"1. Search Flights\n"
                    <<"2. Book a Flight\n"
                    <<"3. Modify Reservation\n"
                    <<"4. Cancel Reservation\n"
                    <<"5. Logout\n"
                    <<"Enter choice: ";

        std::cin>>c;

        int choice = stoi(c);

        switch(choice)
        {
        case(1): // Search Flights
            flightSystem.searchFlight();
            break;
        case(2): // Book a Flight
            agentBookFlight();
            break;
        case(3): // Modify Reservation
            agentModifyBooking();
            break;
        case(4): // Cancel Reservation
            agentRemoveBooking();
            break;
        case(5): // Logout
            return;
        default:
            std::cout<<"Incorrect choice, please try again\n";     
        };
        }
        catch(std::runtime_error& e)
        {
            std::cerr<<"Error: "<<e.what()<<std::endl;
        }
    }
}

void AirlineSystem::userLoop()
{
    int choice = main_menu();

    switch(choice)
    {
        case(1):
        adminLoop();
        break;
        case(2):
        agentLoop();
        break;
        case(3):
        passengerLoop();
        break;
        default:
        //error
        break;
    };

}

