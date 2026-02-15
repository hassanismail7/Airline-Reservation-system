#pragma once
#include "json.hpp"
#include <string>
#include<unordered_map>
#include<memory>
#include"../inc/CrewMember.h"

class CrewStorage{
private:
std::string filename;
std::unordered_map<std::string , std::shared_ptr<CrewMember>> CrewMap;

public:
CrewStorage(const std::string fn="crew.json");
std::unordered_map<std::string, std::shared_ptr<CrewMember>>& getCrewMap() {
        return CrewMap;
    }
std::shared_ptr<CrewMember> getCrewMember(const std::string crewId);
void loadCrew();
void saveCrew();




};