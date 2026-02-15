#pragma once
#include"../inc/FlightStorage.h"
#include"../inc/Flight.h"
#include"../inc/ReservationStorage.h"
#include"../inc/PaymentManager.h"

class BookingFlight{
public:

virtual void bookFlight(FlightStorage& flightstorage,ReservationStorage& reservationstorage)=0;

void searchFlight(FlightStorage& flightstorage){
    std::string origin, destenation, depature_date;

std::cout<<"Enter Origin:";
std::cin>>origin;
std::cout<<"Enter Destination:";
std::cin>>destenation;
std::cout<<"Enter Departure Date (YYYY-MM-DD):";
std::cin>>depature_date;
bool found = false;

for(const auto& f : flightstorage.getFlightmap()){
    if( (origin== f.second->getOrigin() ) && (destenation== f.second->getDestination() ) && (f.second->getstatus()=="Scheduled")){
         if (!found) {
            std::cout << "Available Flights:\n";
            }
        f.second->displayInfo(); 
        found = true;
    }
}
if (!found) {
        std::cout << "There are no available flights for this destination right now\n";
    }

}

};