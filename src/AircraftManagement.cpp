#include"../inc/AircraftManagement.h"
#include<iostream>

void AircraftManagement::addAircraft(AircraftStorage& aircraftstorage){
     std::string ID, type, model;
    int seats;

    std::cout << "Enter Aircraft ID: ";
    std::cin >> ID;
    if (aircraftstorage.getAircraftsMap().count(ID)) {
        std::cout << "Aircraft with this ID already exists.\n";
        return;
    }
    std::cout << "Enter Aircraft Type: ";
    std::cin >> type;

    std::cout << "Enter Aircraft Model: ";
    std::cin >> model;

    std::cout << "Enter total seats: ";
    std::cin >> seats;

    // read maintenance tasks one by one
    std::vector<std::string> maintTasks;
    int count;
    std::cout << "How many maintenance schedule entries do you want to add? ";
    std::cin >> count;
    for (int i = 0; i < count; ++i) {
        std::string entry;
        std::cout << "Enter maintenance date #" << (i+1) << " (YYYY-MM-DD): ";
        std::cin >> entry;
        maintTasks.push_back(entry);
    }
    auto aircraft = std::make_shared<Aircraft>(ID,type, seats, model, maintTasks, true);
    aircraftstorage.getAircraftsMap()[ID] = aircraft;
    aircraftstorage.saveAircrafts();

    std::cout << "Aircraft added successfully.\n";
}

void AircraftManagement::removeAircraft(AircraftStorage& aircraftstorage){
      std::string id;
    std::cout << "Enter aircraft ID to remove: ";
    std::cin >> id;

    if (aircraftstorage.getAircraftsMap().count(id)) {  
        aircraftstorage.getAircraftsMap().erase(id);    
        std::cout << "Aircraft removed successfully.\n";
        aircraftstorage.saveAircrafts();
    } else {
        std::cout << "Aircraft ID not found.\n";
    }
}

void AircraftManagement::updateAircraft(AircraftStorage& aircraftstorage){
    std::string id;
    std::cout << "Enter aircraft ID to update: ";
    std::cin >> id;
    auto it = aircraftstorage.getAircraftsMap().find(id);
    if(it == aircraftstorage.getAircraftsMap().end()){
        std::cout << "Aircraft ID not found.\n";
        return;
    }
    auto aircraft = it->second; 
    std::string newType, newModel;
    int newSeats;
    char availChar;
    std::cout << "Enter new type (or - to skip): ";
    std::cin >> newType;
    if (newType != "-") aircraft->setType(newType);

    std::cout << "Enter new model (or - to skip): ";
    std::cin >> newModel;
    if (newModel != "-") aircraft->setModel(newModel);

    std::cout << "Enter new total seats (or -1 to skip): ";
    std::cin >> newSeats;
    if (newSeats != -1) aircraft->setTotalSeats(newSeats);

    std::cout << "Is the aircraft available? (y/n or - to skip): ";
    std::cin >> availChar;
    if (availChar == 'y' || availChar == 'Y') aircraft->setAvailability(true);
    else if (availChar == 'n' || availChar == 'N') aircraft->setAvailability(false);

    std::cout << "Aircraft updated successfully.\n";
    aircraftstorage.saveAircrafts();
}

void AircraftManagement::list_Avaialble_Aircrafts(AircraftStorage& aircraftstorage){
    std::cout << "\nAvailable Aircrafts:\n";
    for (const auto& [id, ac] : aircraftstorage.getAircraftsMap()) {
        if (ac && ac->isAvailable()) {
            std::cout << "ID: " << id << " | Type: " << ac->getType() << " | Model: " << ac->getModel() << " | Total Seats: " << ac->gettotalSeats() << '\n';
        }
    }
}

void AircraftManagement::displayAllAircraft(AircraftStorage& aircraftstorage){
    const auto& aircrafts = aircraftstorage.getAircraftsMap();

    if (aircrafts.empty()) {
        std::cout << "No aircraft available in the system.\n";
        return;
    }

    std::cout << "\n--- Aircraft List ---\n";
    for (const auto& pair : aircrafts) {
        const auto& ac = pair.second;
        std::cout << "----------------------------------------\n";
        std::cout << "Aircraft ID: " << ac->getID() << "\n";
        std::cout << "Type: " << ac->getType() << "\n";
        std::cout << "Model: " << ac->getModel() << "\n";
        std::cout << "Total Seats: " << ac->gettotalSeats() << "\n";
        std::cout << "Availability: " << (ac->isAvailable() ? "Available" : "Not Available") << "\n";
    }
    std::cout << "----------------------------------------\n";
}