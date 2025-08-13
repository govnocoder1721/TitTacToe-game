#pragma once

#include <QWidget>
#include <QPushButton>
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
};