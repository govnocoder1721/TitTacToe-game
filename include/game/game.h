#pragma once

#include <cstdint>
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
        XO horizontal = checkHorizontal();
        XO vertical = checkVertical();
        XO diagonal = checkDiagonal();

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
private:
    XO currentTurn = XO::X;
    std::vector<std::vector<XO>> field = {
        {XO::E, XO::E, XO::E},
        {XO::E, XO::E, XO::E},
        {XO::E, XO::E, XO::E}
    };

    auto checkHorizontal() -> XO {
        for (int i = 0; i < 3; ++i) {
            if (field[i][0] == field[i][1] && field[i][1] == field[i][2]) {
                return field[i][0];
            }
        }
        return XO::E;
    }

    auto checkVertical() -> XO {
        for (int i = 0; i < 3; ++i) {
            if (field[0][i] == field[1][i] && field[1][i] == field[2][i]) {
                return field[0][i];
            }
        }
        return XO::E;
    }

    auto checkDiagonal() -> XO {
        if (field[0][0] == field[1][1] && field[1][1] == field[2][2]) {
           return field[0][0]; 
        }

        if(field[0][2] == field[1][1] && field[1][1] == field[2][0]) {
            return field[0][2];
        }

        return XO::E;
    }
};