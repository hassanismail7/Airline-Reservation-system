#include"../inc/FlightManagement.h"
#include<iostream>
#include <limits>
#include<algorithm>
#include<memory>

void FlightManagement::addFlight(FlightStorage& flightstorage,AircraftStorage& aircraftstorage,CrewStorage& crewstorage){
   
    std::string flightNumber, origin, destination, departureTime, arrivalTime, status;
    std::string aircraftID;
    double ticketPrice = 0.0;

    std::cout << "Enter flight number: ";
    std::cin >> flightNumber;
    // Check if flight already exists
    if (flightstorage.getFlightmap().count(flightNumber)) {
        std::cout << "Flight already exists.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter origin: ";
    std::getline(std::cin, origin);
    std::cout << "Enter destination: ";
    std::getline(std::cin, destination);
    std::cout << "Enter departure time (YYYY-MM-DDTHH:MM): ";
    std::cin >> departureTime;
    std::cout << "Enter arrival time (YYYY-MM-DDTHH:MM): ";
    std::cin >> arrivalTime;
    std::cout << "Enter status (Scheduled/Delayed/Completed): ";
    std::cin >> status;
    std::cout << "Enter ticket price (USD): ";
    std::cin >> ticketPrice;

    std::cout<<"Enter the Aircraft id to assign aircraft to this flight: ";
    std::cin>>aircraftID;
    std::shared_ptr<Aircraft> assignedAircraft;
    auto it= aircraftstorage.getAircraftsMap().find(aircraftID);
    if(it!=aircraftstorage.getAircraftsMap().end()){
       if(it->second->isAvailable()){
            assignedAircraft=it->second;
            assignedAircraft->setAvailability(false);
       }
       else{
            std::cout<<"This Aircraft is not available\n";
            return;
       }
    }
    else{
        std::cout<<"This Aircraft Id doesn't exist\n";
        return;
    }
    auto flight = std::make_shared<Flight>(
        flightNumber, origin, destination, departureTime, arrivalTime,status,assignedAircraft,std::vector<std::shared_ptr<CrewMember>>{},ticketPrice);

        //assigning crew members to this flight
    assignCrew(crewstorage,flight);
        //save this flight in the Flightmap
    flightstorage.getFlightmap()[flightNumber] = flight;
        //save the flight in the flights file using the flightmap
     flightstorage.saveFlights();
    std::cout << "Flight added successfully.\n";
}

void FlightManagement::removeFlight(FlightStorage& flightstorage){
    std::string flightNumber;
    std::cout << "Enter flight number: ";
    std::cin >> flightNumber;
    if (flightstorage.getFlightmap().count(flightNumber)) {
       flightstorage.getFlightmap().erase(flightNumber);
       std::cout << "Flight removed successfully.\n";
       flightstorage.saveFlights();
    }
    else {
        std::cout << "Flight number not found.\n";
    }
}

void FlightManagement::updateFlight(FlightStorage& flightstorage){
    std::string flightNumber;
    std::cout << "Enter flight number to update: ";
    std::cin >> flightNumber;

    auto it = flightstorage.getFlightmap().find(flightNumber);
    if (it == flightstorage.getFlightmap().end()) {
        std::cout << "Flight not found.\n";
        return;
    }

    auto& flight = it->second;
    std::string newOrigin, newDestination, newDeparture, newArrival, newStatus;
    double newTicketPrice;

    std::cout << "Enter new origin (or - to skip): ";
    std::cin >> newOrigin;
    std::cout << "Enter new destination (or - to skip): ";
    std::cin >> newDestination;
    std::cout << "Enter new departure time (or - to skip): ";
    std::cin >> newDeparture;
    std::cout << "Enter new arrival time (or - to skip): ";
    std::cin >> newArrival;
    std::cout << "Enter new status (or - to skip): ";
    std::cin >> newStatus;

    std::cout << "Enter new ticket price (or -1 to skip): ";
    std::cin >> newTicketPrice;

    if (newOrigin != "-") flight->setOrigin(newOrigin);
    if (newDestination != "-") flight->setDestination(newDestination);
    if (newDeparture != "-") flight->setDepartureTime(newDeparture);
    if (newArrival != "-") flight->setArrivalTime(newArrival);
    if (newStatus != "-") flight->setStatus(newStatus);
    if (newTicketPrice >= 0) flight->setPrice(newTicketPrice);

    flightstorage.saveFlights();
    std::cout << "Flight updated successfully.\n";
}


void FlightManagement::assignCrew(CrewStorage& crewstorage,std::shared_ptr<Flight> flight){
    bool need_pilot=true , need_copilot=true;
    int remaining_flightattendant=3;
        for( auto c : crewstorage.getCrewMap()){
            if(c.second->getMaxHoursPerWeek() > (c.second->getHoursScheduled()+ flight->getflightHours()) && c.second->isavailable() ){
               // assign only one pilot
                if(c.second->getRole()=="Pilot" && need_pilot){
                    c.second->setavailablity(false);
                    flight->getcrewlist().push_back(c.second);
                    need_pilot=false;
                }
                //assign only one co-pilot
            else if(c.second->getRole()=="Co-Pilot" &&  need_copilot){
                 c.second->setavailablity(false);
                flight->getcrewlist().push_back(c.second);
                need_copilot=false;
            }
                // assign three flight attendants
            else if(c.second->getRole()=="Flight Attendant" && remaining_flightattendant){
                 c.second->setavailablity(false);
                 flight->getcrewlist().push_back(c.second);
                 remaining_flightattendant--;
            }
            }
        }
        // check if all the crew is assigned or not 
        if(need_pilot || need_copilot || (remaining_flightattendant>0)){
            std::cout<<"There are not available crew members now\n";
        }
}  

void FlightManagement::updateFlightStatus(FlightStorage& flightStorage, AircraftStorage& aircraftStorage,  CrewStorage& crewStorage,  const std::string& flightNumber,
      const std::string& newStatus) 
{
    auto& flightMap = flightStorage.getFlightmap();
    auto it = flightMap.find(flightNumber);

    if (it == flightMap.end()) {
        std::cout << "Flight not found.\n";
        return;
    }

    auto flight = it->second;
    if (!flight) {
        std::cout << "Invalid flight data.\n";
        return;
    }
    flight->setStatus(newStatus);
    if (newStatus == "Completed" || newStatus == "Canceled") {

        // Make the aircraft available again 
        auto aircraft = flight->getAircraft();
        if (aircraft) {
            aircraft->setAvailability(true);
            std::cout << "Aircraft [" << aircraft->getID() << "] is now available again.\n";
        }

        //  Make the crew members available again 
        for (auto& crewMember : flight->getcrewlist()) {
            if (crewMember) {
                crewMember->setavailablity(true);

                // Only increase scheduled hours if flight was completed
                if (newStatus == "Completed") {
                    crewMember->setHoursScheduled(
                        crewMember->getHoursScheduled() + flight->getflightHours()
                    );
                }
            }
        }

        std::cout << "Crew members and aircraft freed successfully.\n";
    }

    // Save all updates
    flightStorage.saveFlights();
    crewStorage.saveCrew();
    aircraftStorage.saveAircrafts();

    std::cout << "Flight status updated successfully to '" << newStatus << "'.\n";
}

void FlightManagement::displayAllFlights(FlightStorage& flightStorage){
    const auto& flights = flightStorage.getFlightmap();

    if (flights.empty()) {
        std::cout << "No flights available in the system.\n";
        return;
    }

    std::cout << "\n--- Flight List ---\n";
    for (const auto& pair : flights) {
        const auto& f = pair.second;
        std::cout << "----------------------------------------\n";
        std::cout << "Flight Number: " << f->getFlightNumber() << "\n";
        std::cout << "Origin: " << f->getOrigin() << "\n";
        std::cout << "Destination: " << f->getDestination() << "\n";
        std::cout << "Departure Time: " << f->getDepartureTime() << "\n";
        std::cout << "Arrival Time: " << f->getArrivalTime() << "\n";
        std::cout << "Status: " << f->getstatus() << "\n";
        std::cout << "Ticket Price: $" << f->getPrice() << "\n";
        std::cout << "Assigned Aircraft: "
                  << (f->getAircraft() ? f->getAircraft()->getID() : "None") << "\n";
    }
    std::cout << "----------------------------------------\n";
}