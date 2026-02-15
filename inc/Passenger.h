#pragma once
#include "../inc/User.h"
#include "../inc/Reservation.h"
#include <vector>
#include <memory>
#include <string>
#include"../inc/FlightStorage.h"
#include"../inc/Flight.h"
#include"../inc/BookingFlight.h"


class Passenger : public User , public BookingFlight{
private:
    std::vector<std::shared_ptr<Reservation>> reservations;

public:
    Passenger(const std::string& uname, const std::string& pwd,
              const std::string& phoneNum, const std::string& mail,
              const std::string& r = "Passenger");

    // Reservation management
    void addReservation(std::shared_ptr<Reservation> reservation);
    void removeReservation(const std::string& reservationId);
    void displayReservations() const;

    // Getter
    const std::vector<std::shared_ptr<Reservation>>& getReservations() const;

    // Display passenger info
    void displayInfo() const override;

    // booking a flight
    void bookFlight(FlightStorage& flightstorage,ReservationStorage& reservationstorage)override;

    void viewMyReservations()const;

    void checkIn();

    void displayMenu() const override;

    void handleMenuChoice(FlightStorage& flightstorage,ReservationStorage& reservationstorage);
  
};