#include"../inc/Flight.h"
#include<iostream>

Flight::  Flight(const std::string& fNumber, const std::string& orig, const std::string& dest, const std::string& dep, const std::string& arr,
        const std::string& stat, std::shared_ptr<Aircraft> ac,std::vector<std::shared_ptr<CrewMember>> creww,double price) : flightNumber(fNumber), origin(orig), destination(dest), departureTime(dep), arrivalTime(arr),
       status(stat), aircraft(ac), crewlist(creww),ticket_price(price)
    {
        // Initialize all seats as available 
        char seatLetter[] = {'A','B','C','D','E','F'};
        for (int i = 1; i <= aircraft->gettotalSeats() / 6; i++) {
            for (char letter : seatLetter) {
                seatMap[std::to_string(i) + letter] = true;
            }
        }
    }
 //getters
std::string Flight:: getFlightNumber() const { return flightNumber; }
std::string Flight:: getOrigin() const{ return origin; }
std::string Flight::getDestination() const { return destination; }
std::string Flight:: getDepartureTime() const { return departureTime; }
std::string Flight::getArrivalTime() const { return arrivalTime; }
std::string Flight:: getstatus() const{ return status; }
std::string Flight::getAircraft_type() const { return aircraft->getType(); }
int Flight:: getTotalSeats() const { return aircraft->gettotalSeats(); }
std::string Flight:: getAircraftModel() const{ return aircraft->getModel(); }
bool Flight::isAircraftAvailable(){ return aircraft->isAvailable();}
std::shared_ptr<Aircraft> Flight::getAircraft(){ return aircraft;}
int Flight::getflightHours()const{ return flightHours;}
std::vector<std::shared_ptr<CrewMember>>& Flight::getcrewlist(){ return crewlist;}
double Flight::getPrice() const { return ticket_price; }


 //setters
void Flight::setOrigin(const std::string& newOrigin) { origin = newOrigin; }
void Flight::setDestination(const std::string& newDestination) { destination = newDestination; }
void Flight::setDepartureTime(const std::string& newDepartureTime) { departureTime = newDepartureTime; }
void Flight::setArrivalTime(const std::string& newArrivalTime) { arrivalTime = newArrivalTime; }
void Flight::setStatus(const std::string& newStatus) { status = newStatus; }
void Flight::setflightHours(int h){ flightHours=h;}
void Flight::setPrice(double p){ ticket_price=p;}


void Flight::displayInfo() const{
    int available_seats=getAvailableSeatCount();
    std::cout << "Flight Number : " << flightNumber << '\n';
    std::cout << "Origin        : " << origin << '\n';
    std::cout << "Destination   : " << destination << '\n';
    std::cout << "Departure Time: " << departureTime << '\n';
    std::cout << "Arrival Time  : " << arrivalTime << '\n';
    std::cout << "Status        : " << status << '\n';
    std::cout << "Available Seats:" <<available_seats <<'\n';
    std::cout << "Ticket Price  :"  <<ticket_price <<'\n';
    std::cout << "Aircraft ID   : " << aircraft->getID() << '\n';
    std::cout << "----------------------------------------\n";

}

const std::unordered_map<std::string, bool>& Flight::getSeatMap() const {
        return seatMap;
    }

int Flight::getAvailableSeatCount() const {
    int count = 0;
        for (const auto& seat : seatMap) {
            if (seat.second) { // true = available
                count++;
            }
        }
        return count;
    }

void Flight::bookSeat(const std::string& seatNumber){
    auto it = seatMap.find(seatNumber);
    if (it != seatMap.end()) {
        if (it->second) { // seat is available
            it->second = false; // mark as booked
            std::cout << "Seat " << seatNumber << " booked successfully.\n";
        } else {
            std::cout << "Seat " << seatNumber << " is already booked.\n";
        }
    } else {
        std::cout << "Invalid seat number.\n";
    }
}

void Flight::cancelSeat(const std::string& seatNumber) {
    auto it = seatMap.find(seatNumber);
    if (it != seatMap.end()) {
        it->second = true; // mark as available again
        std::cout << "Seat " << seatNumber << " is now available again.\n";
    } else {
        std::cout << "Invalid seat number.\n";
    }
}

bool Flight::isSeatAvailable(const std::string& seatnum) {
    auto it = seatMap.find(seatnum);
    if (it == seatMap.end()) {
        std::cout << "This seat number doesn't exist.\n";
        return false;
    }
    return it->second; 
}
