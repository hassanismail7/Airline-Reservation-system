#pragma once
#include"../inc/Flight.h"
#include"../inc/FlightStorage.h"
#include"../inc/AircraftStorage.h"
#include"../inc/CrewStorage.h"
#include<memory>

class FlightManagement{

public:
FlightManagement(){}

// Manage flights 
void addFlight(FlightStorage& flightstorage,AircraftStorage& aircraftstorage,CrewStorage& crewstorage);
void removeFlight(FlightStorage& flightstorage);
void updateFlight(FlightStorage& flightstorage);

//crew Assignment
void assignCrew(CrewStorage& crewstorage,std::shared_ptr<Flight> flight);

//update 
void updateFlightStatus(FlightStorage& flightStorage, AircraftStorage& aircraftStorage,CrewStorage& crewStorage,const std::string& flightNumber,
const std::string& newStatus);

void displayAllFlights(FlightStorage& flightStorage);

};