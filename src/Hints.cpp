#include "Hints.h"
#include <string>

std::string ExitHint::getDescription(int distance, Direction direction) const {
    if (distance == 0) {
        return "You have reached the exit!";
    } else if (distance == 1) {
        return "You feel an exit " + directionToString(direction) + " (1 step away).";
    } else {
        return "You feel an exit " + directionToString(direction) + " (" + std::to_string(distance) + " steps away).";
    }
}

std::string DangerHint::getDescription(int distance, Direction direction) const {
    if (distance == 0) {
        return "You sense danger here!";
    } else if (distance == 1) {
        return "You sense danger " + directionToString(direction) + " (1 step away).";
    } else {
        return "You sense danger " + directionToString(direction) + " (" + std::to_string(distance) + " steps away).";
    }
}

