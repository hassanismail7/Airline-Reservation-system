#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include "../inc/Aircraft.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

class AircraftStorage {
private:
    std::string filename;
    std::unordered_map<std::string, std::shared_ptr<Aircraft>> AircraftsMap;

public:
    AircraftStorage(const std::string& fname="aircrafts.json");
    void loadAircrafts();
    void saveAircrafts();

    std::unordered_map<std::string, std::shared_ptr<Aircraft>>& getAircraftsMap();
    std::shared_ptr<Aircraft> getAircraft(const std::string& aircraftID);
};
