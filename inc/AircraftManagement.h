#pragma once
#include"../inc/Aircraft.h"
#include"../inc/AircraftStorage.h"

class AircraftManagement{

public:
AircraftManagement(){}
void addAircraft(AircraftStorage& aircraftstorage);
void removeAircraft(AircraftStorage& aircraftstorage);
void updateAircraft(AircraftStorage& aircraftstorage);
void list_Avaialble_Aircrafts(AircraftStorage& aircraftstorage);
void displayAllAircraft(AircraftStorage& aircraftstorage);



};