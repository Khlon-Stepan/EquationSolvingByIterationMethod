#include "showlinebutton.h"

ShowLineButton::ShowLineButton(QWidget *parent, IntegWidget* graph_area) : QWidget(parent) {
    this->graph_area = graph_area;

    QPushButton *processBtn = new QPushButton("Show y = x", this);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setFixedSize(200, 100);

    mainLayout->addWidget(processBtn);

    // Подключаем сигнал
    connect(processBtn, &QPushButton::clicked, this, &ShowLineButton::pressButton);
}

void ShowLineButton::pressButton() {
    graph_area->setSolveEq(!graph_area->getSolveEq());
    graph_area->update();
}
