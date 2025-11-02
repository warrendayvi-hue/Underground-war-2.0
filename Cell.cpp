#include "Cell.h"

Cell::Cell(int x, int y) : owner(-1), strength(0), x(x), y(y) {}

int Cell::getOwner() const {
    return owner;
}

void Cell::setOwner(int owner) {
    this->owner = owner;
}

int Cell::getStrength() const {
    return strength;
}

void Cell::setStrength(int strength) {
    this->strength = strength;
}

void Cell::addStrength(int amount) {
    this->strength += amount;
}

int Cell::getX() const {
    return x;
}

int Cell::getY() const {
    return y;
}

bool Cell::isNeutral() const {
    return owner == -1;
}
