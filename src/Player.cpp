#include "Player.h"
#include "Maze.h"

Player::Player(int startX, int startY) : x(startX), y(startY) {
}

int Player::getX() const {
    return x;
}

int Player::getY() const {
    return y;
}

void Player::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

bool Player::move(Direction dir, const Maze& maze) {
    std::pair<int, int> offset = getDirectionOffset(dir);
    int dx = offset.first;
    int dy = offset.second;
    int newX = x + dx;
    int newY = y + dy;
    
    if (maze.canMoveTo(newX, newY)) {
        x = newX;
        y = newY;
        return true;
    }
    
    return false;
}

std::vector<std::string> Player::getPerception(const Maze& maze) const {
    return maze.getPerceptionHints(x, y);
}

