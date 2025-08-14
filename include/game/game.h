#pragma once

#include <cstdint>
#include <utility>
#include <vector>

class Game {
public:
    Game() = default;
    enum class XO : int8_t {
        E,
        X,
        O 
    };
    // NOLINTNEXTLINE(readability-identifier-length, bugprone-easily-swappable-parameters)
    void setCell(const int& y, const int& x, const XO& xo) {
        field[y][x] = xo;
    }

    auto checkWin() -> XO {
        XO horizontal = checkHorizontal().first;
        XO vertical = checkVertical().first;
        XO diagonal = checkDiagonal().first;

        if (horizontal != XO::E) {
            return horizontal;
        }

        if (vertical != XO::E) {
            return vertical;
        } 
        
        return diagonal;
    }

    auto getField() -> std::vector<std::vector<XO>> {
        return field;
    }

    auto getCurrentTurn() -> XO {
        return currentTurn;
    }

    void nextTurn() {
        if (currentTurn == XO::X) {
            currentTurn = XO::O;
        } else {
            currentTurn = XO::X;
        }
    }
    
    auto checkHorizontal() -> std::pair<XO, int> {
        for (int i = 0; i < 3; ++i) {
            if (field[i][0] == field[i][1] && field[i][1] == field[i][2]) {
                return std::make_pair(field[i][0], i);
            }
        }
        return std::make_pair(XO::E, -1);
    }

    auto checkVertical() -> std::pair<XO, int> {
        for (int i = 0; i < 3; ++i) {
            if (field[0][i] == field[1][i] && field[1][i] == field[2][i]) {
                return std::make_pair(field[0][i], i);
            }
        }
        return std::make_pair(XO::E, -1);
    }

    auto checkDiagonal() -> std::pair<XO, int> {
        if (field[0][0] == field[1][1] && field[1][1] == field[2][2]) {
           return std::make_pair(field[0][0], 0); 
        }

        if(field[0][2] == field[1][1] && field[1][1] == field[2][0]) {
            return std::make_pair(field[0][2], 1);
        }

        return std::make_pair(XO::E, -1);
    }

    void resetField() {
        field = {
            {XO::E, XO::E, XO::E},
            {XO::E, XO::E, XO::E},
            {XO::E, XO::E, XO::E}
        };
    }

    auto checkDraw() -> bool {
        int occupiedCells = 0;
        const int all = 9;
        for (auto& row : field) {
            for (auto& cell : row) {
                if (cell != XO::E) {
                    ++occupiedCells;
                }
            }
        }
        return occupiedCells == all;
    }
private:
    XO currentTurn = XO::X;
    std::vector<std::vector<XO>> field = {
        {XO::E, XO::E, XO::E},
        {XO::E, XO::E, XO::E},
        {XO::E, XO::E, XO::E}
    };
};