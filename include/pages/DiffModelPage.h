#ifndef DIFFMODELPAGE_H
#define DIFFMODELPAGE_H
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class DiffractionModel;
class Wave;

class DiffModelPage: public QWidget{
    Q_OBJECT

    QLabel* w1;
    QLabel* Ampl1;
    QLabel* omega1;
    QLabel* phase1;



    QLineEdit* A1;
    QLineEdit* F1;
    QLineEdit* P1;


    QVBoxLayout* lay;
    QHBoxLayout* lay0;
    QHBoxLayout* lay1;
    QHBoxLayout* lay2;

    QPushButton* save;
    QPushButton* saveToFile;
    QPushButton* OpenFromFile;
    DiffractionModel* sys;
private slots:
    void SaveFile();
    void Save();
    void OpenFile();
signals:
    void Saved();
public:
    Wave GetWave() const;
    DiffModelPage(DiffractionModel* ,QWidget* parent = nullptr);
};

#endif
