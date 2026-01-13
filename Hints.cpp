#include "Hints.h"

std::string WaterHint::getDescription(int distance, Direction direction) const {
    if (distance == 0) {
        return "You are standing at the water source. The source is here!";
    } else if (distance == 1) {
        return "You hear water dripping from the " + directionToString(direction) + ".";
    } else if (distance <= 3) {
        return "You hear faint water dripping from the " + directionToString(direction) + ".";
    } else {
        return "You sense faint water nearby.";
    }
}

std::string WindHint::getDescription(int distance, Direction direction) const {
    if (distance == 0) {
        return "You are standing at the wind source. The source is here!";
    } else if (distance == 1) {
        return "You feel wind from the " + directionToString(direction) + ".";
    } else if (distance <= 3) {
        return "You feel a gentle breeze from the " + directionToString(direction) + ".";
    } else {
        return "You sense faint wind nearby.";
    }
}

std::string DangerHint::getDescription(int distance, Direction direction) const {
    if (distance == 0) {
        return "You are standing at the danger source. The source is here!";
    } else if (distance == 1) {
        return "You feel danger from the " + directionToString(direction) + ".";
    } else if (distance <= 3) {
        return "You sense danger from the " + directionToString(direction) + ".";
    } else {
        return "You sense faint danger nearby.";
    }
}

std::string SoundHint::getDescription(int distance, Direction direction) const {
    if (distance == 0) {
        return "You are standing at the sound source. The source is here!";
    } else if (distance == 1) {
        return "You hear whispers from the " + directionToString(direction) + ".";
    } else if (distance <= 3) {
        return "You hear faint whispers from the " + directionToString(direction) + ".";
    } else {
        return "You sense faint whispers nearby.";
    }
}

