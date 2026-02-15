#pragma once
#include "json.hpp"
#include <fstream>
#include<memory>
#include<unordered_map>
#include<iostream>
#include"../inc/Flight.h"
#include"../inc/AircraftStorage.h"
#include"../inc/CrewStorage.h"

class FlightStorage{
private:
std::string filename;
std::unordered_map<std::string, std::shared_ptr<Flight>> flightsMap;


public:
FlightStorage(const std::string& fn="flights.json");
std::shared_ptr<Flight> getFlight(const std::string& flightNumber) const;
std::unordered_map<std::string, std::shared_ptr<Flight>>& getFlightmap();
void loadFlights(AircraftStorage& aircraftStorage,CrewStorage& crewStorage);
void saveFlights();



};