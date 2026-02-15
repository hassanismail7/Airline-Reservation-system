#pragma once
#include<string>
#include<unordered_map>
#include<memory>
#include<vector>
#include"../inc/Aircraft.h"
#include"../inc/CrewMember.h"

class Flight{
private:
std::string flightNumber;
std::string origin;
std::string destination;
std::string departureTime;  
std::string arrivalTime;
std::string status;
int flightHours;
std::shared_ptr<Aircraft> aircraft; //assigned aircraft
std::vector<std::shared_ptr<CrewMember>> crewlist; //assigned crew members
double ticket_price;

//availble seats
std::unordered_map<std::string, bool> seatMap; 

public:
Flight(const std::string& fNumber,const std::string& orig,const std::string& dest, const std::string& dep,const std::string& arr,const std::string& stat,
    std::shared_ptr<Aircraft> ac,std::vector<std::shared_ptr<CrewMember>> creww={},double price=0.0);

std::string getFlightNumber() const ;
std::string getOrigin() const;
std::string getDestination() const ;
std::string getDepartureTime() const ;
std::string getArrivalTime() const;
std::string getstatus() const;
std::string getAircraft_type() const;
std::string getAircraftModel() const;
int getflightHours()const;
double getPrice() const;
bool isAircraftAvailable();
std::shared_ptr<Aircraft> getAircraft();
std::vector<std::shared_ptr<CrewMember>>& getcrewlist();
const std::unordered_map<std::string, bool>& getSeatMap() const ;
int getAvailableSeatCount() const ;
bool isSeatAvailable(const std::string& seatnum);


int getTotalSeats() const ;
void displayInfo() const;
void setOrigin(const std::string& newOrigin);
void setDestination(const std::string& newDestination);
void setDepartureTime(const std::string& newDepartureTime);
void setArrivalTime(const std::string& newArrivalTime);
void setStatus(const std::string& newStatus);
void setflightHours(int h);   
void setPrice(double p);

void bookSeat(const std::string& seatNumber);
void cancelSeat(const std::string& seatNumber);

};