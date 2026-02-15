#pragma once
#include<string>
#include<vector>

class Aircraft{
private:
std::string id;
std::string type;
int totalSeats;
std::string model;
std::vector<std::string> maintenanceSchedule;
bool available;

public:
Aircraft(const std::string& iD,const std::string& t, int seats, const std::string& mdl, std::vector<std::string>&  maint, bool avail = true);

std::string getID()const;

std::string getType()const;
   
int gettotalSeats()const;  

std::string getModel() const;

std::vector<std::string>& getMaintenanceSchedule();

bool isAvailable() const;

void setAvailability(bool a); 

void setType(const std::string& t);

void setModel(const std::string& m);

void setTotalSeats(int seats);


};