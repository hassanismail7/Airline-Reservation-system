#pragma once
#include "json.hpp"
#include <fstream>
#include <string>
#include<vector>
#include"User.h"
#include<memory>
#include"../inc/FlightStorage.h"

class ReservationStorage;


class UserStorage{
private:
std::string filename;
std::vector<std::unique_ptr<User>>users;

public:
UserStorage(const std::string& fname="users.json");
void loadUsers(FlightStorage& flightsStorage, ReservationStorage& reservationStorage);
void saveUsers();
std::vector<std::unique_ptr<User>>& getusers();
User* findUserByUsername(const std::string& uname);

};