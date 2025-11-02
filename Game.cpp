#include "Game.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <algorithm>

Game::Game(int mapWidth, int mapHeight, int numKingdoms)
    : map(mapWidth, mapHeight), turnNumber(0), gameOver(false) {
    
    std::random_device rd;
    rng.seed(rd());
    
    initializeKingdoms();
    map.initializeKingdoms(kingdoms);
    updateTerritoryCount();
}

void Game::initializeKingdoms() {
    std::vector<std::string> names = {
        "Ruby", "Sapphire", "Emerald", "Topaz", "Amethyst", "Aquamarine", "Pearl", "Onyx"
    };
    
    std::vector<std::string> colors = {
        "\033[91m", "\033[94m", "\033[92m", "\033[93m", 
        "\033[95m", "\033[96m", "\033[97m", "\033[90m"
    };
    
    std::vector<Strategy> strategies = {
        Strategy::AGGRESSIVE, Strategy::BALANCED, Strategy::DEFENSIVE,
        Strategy::AGGRESSIVE, Strategy::BALANCED, Strategy::DEFENSIVE,
        Strategy::BALANCED, Strategy::AGGRESSIVE
    };
    
    int numKingdoms = std::min(6, static_cast<int>(names.size()));
    
    for (int i = 0; i < numKingdoms; i++) {
        kingdoms.push_back(std::make_unique<Kingdom>(i, names[i], colors[i], strategies[i]));
    }
}

void Game::run() {
    std::cout << "\n╔════════════════════════════════════════╗\n";
    std::cout << "║      MARBLE KINGDOMS - GAME START      ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";
    
    displayStatus();
    map.display(kingdoms);
    
    std::cout << "Press Enter to start the simulation...";
    std::cin.get();
    
    while (!gameOver) {
        turnNumber++;
        processTurn();
        
        std::cout << "\033[2J\033[H";
        
        std::cout << "\n╔════════════════════════════════════════╗\n";
        std::cout << "║         MARBLE KINGDOMS - TURN " << std::setw(3) << turnNumber << "     ║\n";
        std::cout << "╚════════════════════════════════════════╝\n";
        
        displayStatus();
        map.display(kingdoms);
        
        checkWinCondition();
        
        if (!gameOver) {
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }
    }
    
    Kingdom* winner = getWinner();
    if (winner) {
        std::cout << "\n╔════════════════════════════════════════╗\n";
        std::cout << "║            GAME OVER!                  ║\n";
        std::cout << "╚════════════════════════════════════════╝\n\n";
        std::cout << winner->getColor() << winner->getName() << " Kingdom" << "\033[0m" << " has conquered the realm!\n";
        std::cout << "Territory controlled: " << winner->getTerritoryCount() << " cells\n";
        std::cout << "Turns taken: " << turnNumber << "\n\n";
    }
}

void Game::processTurn() {
    updateTerritoryCount();
    
    for (auto& kingdom : kingdoms) {
        if (kingdom->getIsAlive()) {
            expandKingdom(*kingdom);
        }
    }
}

void Game::expandKingdom(Kingdom& kingdom) {
    std::vector<std::pair<int, int>> expansionCandidates;
    
    for (int y = 0; y < map.getHeight(); y++) {
        for (int x = 0; x < map.getWidth(); x++) {
            Cell& cell = map.getCell(x, y);
            if (cell.getOwner() == kingdom.getId()) {
                auto adjacent = map.getAdjacentCells(x, y);
                for (const auto& [ax, ay] : adjacent) {
                    Cell& adjCell = map.getCell(ax, ay);
                    if (adjCell.getOwner() != kingdom.getId()) {
                        expansionCandidates.push_back({ax, ay});
                    }
                }
            }
        }
    }
    
    if (expansionCandidates.empty()) {
        return;
    }
    
    int expansionRate = 1;
    switch (kingdom.getStrategy()) {
        case Strategy::AGGRESSIVE:
            expansionRate = 3;
            break;
        case Strategy::BALANCED:
            expansionRate = 2;
            break;
        case Strategy::DEFENSIVE:
            expansionRate = 1;
            break;
    }
    
    std::shuffle(expansionCandidates.begin(), expansionCandidates.end(), rng);
    
    int expansions = std::min(expansionRate, static_cast<int>(expansionCandidates.size()));
    for (int i = 0; i < expansions; i++) {
        auto [x, y] = expansionCandidates[i];
        Cell& targetCell = map.getCell(x, y);
        
        if (targetCell.isNeutral()) {
            targetCell.setOwner(kingdom.getId());
            targetCell.setStrength(5);
        } else {
            std::uniform_int_distribution<> combatDist(1, 10);
            int attackPower = combatDist(rng);
            int defensePower = combatDist(rng);
            
            if (kingdom.getStrategy() == Strategy::AGGRESSIVE) {
                attackPower += 2;
            } else if (kingdom.getStrategy() == Strategy::DEFENSIVE) {
                defensePower -= 1;
            }
            
            if (attackPower > defensePower) {
                targetCell.setOwner(kingdom.getId());
                targetCell.setStrength(attackPower);
            }
        }
    }
}

void Game::updateTerritoryCount() {
    for (auto& kingdom : kingdoms) {
        int count = map.countTerritory(kingdom->getId());
        kingdom->setTerritoryCount(count);
    }
}

void Game::checkWinCondition() {
    int aliveCount = getAliveKingdomCount();
    
    if (aliveCount <= 1) {
        gameOver = true;
        return;
    }
    
    int totalCells = map.getWidth() * map.getHeight();
    for (const auto& kingdom : kingdoms) {
        if (kingdom->getIsAlive() && kingdom->getTerritoryCount() > totalCells * 0.7) {
            gameOver = true;
            return;
        }
    }
    
    if (turnNumber >= 500) {
        gameOver = true;
    }
}

int Game::getAliveKingdomCount() const {
    int count = 0;
    for (const auto& kingdom : kingdoms) {
        if (kingdom->getIsAlive()) {
            count++;
        }
    }
    return count;
}

Kingdom* Game::getWinner() const {
    Kingdom* winner = nullptr;
    int maxTerritory = 0;
    
    for (const auto& kingdom : kingdoms) {
        if (kingdom->getTerritoryCount() > maxTerritory) {
            maxTerritory = kingdom->getTerritoryCount();
            winner = kingdom.get();
        }
    }
    
    return winner;
}

void Game::displayStatus() const {
    std::cout << "\nKingdom Status:\n";
    std::cout << "───────────────────────────────────────\n";
    
    for (const auto& kingdom : kingdoms) {
        if (kingdom->getIsAlive()) {
            std::cout << kingdom->getColor() << "● " << kingdom->getName() 
                      << "\033[0m - Territory: " << std::setw(4) << kingdom->getTerritoryCount()
                      << " | Strategy: ";
            
            switch (kingdom->getStrategy()) {
                case Strategy::AGGRESSIVE:
                    std::cout << "Aggressive";
                    break;
                case Strategy::BALANCED:
                    std::cout << "Balanced";
                    break;
                case Strategy::DEFENSIVE:
                    std::cout << "Defensive";
                    break;
            }
            std::cout << "\n";
        } else {
            std::cout << "\033[90m● " << kingdom->getName() << " - ELIMINATED\033[0m\n";
        }
    }
    std::cout << "───────────────────────────────────────\n";
}

bool Game::isGameOver() const {
    return gameOver;
}

int Game::getTurnNumber() const {
    return turnNumber;
}
