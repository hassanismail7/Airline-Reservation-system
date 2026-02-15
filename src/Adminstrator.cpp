#include"../inc/Administrator.h"
#include"../inc/Passenger.h"
#include"../inc/BookingAgent.h"
#include"../inc/CrewMember.h"
#include<iostream>


Administrator::Administrator(const std::string& uname, const std::string& pwd, const std::string& phoneNum, const std::string& mail, const std::string& r)
:User(uname,pwd,r,phoneNum,mail){  }

void Administrator::createUserAccount(UserStorage& userstoragee,FlightStorage& flightstoragee){
   // userstoragee.loadUsers(flightstoragee);
   std::string us, pw, phone,mail,r;
   std:: cout<<"Enetr User Username: " ;
   std:: cin>> us;
      for (const auto& u : userstoragee.getusers()) {
        if (u->getusername() == us) {
            std::cout << "Username already exists! Please choose another.\n";
            return;
        }
    }
   std:: cout<<"\nEnter User Password: ";
   std::cin>>pw;
   std::cout<<"\nEnter User phonenumber: ";
   std::cin>>phone;
   std::cout<<"\nEnter User mail: ";
   std::cin>>mail;
   std::cout<<"\nEnter User role (Passenger or BookingAgent): ";
   std::cin>>r;
   if(r == "Passenger"){
     userstoragee.getusers().push_back(std::make_unique<Passenger>(us,pw,phone,mail,r));
     std::cout<<"User added successfully\n";
   }
   else if(r=="BookingAgent"){
     userstoragee.getusers().push_back(std::make_unique<BookingAgent>(us,pw,phone,mail,r));
     std::cout<<"User added successfully\n";
   }
   else{
    std::cout<<"invalid input\n";
    return;
   }
   
    userstoragee.saveUsers();
}

void Administrator::deleteUserAccount(UserStorage& userstoragee){
   std::string us;
   std:: cout<<"Enetr User Username: " ;
   std:: cin>> us;
   auto it = std::remove_if(userstoragee.getusers().begin(),userstoragee.getusers().end(),[&](const std::unique_ptr<User>& user){
        return us == user->getusername();
   });
   if(it!=userstoragee.getusers().end()){
        userstoragee.getusers().erase(it,userstoragee.getusers().end());
        std::cout << "User deleted successfully\n";
        userstoragee.saveUsers();  
   }
   else{
   std::cout<<"This username does not exist\n";
   return;
   }

}

void Administrator::updateUserAccount(UserStorage& userstoragee){
   std::string us, newPw, newPhone, newMail;
   std:: cout<<"Enter the username of the account to update: " ;
   std:: cin>> us;
   for(auto& u : userstoragee.getusers()){
     if(u->getusername()==us){
    std::cout << "Enter new password (or - to skip): ";
    std::cin >> newPw;
    std::cout << "Enter new phone (or - to skip): ";
    std::cin >> newPhone;
    std::cout << "Enter new mail (or - to skip): ";
    std::cin >> newMail;

    if (newPw != "-")   u->setPassword(newPw);
    if (newPhone != "-") u->setPhone(newPhone);
    if (newMail != "-")  u->setEmail(newMail);
    std::cout << "User updated successfully.\n";
    userstoragee.saveUsers(); 
    return;
     }
   }
    std::cout << "This username does not exist.\n";

}

void Administrator::displayInfo()const{
    std::cout << "=== Admin Info ===\n";
    std::cout << "Username : " << username << "\n";
    std::cout << "Email    : " << email << "\n";
    std::cout << "Phone    : " << phone << "\n";
    std::cout << "Role     : " << role << "\n";
}

void Administrator::addCrewMember(CrewStorage& crewStorage) {
    std::string id, name, role;
    int maxHours;
    std::cout << "Enter Crew ID: ";
    std::cin >> id;
    // check if crew already exists
    if (crewStorage.getCrewMap().count(id)) {
        std::cout << "Crew member with ID " << id << " already exists.\n";
        return;
    }
    std::cout << "Enter Name: ";
    std::cin.ignore(); 
    std::getline(std::cin, name);
    std::cout << "Enter Role (Pilot/Co-Pilot/Flight Attendant): ";
    std::getline(std::cin, role);
    std::cout << "Enter Max Hours per Week: ";
    std::cin >> maxHours;

    auto crewMember = std::make_shared<CrewMember>(id, name, role, maxHours);
    crewStorage.getCrewMap()[id] = crewMember;
    crewStorage.saveCrew();
    std::cout << "Crew member added successfully\n";
}

void Administrator::removeCrewMember(CrewStorage& crewStorage) {
    std::string id;
    std::cout << "Enter Crew ID to remove: ";
    std::cin >> id;
    auto it = crewStorage.getCrewMap().find(id);
    if (it != crewStorage.getCrewMap().end()) {
        crewStorage.getCrewMap().erase(it);
        crewStorage.saveCrew();
        std::cout << "Crew member removed successfully.\n";
    } else {
        std::cout << "No crew member found with ID " << id << ".\n";
    }
}

