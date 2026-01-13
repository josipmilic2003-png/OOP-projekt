#pragma once

enum class CellType {
    Normal,
    Wall,
    Exit
};

class Cell {
private:
    CellType type;

public:
    Cell();
    Cell(CellType cellType);
    
    CellType getType() const;
    void setType(CellType cellType);
    
    bool isWall() const;
    bool isExit() const;
};

