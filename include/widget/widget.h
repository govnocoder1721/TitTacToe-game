#pragma once

#include <QWidget>
#include <QPushButton>
#include <qpushbutton.h>
#include <vector>
#include <game.h>

namespace Ui {
class Widget;
}

class Widget : public QWidget {
    Q_OBJECT    
public:
    Widget(QWidget *parent = nullptr);
    ~Widget() override;
private:
    Ui::Widget *ui;
    Game game;
    std::vector<std::vector<QPushButton*>> cells;
    void setupCells();
    void setupCellsSlots();
    void handleCellClick(QPushButton* cell, int row, int column);
    void handleWin();
    void toggleCells();
    void resetCells();
    void newGame();
    void highlightHorizontalWinCells(int row);
    void highlightVerticalWinCells(int column);
    void highlightDiagonalWinCells(int diagonal);
// NOLINTNEXTLINE(readability-redundant-access-specifiers)
private slots: 
    void on_restart_clicked();
};