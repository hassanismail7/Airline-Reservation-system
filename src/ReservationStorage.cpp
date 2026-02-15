#include "../inc/ReservationStorage.h"
using json = nlohmann::json;




void ReservationStorage::loadReservations(FlightStorage& flightStorage) {
    int maxId = 0;
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "Error opening reservations file: " << filename << "\n";
        return;
    }

    json j;
    inFile >> j;

    if (!j.contains("reservations") || !j["reservations"].is_array()) {
        std::cerr << "Invalid reservations file format.\n";
        return;
    }

    reservationsMap.clear();

    for (const auto& item : j["reservations"]) {
        std::string resId = item.value("reservationId", "");
        std::string username = item.value("username", "");
        std::string flightNum = item.value("flightNumber", "");
        std::string seat = item.value("seat", "");
        std::string status = item.value("status", "Confirmed");
        std::string paymentStatus = item.value("paymentStatus", "Paid");

        auto flightPtr = flightStorage.getFlight(flightNum);
        if (!flightPtr) continue;

        auto reservation = std::make_shared<Reservation>(
            resId, username, flightPtr, seat, status, paymentStatus
        );

        reservationsMap[resId] = reservation;
     try {
                int num = std::stoi(resId.substr(1));
                if (num > maxId) maxId = num;
            } catch (...) {}
        }
    
    reservationCounter = maxId; // so the next on
}

void ReservationStorage::saveReservations() {
    json root;
    root["reservations"] = json::array();

    for (const auto& [id, resPtr] : reservationsMap) {
        if (!resPtr) continue;

        json item;
        item["reservationId"] = resPtr->getReservationId();
        item["username"] = resPtr->getpassengerUsername();
        item["flightNumber"] = resPtr->getFlight()->getFlightNumber();
        item["seat"] = resPtr->getSeat();
        item["status"] = resPtr->getStatus();
        item["paymentStatus"] = resPtr->getPaymentType();

        root["reservations"].push_back(item);
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Could not open " << filename << "\n";
        return;
    }

    out << root.dump(4);
}

std::string ReservationStorage::generateReservationId() {
    reservationCounter++; // increment before using
    std::ostringstream oss;
    oss << "R" << std::setw(3) << std::setfill('0') << reservationCounter;
    return oss.str();
}
