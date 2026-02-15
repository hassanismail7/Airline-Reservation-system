#pragma once
#include"../inc/User.h"
#include"../inc/UserStorage.h"

class Authentication{
private:
UserStorage& userstorage;

public:
Authentication(UserStorage& us);

User* login(const std::string& username, const std::string& password);
 


};