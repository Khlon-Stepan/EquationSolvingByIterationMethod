#include <QApplication>
#include <QWidget>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

#include "integwidget.h"

class EpsInputWidget : public QWidget {
    Q_OBJECT

public:
    IntegWidget* graph_area;
    EpsInputWidget(QWidget *parent, IntegWidget* graph_area);

private slots:
    void processNumbers();

private:
    QDoubleSpinBox *spinBox;
    QLabel *resultLabel;
};
