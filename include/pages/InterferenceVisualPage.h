#ifndef INTERFERENCEVISUALPAGE_H
#define INTERFERENCEVISUALPAGE_H
#include "include/Visualisation/InterferenceWidget.h"
#include <QLabel>
#include <QSlider>
#include <QHBoxLayout>
#include <QPushButton>
class InterferencePage: public QWidget{
    Q_OBJECT

    QSlider* distSlider;
    QLabel* distance;
    QLabel* distVal;
    QPushButton* stop;
    QPushButton* start;
    QVBoxLayout* tools;
    QHBoxLayout* main;
    InterferenceWidget* picture;
    QPushButton* close;
    QPushButton* graph;
    QPushButton* intence;
signals:
    void CLOSED();
    void GRAPHIC();
    void INTENCE();
private slots:
    void SetDistance();
    void SetLabel();
    void BlockButton();
public:
    InterferencePage(InterferenceWidget*,QWidget* parent=nullptr);

    ~InterferencePage();

};

#endif
