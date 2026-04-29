#include <QApplication>
#include <QWidget>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

#include "integwidget.h"

class NumberInputWidget : public QWidget {
    Q_OBJECT

public:
    IntegWidget* graph_area;
    NumberInputWidget(QWidget *parent, IntegWidget* graph_area);

private slots:
    void processNumbers();

private:
    QDoubleSpinBox *spinBox1;
    QDoubleSpinBox *spinBox2;
    QLabel *resultLabel;
};
