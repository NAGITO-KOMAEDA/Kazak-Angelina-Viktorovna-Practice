#pragma once
#include <string>

struct Equipment {
    std::string name_of_equipment;
    int count_of_use;
    int cost_of_equipment;
    std::string imagePath;  

    Equipment(const std::string& name, int uses, int cost, const std::string& texPath = "")
        : name_of_equipment(name), count_of_use(uses), cost_of_equipment(cost), imagePath(texPath) {
    }
};
