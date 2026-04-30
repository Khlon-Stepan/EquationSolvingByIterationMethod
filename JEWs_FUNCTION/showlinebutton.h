#include <QApplication>
#include <QWidget>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

#include "integwidget.h"

class ShowLineButton : public QWidget {
    Q_OBJECT

public:
    IntegWidget* graph_area;
    ShowLineButton(QWidget *parent, IntegWidget* graph_area);

private slots:
    void pressButton();

};

