#pragma once
#include <iostream>
#include<memory>

class User{
    protected:
    std::string username;
    std::string password;
    std::string phone;
    std::string email;
    std::string role;

    public:
       User(const std::string& uname, const std::string& pwd,
         const std::string& r, const std::string& phoneNum,
         const std::string& mail)
        : username(uname), password(pwd),role(r), phone(phoneNum), email(mail){}

    virtual ~User(){

    }

    std::string& getusername(){
        return username;
    }

     std::string getEmail() const {
        return email;
     }

    std::string getPhone() const { 
        return phone; 
    }

    std::string getRole() const { 
        return role;
     }

    std::string getPassword() const {
         return password; 
        }

    void setPassword(const std::string& newPassword) { 
        password = newPassword;
     }
    void setPhone(const std::string& newPhone){ 
        phone = newPhone; 
    }
    void setEmail(const std::string& newEmail) { 
        email = newEmail; 
    }

    virtual void displayInfo() const = 0;

    virtual void displayMenu() const = 0;

    



};