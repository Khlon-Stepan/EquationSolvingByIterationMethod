#include "inputborders.h"

NumberInputWidget::NumberInputWidget(QWidget *parent, IntegWidget* graph_area) : QWidget(parent) {
    this->graph_area = graph_area;
    // Создаем поля для ввода чисел
    // this->setStyleSheet("background-color: white;");
    QLabel *label1 = new QLabel("a:", this);
    QLabel *label2 = new QLabel("b:", this);

    spinBox1 = new QDoubleSpinBox(this);
    spinBox2 = new QDoubleSpinBox(this);

    // Настройка спинбоксов
    spinBox1->setRange(-999999.999, 999999.999);
    spinBox1->setDecimals(6);
    spinBox1->setSingleStep(0.1);
    spinBox1->setValue(this->graph_area->a);

    spinBox2->setRange(-999999.999, 999999.999);
    spinBox2->setDecimals(6);
    spinBox2->setSingleStep(0.1);
    spinBox2->setValue(this->graph_area->b);

    QPushButton *processBtn = new QPushButton("Ввести", this);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QHBoxLayout *row1 = new QHBoxLayout();
    row1->addWidget(label1);
    row1->addWidget(spinBox1);

    QHBoxLayout *row2 = new QHBoxLayout();
    row2->addWidget(label2);
    row2->addWidget(spinBox2);

    mainLayout->addLayout(row1);
    mainLayout->addLayout(row2);
    mainLayout->addWidget(processBtn);

    // Подключаем сигнал
    connect(processBtn, &QPushButton::clicked, this, &NumberInputWidget::processNumbers);
}

void NumberInputWidget::processNumbers() {
    double a = spinBox1->value();
    double b = spinBox2->value();
    if (a >= b) {
        QMessageBox::information(this, "Ошибка",
                                 QString("Данные некорректны\n"));
        spinBox1->setValue(this->graph_area->a);
        spinBox2->setValue(this->graph_area->b);
        return;
    }

    graph_area->setEqFlag(false);
    graph_area->setEqFlag2(false);
    graph_area->setBorders(a, b);
    graph_area->setX0((a + b) / 2.0);
    graph_area->update();

    QMessageBox::information(this, "Обработка завершена",
                             QString("Новое a: %1\nНовое b: %2\n")
                                 .arg(a, 0, 'f', 3)
                                 .arg(b, 0, 'f', 3));
}