void Administrator::add_Flight(FlightStorage& flightstorage,AircraftStorage& aircraftstorage,CrewStorage& crewstorage){
    flightmanagment.addFlight( flightstorage, aircraftstorage, crewstorage);
}

void Administrator::remove_Flight(FlightStorage& flightstorage){
    flightmanagment.removeFlight(flightstorage);
}

void Administrator::update_Flight(FlightStorage& flightstorage){
    flightmanagment.updateFlight(flightstorage);
}

void Administrator::assign_Crew(CrewStorage& crewstorage,std::shared_ptr<Flight> flight){
    flightmanagment.assignCrew(crewstorage,flight);
}

void Administrator::generateOperationalReport(FlightStorage& fs, ReservationStorage& rs){

}

void Administrator::displayMenu()const{
        std::cout << "\n--- Administrator Menu ---\n";
        std::cout << "1. Manage Flights\n";
        std::cout << "2. Manage Aircraft\n";
        std::cout << "3. Manage Users\n";
        std::cout << "4. Generate Reports\n";
        std::cout << "5. Logout\n";
}


void Administrator::handleMenuChoice(FlightStorage& flightStorage, AircraftStorage& aircraftStorage,  UserStorage& userStorage, CrewStorage& crewStorage,
   ReservationStorage& reservationStorage) {
    int choice;

    while (true) {
        displayMenu();
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: { // Manage Flights
                int flightChoice;
                while (true) {
                    std::cout << "\n--- Manage Flights ---\n";
                    std::cout << "1. Add New Flight\n";
                    std::cout << "2. Update Existing Flight\n";
                    std::cout << "3. Remove Flight\n";
                    std::cout << "4. View All Flights\n";
                    std::cout << "5. Back to Main Menu\n";
                    std::cout << "Enter choice: ";
                    std::cin >> flightChoice;

                    if (flightChoice == 1)
                        add_Flight(flightStorage, aircraftStorage, crewStorage);
                    else if (flightChoice == 2)
                        update_Flight(flightStorage);
                    else if (flightChoice == 3)
                        remove_Flight(flightStorage);
                    else if (flightChoice == 4)
                        flightmanagment.displayAllFlights(flightStorage);
                    else if (flightChoice == 5)
                        break; // back to main admin menu
                    else
                        std::cout << "Invalid choice. Try again.\n";
                }
                break;
            }

            case 2: { // Manage Aircraft
                int aircraftChoice;
                while (true) {
                    std::cout << "\n--- Manage Aircraft ---\n";
                    std::cout << "1. Add Aircraft\n";
                    std::cout << "2. Remove Aircraft\n";
                    std::cout << "3. View All Aircraft\n";
                    std::cout << "4. Back to Main Menu\n";
                    std::cout << "Enter choice: ";
                    std::cin >> aircraftChoice;

                    if (aircraftChoice == 1)
                        aircraftmanagement.addAircraft(aircraftStorage);
                    else if (aircraftChoice == 2)
                        aircraftmanagement.removeAircraft(aircraftStorage);
                    else if (aircraftChoice == 3)
                        aircraftmanagement.displayAllAircraft(aircraftStorage);
                    else if (aircraftChoice == 4)
                        break;
                    else
                        std::cout << "Invalid choice. Try again.\n";
                }
                break;
            }

            case 3: { // Manage Users
                int userChoice;
                while (true) {
                    std::cout << "\n--- Manage Users ---\n";
                    std::cout << "1. Create User Account\n";
                    std::cout << "2. Update User Account\n";
                    std::cout << "3. Delete User Account\n";
                    std::cout << "4. Back to Main Menu\n";
                    std::cout << "Enter choice: ";
                    std::cin >> userChoice;

                    if (userChoice == 1)
                        createUserAccount(userStorage, flightStorage);
                    else if (userChoice == 2)
                        updateUserAccount(userStorage);
                    else if (userChoice == 3)
                        deleteUserAccount(userStorage);
                    else if (userChoice == 4)
                        break;
                    else
                        std::cout << "Invalid choice. Try again.\n";
                }
                break;
            }

            case 4: { // Generate Reports
                std::cout << "\n--- Generate Reports ---\n";
                std::cout << "1. Reservation Summary\n";
                std::cout << "2. Flight Statistics\n";
                std::cout << "3. Back to Main Menu\n";

                int reportChoice;
                std::cout << "Enter choice: ";
                std::cin >> reportChoice;
                
                std::cout<<"This feature is not implemented yet\n";
                // if (reportChoice == 1)
                    // generateOperationalReport(flightStorage,reservationStorage);
                // else if (reportChoice == 2)
                //     flightStorage.generateFlightReport();
                // else if (reportChoice == 3)
                //     break;
                // else
                //     std::cout << "Invalid choice.\n";
                break;
            }

            case 5:
                std::cout << "Logging out...\n";
                return;

            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}
