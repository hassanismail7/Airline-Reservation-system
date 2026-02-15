#include "../inc/Passenger.h"
#include <iostream>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib> 

Passenger::Passenger(const std::string& uname, const std::string& pwd, const std::string& phoneNum, const std::string& mail, const std::string& r)
    : User(uname, pwd, r, phoneNum, mail) {}

// Add a reservation
void Passenger::addReservation(std::shared_ptr<Reservation> reservation) {
    reservations.push_back(reservation);
}

// Remove a reservation by ID
void Passenger::removeReservation(const std::string& reservationId) {
    reservations.erase(
        std::remove_if(reservations.begin(), reservations.end(),
            [&](const std::shared_ptr<Reservation>& res) {
                return res->getReservationId() == reservationId;
            }),
        reservations.end());
}

// Display all reservations
void Passenger::displayReservations() const {
    if (reservations.empty()) {
        std::cout << "No reservations found.\n";
        return;
    }
    std::cout << "=== Reservations for " << username << " ===\n";
    for (const auto& res : reservations) {
        res->displayInfo();
        std::cout << "---------------------------\n";
    }
}

// Getter for reservations
const std::vector<std::shared_ptr<Reservation>>& Passenger::getReservations() const {
    return reservations;
}

// Display passenger info
void Passenger::displayInfo() const {
    std::cout << "=== Passenger Info ===\n";
    std::cout << "Username : " << username << "\n";
    std::cout << "Email    : " << email << "\n";
    std::cout << "Phone    : " << phone << "\n";
    std::cout << "Role     : " << role << "\n";
}


void Passenger::bookFlight(FlightStorage& flightstorage,ReservationStorage& reservationstorage){
std::string flightnumber,seatnumber,paymentmethod,paymentdetails,reservationId;
std::cout<<"Enter the Flight Number you wish to book (or 0 to cancel):";
std::cin>> flightnumber;
if(flightnumber == "0"){
    return;
}
auto flight = flightstorage.getFlight(flightnumber);
if (!flight) {
    std::cout << "Flight not found.\n";
    return;
}
std::cout << "\nAvailable seats (showing up to 10):\n";
int count = 0;
// iterate through seatMap and print only available seats
for (const auto& seat : flight->getSeatMap()) {
    if (seat.second) {  
        std::cout << seat.first << " ";
        count++;
        if (count >= 10)
         break; 
    }
}
std::cout<<'\n';
std::cout<<"Enter Seat Number:";
std::cin>>seatnumber;
std::cout<<"Enter Payment Method (Credit Card/Cash/PayPal):";
std::cin>>paymentmethod;
std::cout<<"Enter Payment Details:";
std::cin>>paymentdetails;

double amount = flight->getPrice();
bool paymentSuccess = PaymentManager::processPayment(paymentmethod,paymentdetails,amount);

    if (!paymentSuccess) {
        std::cout << "Payment failed. Booking cancelled.\n";
        return;
    }

flight->bookSeat(seatnumber); // Mark this seat number as unavailable

reservationId=reservationstorage.generateReservationId();
auto reservation = std::make_shared<Reservation>(reservationId,username,flight,seatnumber,"confirmed",paymentmethod,paymentdetails);
reservations.push_back(reservation);

std::cout<<"Booking successful!\n";

 // add el reservation da fel ReservationStorage tooo
reservationstorage.getReservationsMap()[reservationId]=reservation;

}


void Passenger::viewMyReservations()const{
    if (reservations.empty()) {
        std::cout << "No reservations found.\n";
        return;
    }
    std::cout << "\n=== My Reservations ===\n";
    for(const auto& r : reservations){
        if(r)
        r->displayInfo();
    }

}


void Passenger::checkIn(){

    std::string reservationId;
    std::cout << "\n--- Check-In ---\n";
    std::cout << "Enter Reservation ID: ";
    std::cin >> reservationId;

    // Find reservation in passenger's own list
    std::shared_ptr<Reservation> targetReservation = nullptr;

    for (auto& res : reservations) {
        if (res->getReservationId() == reservationId) {
            targetReservation = res;
            break;
        }
    }
    if (!targetReservation) {
        std::cout << "Reservation not found in your account.\n";
        return;
    }
    if (targetReservation->getStatus() == "cancelled") {
        std::cout << "This reservation is cancelled. Cannot check in.\n";
        return;
    }
    if (targetReservation->getStatus() == "checked-in") {
        std::cout << "You have already checked in for this flight.\n";
        return;
    }

    auto flight = targetReservation->getFlight();
    std::string depTimeStr = flight->getDepartureTime(); // "2025-10-10T09:00"

    // Extract only the time part after 'T'
    size_t tPos = depTimeStr.find('T');
    if (tPos == std::string::npos) {
        std::cout << "Invalid departure time format.\n";
        return;
    }

    std::string datePart = depTimeStr.substr(0, tPos);
    std::string timePart = depTimeStr.substr(tPos + 1); // "09:00"

    // Parse hours and minutes
    int depHour = 0, depMin = 0;
    char colon;
    std::istringstream timeStream(timePart);
    timeStream >> depHour >> colon >> depMin;

    // Subtract 2 hours for boarding time
    int boardHour = depHour - 2;
    if (boardHour < 0) boardHour += 24; 

    // Generate random gate
    srand((unsigned)time(0));
    int gateNum = rand() % 20 + 1;
    std::string gate = "B" + std::to_string(gateNum);

    // Mark reservation as checked-in
    targetReservation->setStatus("checked-in");

    // Display boarding pass
    std::cout << "\nCheck-In Successful!\n";
    std::cout << "Boarding Pass:\n";
    std::cout << "---------------------------------\n";
    std::cout << "Reservation ID: " << targetReservation->getReservationId() << "\n";
    std::cout << "Passenger: " << username << "\n";
    std::cout << "Flight: " << flight->getFlightNumber() << "\n";
    std::cout << "Origin: " << flight->getOrigin() << "\n";
    std::cout << "Destination: " << flight->getDestination() << "\n";
    std::cout << "Departure: " << depTimeStr << "\n";
    std::cout << "Seat: " << targetReservation->getSeat() << "\n";
    std::cout << "Gate: " << gate << "\n";
    std::cout << "Boarding Time: " 
              << std::setw(2) << std::setfill('0') << boardHour << ":" 
              << std::setw(2) << std::setfill('0') << depMin << "\n";
    std::cout << "---------------------------------\n";
}


void Passenger::displayMenu()const{
        std::cout << "\n--- Passenger Menu ---\n";
        std::cout << "1. Search Flights\n";
        std::cout << "2. View My Reservations\n";
        std::cout << "3. Check-In\n";
        std::cout << "4. Logout\n";
}

void Passenger::handleMenuChoice(FlightStorage& flightstorage,ReservationStorage& reservationstorage){
    int choice;
    while (true) {
        displayMenu();
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::cout << "\n--- Search Flights ---\n";
                searchFlight(flightstorage);
                bookFlight(flightstorage,reservationstorage);
                break;
            }
            case 2: {
                viewMyReservations();
                break;
            }
            case 3: {
                std::cout << "\n--- Check-In ---\n";
                checkIn();
                break;
            }
            case 4: {
                std::cout << "Logging out...\n";
                return;
            }
            default:
            std::cout << "Invalid choice. Please try again.\n";
            break;
        }
    }
}