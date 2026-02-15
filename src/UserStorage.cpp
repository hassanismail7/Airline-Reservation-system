#include"../inc/UserStorage.h"
#include"../inc/Administrator.h"
#include"../inc/Passenger.h"
#include"../inc/BookingAgent.h"

UserStorage::UserStorage(const std::string& fname):filename(fname){}

using json = nlohmann::json;

void UserStorage::loadUsers(FlightStorage& flightsStorage, ReservationStorage& reservationStorage)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "Error opening users file: " << filename << '\n';
        return;
    }

    json j;
    inFile >> j;
    users.clear();

    for (const auto& item : j) {
        std::string uname = item.value("username", "");
        std::string pwd   = item.value("password", "");
        std::string role  = item.value("role", "");
        std::string phone = item.value("phone", "");
        std::string email = item.value("email", "");

        if (role == "Administrator") {
            users.push_back(std::make_unique<Administrator>(uname, pwd, phone, email, role));
        }
        else if (role == "BookingAgent") {
            users.push_back(std::make_unique<BookingAgent>(uname, pwd, phone, email, role));
        }
        else if (role == "Passenger") {
            auto passenger = std::make_unique<Passenger>(uname, pwd, phone, email, role);

            // Load reservation IDs
            if (item.contains("reservations") && item["reservations"].is_array()) {
                for (const auto& resIdJson : item["reservations"]) {
                    std::string resId = resIdJson.get<std::string>();

                    // Link to actual Reservation from ReservationStorage
                    auto reservationPtr = reservationStorage.getReservation(resId);
                    if (reservationPtr)
                        passenger->addReservation(reservationPtr);
                }
            }

            users.push_back(std::move(passenger));
        }
    }
}


void UserStorage::saveUsers() {
    json j = json::array();

    for (const auto& u : users) {
        json item;
        item["username"] = u->getusername();
        item["password"] = u->getPassword();
        item["role"]     = u->getRole();
        item["phone"]    = u->getPhone();
        item["email"]    = u->getEmail();

        // Save only reservation IDs for passengers
        if (u->getRole() == "Passenger") {
            auto p = dynamic_cast<Passenger*>(u.get());
            if (p) {
                json reservationIds = json::array();
                for (const auto& r : p->getReservations()) {
                    if (r) {
                        reservationIds.push_back(r->getReservationId());
                    }
                }
                item["reservations"] = reservationIds;
            }
        }

        j.push_back(item);
    }

    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << "\n";
        return;
    }

    outFile << j.dump(4);
    outFile.close();
}


std::vector<std::unique_ptr<User>>& UserStorage::getusers(){
    return users;
}

User* UserStorage::findUserByUsername(const std::string& uname){
      for (auto& user : users) {
        if (user && user->getusername() == uname) {
            return user.get();
        }
    }
    return nullptr;
}