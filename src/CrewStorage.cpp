#include"../inc/CrewStorage.h"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

CrewStorage::CrewStorage(const std::string fn):filename(fn){}

std::shared_ptr<CrewMember> CrewStorage::getCrewMember(const std::string crewId){
    auto it = CrewMap.find(crewId);
    if(it == CrewMap.end()){
        return nullptr;
    }
    return it->second;
}

void CrewStorage::loadCrew(){
        std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "Error opening crew file: " << filename << '\n';
        return;
    }

    json j;
    inFile >> j;

    if (!j.contains("crew") || !j["crew"].is_array()) {
        std::cerr << "Invalid crew file format.\n";
        return;
    }

    CrewMap.clear();
    for (const auto& item : j["crew"]) {
        std::string crewId  = item.value("crewId", "");
        std::string name    = item.value("name", "");
        std::string role    = item.value("role", "");
        int maxHours        = item.value("maxHoursPerWeek", 0);
        int hoursScheduled  = item.value("hoursScheduled", 0);
        bool available       = item.value("available", true);

        auto crewMember = std::make_shared<CrewMember>(crewId, name, role, maxHours, hoursScheduled,available);
        CrewMap[crewId] = crewMember;
    }
}

void CrewStorage::saveCrew(){
    json root;
    root["crew"] = json::array();

    for (const auto& [crewId, crewPtr] : CrewMap) {
        if (!crewPtr) continue;

        json crewJson;
        crewJson["crewId"]          = crewPtr->getCrewId();
        crewJson["name"]            = crewPtr->getName();
        crewJson["role"]            = crewPtr->getRole();
        crewJson["maxHoursPerWeek"] = crewPtr->getMaxHoursPerWeek();
        crewJson["hoursScheduled"]  = crewPtr->getHoursScheduled();
         crewJson["available"]        = crewPtr->isavailable();

        root["crew"].push_back(crewJson);
    }

    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Could not open " << filename << '\n';
        return;
    }
    out << root.dump(4);

}