#include"../inc/CrewMember.h"

CrewMember::CrewMember(const std::string& id, const std::string& n,const std::string& r,int maxHours,int hoursSched,bool b): crewId(id), name(n), role(r),
    maxHoursPerWeek(maxHours), hoursScheduled(hoursSched) ,available(b){}


std::string CrewMember::getCrewId() const {
    return crewId;
}

std::string CrewMember::getName() const {
    return name;
}

std::string CrewMember::getRole() const {
    return role;
}

int CrewMember::getMaxHoursPerWeek() const {
    return maxHoursPerWeek;
}

int CrewMember::getHoursScheduled() const {
    return hoursScheduled;
}

bool CrewMember::isavailable() const { 
    return available;
}

void CrewMember::setCrewId(const std::string& id) {
    crewId = id;
}

void CrewMember::setName(const std::string& n) {
    name = n;
}

void CrewMember::setRole(const std::string& r) {
    role = r;
}

void CrewMember::setMaxHoursPerWeek(int maxHours) {
    maxHoursPerWeek = maxHours;
}

void CrewMember::setHoursScheduled(int hours) {
    hoursScheduled = hours;
}
void CrewMember::setavailablity(bool b){
    available=b;
}