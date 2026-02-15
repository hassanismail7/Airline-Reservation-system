#pragma once
#include"../inc/FlightStorage.h"
#include"../inc/UserStorage.h"
#include"../inc/Flight.h"
#include<memory>
#include<string>
#include <sstream>
#include <iomanip>

class Reservation{
private:
std::string reservationId;
std::string p_username;
std::shared_ptr<Flight> flight;
std::string seat;
std::string status;           // e.g., "Confirmed", "Cancelled", "Checked-in"
std::string payment_type;
std::string paymentDetails;
//std::string paymentStatus; // "paid" , "refunded"


public:
   Reservation(const std::string& id,const std::string& user,std::shared_ptr<Flight> f,const std::string& s,const std::string& st = "Confirmed",
    const std::string& pay = " ",const std::string paydetails=" "): reservationId(id), p_username(user), flight(f),seat(s), status(st), payment_type(pay),paymentDetails(paydetails) {}

    // Getters
    std::string getReservationId() const { return reservationId; }
    std::string getpassengerUsername() const { return p_username; }
    std::shared_ptr<Flight> getFlight() const { return flight; }
    std::string getSeat() const { return seat; }
    std::string getStatus() const { return status; }
    std::string getPaymentType() const { return payment_type; }
    std::string getPaymentDetails() const { return paymentDetails; }
    

    // Setters
    void setStatus(const std::string& s) { status = s; }
    void setPaymentType(const std::string& p) { payment_type = p; }
    void setPaymentDetails(const std::string& p){ paymentDetails=p; }
    void setSeat(const std::string& s){ seat=s;}
    
    void displayInfo() const {
        std::cout << "\n=== Reservation Info ===\n";
        std::cout << "Reservation ID : " << reservationId << "\n";
        std::cout << "Passenger      : " << p_username << "\n";
        std::cout << "Seat           : " << seat << "\n";
        std::cout << "Status         : " << status << "\n";
        std::cout << "Payment Type   : " << (payment_type.empty() ? "N/A" : payment_type) << "\n";

        if (flight) {
            std::cout << "\n--- Flight Details ---\n";
            flight->displayInfo();
        } else {
            std::cout << "No flight details available.\n";
        }
        std::cout << "=========================\n";
    }

  

};