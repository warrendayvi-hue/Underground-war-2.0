#ifndef CELL_H
#define CELL_H

class Cell {
private:
    int owner;
    int strength;
    int x, y;

public:
    Cell(int x = 0, int y = 0);
    
    int getOwner() const;
    void setOwner(int owner);
    
    int getStrength() const;
    void setStrength(int strength);
    void addStrength(int amount);
    
    int getX() const;
    int getY() const;
    
    bool isNeutral() const;
};

#endif
