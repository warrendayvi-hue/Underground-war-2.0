#ifndef GAME_H
#define GAME_H

#include "Map.h"
#include "Kingdom.h"
#include <vector>
#include <memory>
#include <random>

class Game {
private:
    Map map;
    std::vector<std::unique_ptr<Kingdom>> kingdoms;
    int turnNumber;
    bool gameOver;
    std::mt19937 rng;
    
    void initializeKingdoms();
    void processTurn();
    void expandKingdom(Kingdom& kingdom);
    void checkWinCondition();
    void updateTerritoryCount();
    
    int getAliveKingdomCount() const;
    Kingdom* getWinner() const;

public:
    Game(int mapWidth = 40, int mapHeight = 20, int numKingdoms = 6);
    
    void run();
    void displayStatus() const;
    
    bool isGameOver() const;
    int getTurnNumber() const;
};

#endif
