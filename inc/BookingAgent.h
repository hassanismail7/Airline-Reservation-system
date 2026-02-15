#pragma once
#include"../inc/User.h"
#include"../inc/BookingFlight.h"
#include<string>
#include"../inc/FlightStorage.h"
#include"../inc/ReservationStorage.h"
#include"../inc/Reservation.h"
#include"../inc/Passenger.h"


class BookingAgent: public User , public BookingFlight{

    public:
    BookingAgent(const std::string& uname, const std::string& pwd, const std::string& phoneNum,const std::string& mail, const std::string& r="BookingAgent");
    void displayInfo() const;
    void bookFlight(FlightStorage& flightstorage,ReservationStorage& reservationstorage)override;
     // Overloaded version that allows agent to book for others
    void bookFlight(FlightStorage& flightStorage, ReservationStorage& reservationStorage, UserStorage& userStorage);
    void modifyReservation(ReservationStorage& reservationStorage, FlightStorage& flightStorage);
    void cancelReservation(ReservationStorage& reservationStorage, FlightStorage& flightStorage,UserStorage& userStorage);
    void displayMenu() const override;
    void handleMenuChoice(FlightStorage& flightStorage, ReservationStorage& reservationStorage, UserStorage& userStorage);
};





    
