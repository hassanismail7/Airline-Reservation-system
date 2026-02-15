#include"../inc/Aircraft.h"
#include<string>

Aircraft::Aircraft(const std::string& iD,const std::string& t, int seats, const std::string& mdl, std::vector<std::string>& maint, bool avail)
  : id(iD),type(t), totalSeats(seats), model(mdl), maintenanceSchedule(maint), available(avail) {}
 
std::string Aircraft::getID()const{return id;}

std::string Aircraft::getType()const{return type;}

int Aircraft::gettotalSeats()const{return totalSeats;}

std::string Aircraft::getModel() const { return model; }

std::vector<std::string>& Aircraft::getMaintenanceSchedule()  { return maintenanceSchedule; }

bool Aircraft::isAvailable() const { return available; }

void Aircraft::setAvailability(bool a) { available = a; }

void Aircraft::setType(const std::string& t) { type = t; }

void Aircraft::setModel(const std::string& m) { model = m; }

void Aircraft::setTotalSeats(int seats) { totalSeats = seats; }

