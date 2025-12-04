#ifndef WAVESETTINGS_H
#define WAVESETTINGS_H


#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "include/Wave/WaveModelSetting.h"


class WaveSettings : public QWidget,public WaveModel
{
    Q_OBJECT
private:
    QLabel* w1;
    QLabel* w2;
    QLabel* Ampl1;
    QLabel* omega1;
    QLabel* phase1;

    QLabel* Ampl2;
    QLabel* omega2;
    QLabel* phase2;


    QLineEdit* A1;
    QLineEdit* A2;
    QLineEdit* F1;
    QLineEdit* F2;
    QLineEdit* P1;
    QLineEdit* P2;


    QVBoxLayout* lay;
    QHBoxLayout* lay0;
    QHBoxLayout* lay1;
    QHBoxLayout* lay2;
    QHBoxLayout* lay3;
    QHBoxLayout* lay4;
    QHBoxLayout* lay5;
    QHBoxLayout* lay6;

    QPushButton* save;
    QPushButton* saveToFile;
    QPushButton* OpenFromFile;

private slots:
    void saveFile();
    void OpenFile();
    void Set();
signals:
    void Saved();
public:
    WaveSettings(QWidget* parent = nullptr);
    ~WaveSettings();
};


#endif // WAVESETTINGS_H
