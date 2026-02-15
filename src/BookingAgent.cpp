#include"../inc/BookingAgent.h"


BookingAgent::BookingAgent(const std::string& uname, const std::string& pwd, const std::string& phoneNum, const std::string& mail, const std::string& r)
:User(uname,pwd,r,phoneNum,mail){ }

void BookingAgent::displayInfo()const{
    std::cout << "=== Booking Agent Info ===\n";
    std::cout << "Username : " << username << "\n";
    std::cout << "Email    : " << email << "\n";
    std::cout << "Phone    : " << phone << "\n";
    std::cout << "Role     : " << role << "\n";
}

void BookingAgent::bookFlight(FlightStorage& flightStorage, ReservationStorage& reservationStorage) {
    std::cout << "This function is reserved for self-booking.\n";
    std::cout << "Booking agents should use the version that includes UserStorage.\n";
}

void BookingAgent::bookFlight(FlightStorage& flightStorage,ReservationStorage& reservationStorage,UserStorage& userStorage) {
    
    std::string flightNumber, seatNumber, paymentMethod, paymentDetails, reservationId;
    std::string passengerUsername;
    std::cout << "Enter Passenger Username: ";
    std::cin >> passengerUsername;

    User* user = userStorage.findUserByUsername(passengerUsername);
    auto passengerPtr = dynamic_cast<Passenger*>(user);

    if (!passengerPtr) {
        std::cout << "Passenger not found.\n";
        return;
    }

    std::cout << "Enter Flight Number: ";
    std::cin >> flightNumber;
    auto flight = flightStorage.getFlight(flightNumber);
    if (!flight) {
        std::cout << "Flight not found.\n";
        return;
    }

    std::cout << "\nAvailable seats (showing up to 10):\n";
    int count = 0;
    // iterate through seatMap and print only available seats
    for (const auto& seat : flight->getSeatMap()) {
    if (seat.second) {  
        std::cout << seat.first << " ";
        count++;
        if (count >= 10)
         break; 
    }
    }
    std::cout<<'\n';
    std::cout<<"Enter Seat Number:";
    std::cin>>seatNumber;

    std::cout << "Enter Payment Method (CreditCard/Cash/PayPal): ";
    std::cin >> paymentMethod;
    std::cout << "Enter Payment Details: ";
    std::cin >> paymentDetails;

    double amount = flight->getPrice();
    bool paymentSuccess = PaymentManager::processPayment(paymentMethod, paymentDetails, amount);
    if (!paymentSuccess) {
        std::cout << "Payment failed. Booking cancelled.\n";
        return;
    }

    flight->bookSeat(seatNumber);
    reservationId = reservationStorage.generateReservationId();

    auto reservation = std::make_shared<Reservation>(
        reservationId, passengerUsername, flight, seatNumber, "confirmed",
        paymentMethod, paymentDetails
    );

    passengerPtr->addReservation(reservation);
    reservationStorage.getReservationsMap()[reservationId] = reservation;

    std::cout << "Booking successful for passenger: " << passengerUsername << "!\n\n";
}

void BookingAgent::modifyReservation(ReservationStorage& reservationStorage, FlightStorage& flightStorage){
      std::string reservationId;
    std::cout << "Enter Reservation ID to modify: ";
    std::cin >> reservationId;

    auto& reservations = reservationStorage.getReservationsMap();
    auto it = reservations.find(reservationId);
    if (it == reservations.end()) {
        std::cout << "Reservation not found.\n";
        return;
    }

    auto reservation = it->second;
    auto flight = reservation->getFlight();

    std::cout << "Current Seat: " << reservation->getSeat() << "\n";
    std::cout << "Enter new Seat Number (or 0 to cancel): ";
    std::string newSeat;
    std::cin >> newSeat;

    if (newSeat == "0")
        return;

    if (!flight->isSeatAvailable(newSeat)) {
        std::cout << "Seat not available.\n";
        return;
    }

    // Release old seat and book new one
    flight->cancelSeat(reservation->getSeat());
    flight->bookSeat(newSeat);

    reservation->setSeat(newSeat);

    std::cout << "Reservation updated successfully.\n";
}

void BookingAgent::cancelReservation(ReservationStorage& reservationStorage, FlightStorage& flightStorage,UserStorage& userStorage){


  std::string reservationId;
    std::cout << "Enter Reservation ID to cancel: ";
    std::cin >> reservationId;

    auto& reservations = reservationStorage.getReservationsMap();
    auto it = reservations.find(reservationId);
    if (it == reservations.end()) {
        std::cout << "Reservation not found.\n";
        return;
    }

    auto reservation = it->second;
    auto flight = reservation->getFlight();

    // Process refund
    double amount = flight->getPrice();
    std::string method = reservation->getPaymentType();
    bool refundSuccess = PaymentManager::processRefund(method, amount);

    if (!refundSuccess) {
        std::cout << "Refund failed. Reservation not cancelled.\n";
        return;
    }

    // Release the seat
    flight->cancelSeat(reservation->getSeat());

    // Mark reservation as cancelled
    reservation->setStatus("cancelled");

    // Remove reservation from passenger’s list
    std::string username = reservation->getpassengerUsername();

    // find passenger in users storage
    for (auto& userPtr : userStorage.getusers()) {
        if (userPtr->getusername() == username) {
            auto* passenger = dynamic_cast<Passenger*>(userPtr.get());
            if (passenger) {
                passenger->removeReservation(reservationId);
            }
            break;
        }
    }

    std::cout << "Reservation cancelled and refund processed successfully.\n";
}

void BookingAgent::displayMenu()const{
        std::cout << "\n--- Booking Agent Menu ---\n";
        std::cout << "1. Search Flights\n";
        std::cout << "2. Book a Flight\n";
        std::cout << "3. Modify Reservation\n";
        std::cout << "4. Cancel Reservation\n";
        std::cout << "5. Logout\n";
}

void BookingAgent::handleMenuChoice(FlightStorage& flightStorage, ReservationStorage& reservationStorage, UserStorage& userStorage) {
    int choice;

    while (true) {
        displayMenu();
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::cout << "\n--- Search Flights ---\n";
                searchFlight(flightStorage);
                break;
            }
            case 2: {
                std::cout << "\n--- Book a Flight ---\n";
                bookFlight(flightStorage, reservationStorage, userStorage);
                break;
            }
            case 3: {
                std::cout << "\n--- Modify Reservation ---\n";
                modifyReservation(reservationStorage, flightStorage);
                break;
            }
            case 4: {
                std::cout << "\n--- Cancel Reservation ---\n";
                cancelReservation(reservationStorage, flightStorage, userStorage);
                break;
            }
            case 5: {
                std::cout << "Logging out...\n";
                return; 
            }
            default: {
                std::cout << "Invalid choice. Please try again.\n";
                break;
            }
        }
    }
}
