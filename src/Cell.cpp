#include "Cell.h"

Cell::Cell() : type(CellType::Normal) {
}

Cell::Cell(CellType cellType) : type(cellType) {
}

CellType Cell::getType() const {
    return type;
}

void Cell::setType(CellType cellType) {
    type = cellType;
}

bool Cell::isWall() const {
    return type == CellType::Wall;
}

bool Cell::isExit() const {
    return type == CellType::Exit;
}

bool Cell::isDanger() const {
    return type == CellType::Danger;
}
