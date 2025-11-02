#include "Kingdom.h"

Kingdom::Kingdom(int id, const std::string& name, const std::string& color, Strategy strat)
    : id(id), name(name), color(color), territoryCount(0), isAlive(true), strategy(strat) {}

int Kingdom::getId() const {
    return id;
}

std::string Kingdom::getName() const {
    return name;
}

std::string Kingdom::getColor() const {
    return color;
}

int Kingdom::getTerritoryCount() const {
    return territoryCount;
}

void Kingdom::setTerritoryCount(int count) {
    this->territoryCount = count;
    if (territoryCount <= 0) {
        isAlive = false;
    }
}

void Kingdom::addTerritory(int amount) {
    territoryCount += amount;
}

void Kingdom::removeTerritory(int amount) {
    territoryCount -= amount;
    if (territoryCount <= 0) {
        isAlive = false;
    }
}

bool Kingdom::getIsAlive() const {
    return isAlive;
}

void Kingdom::setIsAlive(bool alive) {
    this->isAlive = alive;
}

Strategy Kingdom::getStrategy() const {
    return strategy;
}

void Kingdom::setStrategy(Strategy strat) {
    this->strategy = strat;
}
