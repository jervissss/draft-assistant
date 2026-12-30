#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>
#include <unordered_map>
using json = nlohmann::json;

int main()
{
    std::cout << "Draft Assistant v0.1" << std::endl;
    std::ifstream file("data/heroes.json");
    if (!file.is_open())
    {
        std::cout << "File not opened, exit." << std::endl;
        return 1;
    }
    json heroes = json::parse(file);
    std::unordered_map<int, std::string> idToHeroName;
    for (const auto& hero : heroes)
    {
        idToHeroName.insert({hero.at("id").get<int>(), hero.at("localized_name").get<std::string>()});
    }
    std::cout << "size: " << idToHeroName.size() << std::endl;
    std::cout << "id 1 = " << idToHeroName.at(1) << std::endl;
    std::cout << "id 2 = " << idToHeroName.at(2) << std::endl;
    std::cout << "id 96 = " << idToHeroName.at(96) << std::endl;
    return 0;
}
