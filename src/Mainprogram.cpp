#include"../inc/Mainprogram.h"
#include<iostream>



void MainProgram::run(){
    UserStorage userstorage;
    FlightStorage flightstorage;
    AircraftStorage aircraftstorage;
    CrewStorage crewStorage;
    ReservationStorage reservationstorage;
    std::string username, password;

    // --- Load all data once at startup ---
    crewStorage.loadCrew();
    aircraftstorage.loadAircrafts();
    flightstorage.loadFlights(aircraftstorage, crewStorage);
    reservationstorage.loadReservations(flightstorage);
    userstorage.loadUsers(flightstorage, reservationstorage);

    Authentication authentication(userstorage);

    bool running = true;
    while (running) {
        std::cout << "\n==============================================\n";
        std::cout << "   Welcome to Airline Reservation System\n";
        std::cout << "==============================================\n";
        std::cout << "-------------- Login --------------\n";
        std::cout << "Username: ";
        std::cin >> username;
        std::cout << "Password: ";
        std::cin >> password;

        User* user = authentication.login(username, password);

        if (user == nullptr) {
            std::cout << "\nInvalid username or password. Try again? (y/n): ";
            char choice;
            std::cin >> choice;
            if (choice == 'n' || choice == 'N') {
                running = false;
            }
            continue; // back to login
        }

        std::cout << "\nLogin successful! Welcome, " << user->getusername() << "!\n";

        // --- Delegate to the specific user menu ---
        if (Administrator* admin = dynamic_cast<Administrator*>(user)) {
            admin->handleMenuChoice(flightstorage, aircraftstorage, userstorage, crewStorage, reservationstorage);
        } 
        else if (BookingAgent* agent = dynamic_cast<BookingAgent*>(user)) {
            agent->handleMenuChoice(flightstorage, reservationstorage, userstorage);
        } 
        else if (Passenger* passenger = dynamic_cast<Passenger*>(user)) {
            passenger->handleMenuChoice(flightstorage, reservationstorage);
        } 
        else {
            std::cout << "Unknown user role.\n";
        }

        // When user logs out, just loop back to login again
        std::cout << "\nUser logged out successfully.\n";
        std::cout << "Return to login screen? (y/n): ";
        char again;
        std::cin >> again;
        if (again == 'n' || again == 'N') {
            running = false;
        }
    }

    // Save all data at the end of the program 
    crewStorage.saveCrew();
    aircraftstorage.saveAircrafts();
    flightstorage.saveFlights();
    reservationstorage.saveReservations();
    userstorage.saveUsers();
    
}