#include "inputeps.h"

EpsInputWidget::EpsInputWidget(QWidget *parent, IntegWidget* graph_area) : QWidget(parent) {
    this->graph_area = graph_area;
    QLabel *label = new QLabel("eps:", this);
    setFixedSize(200, 200);

    spinBox = new QDoubleSpinBox(this);
    spinBox->setRange(0.000001, 999999.999999);
    spinBox->setValue(0.01);
    spinBox->setDecimals(6);
    spinBox->setSingleStep(0.0001);

    QPushButton *processBtn = new QPushButton("Solve for this eps", this);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QHBoxLayout *row1 = new QHBoxLayout();
    row1->addWidget(label);
    row1->addWidget(spinBox);

    mainLayout->addLayout(row1);
    mainLayout->addWidget(processBtn);

    // Подключаем сигнал
    connect(processBtn, &QPushButton::clicked, this, &EpsInputWidget::processNumbers);
}

void EpsInputWidget::processNumbers() {
    double eps = spinBox->value();

    graph_area->setEps(eps);
    graph_area->setEqFlag(true);
    graph_area->setEqFlag2(true);
    graph_area->update();
}
