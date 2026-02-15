#pragma once
#include<string>

class CrewMember{
private:
std::string crewId;
std::string name;
std::string role;
int maxHoursPerWeek;
int hoursScheduled;
bool available;

public:
    CrewMember(const std::string& id, const std::string& n, const std::string& r, int maxHours,int hoursSched = 0,bool a=true);

    // Getters
    std::string getCrewId() const;
    std::string getName() const;
    std::string getRole() const;
    int getMaxHoursPerWeek() const;
    int getHoursScheduled() const;
    bool isavailable()const;

    // Setters
    void setCrewId(const std::string& id);
    void setName(const std::string& n);
    void setRole(const std::string& r);
    void setMaxHoursPerWeek(int maxHours);
    void setHoursScheduled(int hours);
    void setavailablity(bool b);

};