#ifndef DIFFRACTIONVISUALPAGE_H
#define DIFFRACTIONVISUALPAGE_H
#include "include/Visualisation/DiffractionWidget.h"
#include <QLabel>
#include <QSlider>
#include <QHBoxLayout>
#include <QPushButton>

class DiffractionPage: public QWidget{
    Q_OBJECT

    QSlider* distSlider;
    QLabel* distance;
    QLabel* distVal;
    QPushButton* stop;
    QPushButton* start;
    QVBoxLayout* tools;
    QHBoxLayout* main;
    difractionwidget* picture;
    QPushButton* exit;
    QPushButton* graphic;
private slots:
    void SetGap();
    void SetLabel();
    void BlockButton();
signals:
    void EX();
    void Graph();
public:
    DiffractionPage(difractionwidget*,QWidget* parent=nullptr);
    ~DiffractionPage();
};

#endif
