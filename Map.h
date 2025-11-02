#ifndef MAP_H
#define MAP_H

#include "Cell.h"
#include "Kingdom.h"
#include <vector>
#include <memory>

class Map {
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> grid;
    
    std::string getColorCode(int kingdomId) const;
    std::string getResetCode() const;

public:
    Map(int width, int height);
    
    int getWidth() const;
    int getHeight() const;
    
    Cell& getCell(int x, int y);
    const Cell& getCell(int x, int y) const;
    
    bool isValidPosition(int x, int y) const;
    
    void initializeKingdoms(const std::vector<std::unique_ptr<Kingdom>>& kingdoms);
    
    void display(const std::vector<std::unique_ptr<Kingdom>>& kingdoms) const;
    
    std::vector<std::pair<int, int>> getAdjacentCells(int x, int y) const;
    
    int countTerritory(int kingdomId) const;
};

#endif
