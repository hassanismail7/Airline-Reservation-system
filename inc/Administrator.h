#pragma once
#include "User.h"
#include"../inc/UserStorage.h"
#include"../inc/FlightStorage.h"
#include"../inc/FlightManagement.h"
#include"../inc/AircraftManagement.h"
#include"../inc/AircraftStorage.h"
#include"../inc/CrewStorage.h"

class Administrator:public User{
FlightManagement flightmanagment;
AircraftManagement aircraftmanagement;
public:
Administrator(const std::string& uname, const std::string& pwd, const std::string& phoneNum,
         const std::string& mail,const std::string& r="Adminstrator");


void createUserAccount(UserStorage& userstoragee,FlightStorage& flightstoragee);
void updateUserAccount(UserStorage& userstoragee);
void deleteUserAccount(UserStorage& userstoragee);
void displayInfo() const;
void addCrewMember(CrewStorage& crewStorage);
void removeCrewMember(CrewStorage& crewStorage);
void add_Flight(FlightStorage& flightstorage,AircraftStorage& aircraftstorage,CrewStorage& crewstorage);
void remove_Flight(FlightStorage& flightstorage);
void update_Flight(FlightStorage& flightstorage);
void assign_Crew(CrewStorage& crewstorage,std::shared_ptr<Flight> flight);
void generateOperationalReport(FlightStorage& fs, ReservationStorage& rs);
void displayMenu() const override;
void handleMenuChoice(FlightStorage& flightStorage, AircraftStorage& aircraftStorage,UserStorage& userStorage, CrewStorage& crewStorage,
ReservationStorage& reservationStorage);

};


