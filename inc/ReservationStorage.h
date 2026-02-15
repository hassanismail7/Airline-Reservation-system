#pragma once

#include <unordered_map>
#include <fstream>
#include "json.hpp"
#include "../inc/Reservation.h"
#include "../inc/FlightStorage.h"

class ReservationStorage {
private:
    std::string filename;
    int reservationCounter;
    // unordered map to store the reservation_Id and pointer to this reservation which has all the details
    std::unordered_map<std::string, std::shared_ptr<Reservation>> reservationsMap;

public:
    ReservationStorage(const std::string& fn="reservations.json") : filename(fn), reservationCounter(0) {}

    std::unordered_map<std::string, std::shared_ptr<Reservation>>& getReservationsMap() {
        return reservationsMap;
    }

    std::shared_ptr<Reservation> getReservation(const std::string& id) const {
        auto it = reservationsMap.find(id);
        if (it != reservationsMap.end()) return it->second;
        return nullptr;
    }

    std::string generateReservationId();

    void loadReservations(FlightStorage& flightStorage);
    void saveReservations();
};

