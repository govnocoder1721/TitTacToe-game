#include "widget.h"
#include "ui_widget.h"
#include <qdebug.h>
#include <qicon.h>
#include <qobject.h>
#include <qpushbutton.h>
#include <vector>
#include <QDir>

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
    for (auto& row : cells) {
        for (auto* cell : row) {
            QObject::connect(cell, &QPushButton::clicked, this, [cell, this]() {
                QIcon icon = game.getCurrentTurn() == Game::XO::X ? QIcon("./icons/x.svg") : QIcon("./icons/o.svg");
                cell->setIcon(icon);
                game.nextTurn();
            });
        }
    }
}