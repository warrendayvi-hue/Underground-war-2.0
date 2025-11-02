#ifndef KINGDOM_H
#define KINGDOM_H

#include <string>

enum class Strategy {
    AGGRESSIVE,
    DEFENSIVE,
    BALANCED
};

class Kingdom {
private:
    int id;
    std::string name;
    std::string color;
    int territoryCount;
    bool isAlive;
    Strategy strategy;

public:
    Kingdom(int id, const std::string& name, const std::string& color, Strategy strat = Strategy::BALANCED);
    
    int getId() const;
    std::string getName() const;
    std::string getColor() const;
    
    int getTerritoryCount() const;
    void setTerritoryCount(int count);
    void addTerritory(int amount = 1);
    void removeTerritory(int amount = 1);
    
    bool getIsAlive() const;
    void setIsAlive(bool alive);
    
    Strategy getStrategy() const;
    void setStrategy(Strategy strat);
};

#endif
