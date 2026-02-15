#include"../inc/AircraftStorage.h"
using json = nlohmann::json;


AircraftStorage::AircraftStorage(const std::string& fname):filename(fname){}

std::unordered_map<std::string,std::shared_ptr<Aircraft>>& AircraftStorage::getAircraftsMap(){
    return AircraftsMap;
}
std::shared_ptr<Aircraft> AircraftStorage::getAircraft(const std::string& aircraftID){
    auto it = AircraftsMap.find(aircraftID);
    if(it != AircraftsMap.end()){
        return it->second;
    }
        return nullptr;
}


void AircraftStorage::loadAircrafts() {
    AircraftsMap.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open aircraft file: " << filename << "\n";
        return;
    }

    json j;
    file >> j;

    if (j.contains("aircrafts") && j["aircrafts"].is_array()) {
        for (const auto& ac : j["aircrafts"]) {
            std::string id  = ac.value("id", "");
            std::string type  = ac.value("type", "");
            std::string model = ac.value("model", "");
            int seats = ac.value("totalSeats", 0);
            bool available = ac.value("available", true);

            std::vector<std::string> maint;
            if (ac.contains("maintenanceSchedule") && ac["maintenanceSchedule"].is_array()) {
                maint = ac["maintenanceSchedule"].get<std::vector<std::string>>();
            }

            auto aircraftPtr = std::make_shared<Aircraft>(id, type, seats, model, maint, available);
            AircraftsMap[id] = aircraftPtr;
        }
    }
}


void AircraftStorage::saveAircrafts() {
    json j;
    j["aircrafts"] = json::array();
    for (const auto& [id, aircraftPtr] : AircraftsMap) {
        json ac;
        ac["id"] = id;
        ac["type"] = aircraftPtr->getType();
        ac["model"] = aircraftPtr->getModel();
        ac["totalSeats"] = aircraftPtr->gettotalSeats();
        ac["maintenanceSchedule"] = aircraftPtr->getMaintenanceSchedule();
        ac["available"] = aircraftPtr->isAvailable();
        j["aircrafts"].push_back(ac);
    }
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not write to aircraft file: " << filename << "\n";
        return;
    }

    file << std::setw(4) << j; 
}