#include"../inc/FlightStorage.h"


FlightStorage::FlightStorage(const std::string& fn):filename(fn){}

std::shared_ptr<Flight> FlightStorage::getFlight(const std::string& flightNumber) const{
     auto it = flightsMap.find(flightNumber);
        if (it != flightsMap.end()){
            return it->second;
        } 
        return nullptr;
}

std::unordered_map<std::string, std::shared_ptr<Flight>>&::FlightStorage::getFlightmap(){
    return flightsMap;
}

void FlightStorage::loadFlights(AircraftStorage& aircraftStorage,CrewStorage& crewStorage){
std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "Error opening flights file: " << filename << '\n';
        return;
    }

    nlohmann::json j;
    inFile >> j;

    if (!j.contains("flights") || !j["flights"].is_array()) {
        std::cerr << "Invalid flights file format.\n";
        return;
    }

    flightsMap.clear();
    for (const auto& item : j["flights"]) {
        std::string flightNumber = item.value("flightNumber", "");
        std::string origin       = item.value("origin", "");
        std::string destination  = item.value("destination", "");
        std::string departure    = item.value("departureTime", "");
        std::string arrival      = item.value("arrivalTime", "");
        std::string status       = item.value("status", "");
        int flightHours          = item.value("flightHours", 0);
        double ticketPrice       = item.value("ticketPrice", 0.0); 

        // aircraft
        std::string aircraftID = item.value("aircraftId", "");
        std::shared_ptr<Aircraft> acPtr = aircraftStorage.getAircraft(aircraftID);

        // crew list
        std::vector<std::shared_ptr<CrewMember>> crewList;
        if (item.contains("crewAssignments") && item["crewAssignments"].is_array()) {
            for (const auto& crewItem : item["crewAssignments"]) {
                std::string crewId = crewItem.value("crewId", "");
                // look up crew member from storage
                auto cm = crewStorage.getCrewMember(crewId);
                if (cm) {
                    crewList.push_back(cm);
                }
            }
        }

        
        auto flight = std::make_shared<Flight>(
            flightNumber, origin, destination, departure, arrival, status, acPtr, crewList,ticketPrice
        );
        flight->setflightHours(flightHours);
        

        flightsMap[flightNumber] = flight;
    }
}

using json = nlohmann::json;
void FlightStorage::saveFlights(){
      nlohmann::json root;
    root["flights"] = nlohmann::json::array();

    for (const auto& [flightNum, flightPtr] : flightsMap) {
        if (!flightPtr) continue;

        nlohmann::json flightJson;
        flightJson["flightNumber"] = flightPtr->getFlightNumber();
        flightJson["origin"]       = flightPtr->getOrigin();
        flightJson["destination"]  = flightPtr->getDestination();
        flightJson["departureTime"]= flightPtr->getDepartureTime();
        flightJson["arrivalTime"]  = flightPtr->getArrivalTime();
        flightJson["status"]       = flightPtr->getstatus();
        flightJson["flightHours"]  = flightPtr->getflightHours();
         flightJson["ticketPrice"]  = flightPtr->getPrice();
        
        // aircraft
        if (auto ac = flightPtr->getAircraft()) {
            flightJson["aircraftId"] = ac->getID();  
        } else {
            flightJson["aircraftId"] = "";
        }

        // crew
        nlohmann::json crewArray = nlohmann::json::array();
        for (auto& cm : flightPtr->getcrewlist()) {
            if (!cm) continue;
            nlohmann::json crewJson;
            crewJson["crewId"] = cm->getCrewId();
            crewJson["role"]   = cm->getRole();
            crewArray.push_back(crewJson);
        }
        flightJson["crewAssignments"] = crewArray;

        root["flights"].push_back(flightJson);
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        throw std::runtime_error("Could not open " + filename);
    }
    out << root.dump(4);
}