#include "widget.h"
#include "game.h"
#include "ui_widget.h"
#include <qdebug.h>
#include <qicon.h>
#include <qmessagebox.h>
#include <qobject.h>
#include <qpushbutton.h>
#include <utility>
#include <QMessageBox>
#include <vector>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    setupCells();
    setupCellsSlots();
}

Widget::~Widget() {
    delete ui;
}

void Widget::setupCells() {
    cells = {
        {ui->cell1_1, ui->cell1_2, ui->cell1_3},
        {ui->cell2_1, ui->cell2_2, ui->cell2_3},
        {ui->cell3_1, ui->cell3_2, ui->cell3_3}
    };
}

void Widget::setupCellsSlots() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            QObject::connect(cells[i][j], &QPushButton::clicked, this, [=, this]() {
                handleCellClick(cells[i][j], i, j);
            });
        }
    }
}

void Widget::resetCells() {
    for (auto& row : cells) {
        for (auto* cell : row) {
            cell->setStyleSheet("");
            cell->setIcon(QIcon());
        }
    }
}

void Widget::newGame() {
    resetCells();

    if (!cells[0][0]->isEnabled()) {
        toggleCells();
    }

    game.resetField();
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void Widget::handleCellClick(QPushButton* cell, int row, int column) {
    if (!cell->icon().isNull()) {
        return;
    } 

    const Game::XO currentTurn = game.getCurrentTurn();

    QIcon icon = currentTurn == Game::XO::X ? QIcon("./icons/x.svg") : QIcon("./icons/o.svg");
    cell->setIcon(icon);
    game.setCell(row, column, currentTurn);
    
    if (game.checkDraw()) {
        QMessageBox::information(this, "Game finished", "Draw");
        toggleCells();
        return;
    }

    Game::XO win = game.checkWin();

    if (win != Game::XO::E) {
        QMessageBox::information(this, "Game finished", QString(win == Game::XO::X ? "X" : "O") + " won");
        handleWin();
        return;
    }
                
    game.nextTurn();
}

void Widget::handleWin() {
    std::pair<Game::XO, int> horizontal = game.checkHorizontal();

    toggleCells();

    if (horizontal.first != Game::XO::E) {
            highlightHorizontalWinCells(horizontal.second);
            return;
    }

    std::pair<Game::XO, int> vertical = game.checkVertical();

    if (vertical.first != Game::XO::E) {
        highlightVerticalWinCells(vertical.second);
        return;
    }

    std::pair<Game::XO, int> diagonal = game.checkDiagonal();

    if (diagonal.first != Game::XO::E) {
        highlightDiagonalWinCells(diagonal.second);
        return;
    }
}

void Widget::toggleCells() {
    for (auto& row : cells) {
        for (auto* cell : row) {
            cell->setEnabled(!cell->isEnabled());
        }
    }
}

void Widget::highlightHorizontalWinCells(int row) {
    for (int i = 0; i < 3; ++i) {
        cells[row][i]->setStyleSheet("background-color: #0F0");
    }
}

void Widget::highlightVerticalWinCells(int column) {
    for (int i = 0; i < 3; ++i) {
        cells[i][column]->setStyleSheet("background-color: #0F0");
    }
}

void Widget::highlightDiagonalWinCells(int diagonal) {
    if (diagonal == 0) {
        for (int i = 0; i < 3; ++i) {
            cells[i][i]->setStyleSheet("background-color: #0F0");
        }
    } else {
        for (int i = 0, j = 2; i < 3 && j >= 0; ++i, --j) {
            cells[i][j]->setStyleSheet("background-color: #0F0");
        } 
    }
}

void Widget::on_restart_clicked() {
    newGame();
}