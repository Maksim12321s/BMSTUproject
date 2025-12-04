#include "include/pages/WaveModelSettingPage.h"
#include <QDebug>


void WaveSettings::saveFile()
{
    double a1 = A1->text().toDouble();
    double f1 = F1->text().toDouble();
    double p1 = P1->text().toDouble();
    double a2 = A2->text().toDouble();
    double f2 = F2->text().toDouble();
    double p2 = P2->text().toDouble();
    Wave wave1(f1,a1,p1);
    Wave wave2(f2,a2,p2);
    SetWaves(wave1,wave2);
    this->SaveModel("output.txt");
}

void WaveSettings::OpenFile()
{
    WaveModel::OpenModel("output.txt");
    A1->setText(QString::number(wave1->GetMaxAmplitude()));
    A2->setText(QString::number(wave2->GetMaxAmplitude()));
    P1->setText(QString::number(wave1->GetPhase()));
    P2->setText(QString::number(wave2->GetPhase()));
    F1->setText(QString::number(wave1->GetFrequency()));
    F2->setText(QString::number(wave2->GetFrequency()));

}

void WaveSettings::Set()
{

    double a1 = A1->text().toDouble();
    double f1 = F1->text().toDouble();
    double p1 = P1->text().toDouble();
    double a2 = A2->text().toDouble();
    double f2 = F2->text().toDouble();
    double p2 = P2->text().toDouble();
    Wave wave1(f1,a1,p1);
    Wave wave2(f2,a2,p2);
    SetWaves(wave1,wave2);
    emit Saved();
}

WaveSettings::WaveSettings(QWidget* parent)
    :QWidget(parent)
{
    w1 = new QLabel("Волна 1", this);
    w2 = new QLabel("Волна 2", this);
    Ampl1 = new QLabel("Амплитуда(м)", this);
    omega1 = new QLabel("Частота(Гц)", this);
    phase1 = new QLabel("Фаза(рад)", this);
    Ampl2 = new QLabel("Амплитуда(м)", this);
    omega2 = new QLabel("Частота(Гц)", this);
    phase2 = new QLabel("Фаза(рад)", this);

    A1 = new QLineEdit();
    A2 = new QLineEdit();
    F1 = new QLineEdit();
    F2 = new QLineEdit();
    P1 = new QLineEdit();
    P2 = new QLineEdit();

    lay = new QVBoxLayout(this);

    lay0 = new QHBoxLayout();
    lay1 = new QHBoxLayout();
    lay2 = new QHBoxLayout();
    lay3 = new QHBoxLayout();
    lay4 = new QHBoxLayout();
    lay5 = new QHBoxLayout();
    lay6 = new QHBoxLayout();

    lay->addWidget(w1);


    lay0->addWidget(Ampl1);
    lay0->addWidget(A1);
    lay->addLayout(lay0);

    lay1->addWidget(omega1);
    lay1->addWidget(F1);
    lay->addLayout(lay1);

    lay2->addWidget(phase1);
    lay2->addWidget(P1);
    lay->addLayout(lay2);

    lay->addSpacing(20);

    lay->addWidget(w2);


    lay3->addWidget(Ampl2);
    lay3->addWidget(A2);
    lay->addLayout(lay3);

    lay4->addWidget(omega2);
    lay4->addWidget(F2);
    lay->addLayout(lay4);

    lay5->addWidget(phase2);
    lay5->addWidget(P2);
    lay->addLayout(lay5);


    lay->setSpacing(20);

    save = new QPushButton("Продолжить");

    saveToFile = new QPushButton("Сохранить волновую модель");

    OpenFromFile = new QPushButton("Открыть предыдущую модель");


    lay->addWidget(save);
    lay->addWidget(saveToFile);
    lay->addWidget(OpenFromFile);

    lay->setContentsMargins(40, 40, 40, 40);
    lay->setSpacing(15);

    lay->setAlignment(Qt::AlignTop);

    w1->setObjectName("Header");
    w2->setObjectName("Header");
    w1->setAlignment(Qt::AlignCenter);
    w2->setAlignment(Qt::AlignCenter);

    QList<QHBoxLayout*> rows = {lay0, lay1, lay2, lay3, lay4, lay5};
    for(auto row : rows) {
        row->setContentsMargins(0, 5, 0, 5);
    }

    lay->addSpacing(20);

    save->setCursor(Qt::PointingHandCursor);
    save->setObjectName("PrimaryButton");
    this->setStyleSheet(
        "QWidget {"
        "   background-color: #2b2b2b;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "   background: transparent;"
        "   color: #cfcfcf;"
        "   font-size: 16px;"
        "   padding-right: 10px;"
        "}"
        "QLabel#Header {"
        "   color: #ffffff;"
        "   font-size: 22px;"
        "   font-weight: bold;"
        "   padding: 15px 0 10px 0;"
        "   border-bottom: 1px solid #404040;"
        "}"
        "QLineEdit {"
        "   background-color: #3a3a3a;"
        "   color: #ffffff;"
        "   border: 1px solid #555555;"
        "   border-radius: 4px;"
        "   padding: 6px;"
        "   font-size: 16px;"
        "   min-width: 100px;"
        "}"
        "QLineEdit:focus {"
        "   border: 1px solid #0078d4;"
        "   background-color: #404040;"
        "}"
        "QPushButton {"
        "   background-color: #4a4a4a;"
        "   color: #ffffff;"
        "   border: 1px solid #606060;"
        "   border-radius: 6px;"
        "   padding: 12px;"
        "   font-size: 16px;"
        "   margin-top: 5px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #5a5a5a;"
        "   border-color: #808080;"
        "}"
        "QPushButton#PrimaryButton {"
        "   background-color: #2ecc71;"
        "   border: 1px solid #27ae60;"
        "   font-weight: bold;"
        "   margin-top: 20px;"
        "   margin-bottom: 10px;"
        "}"
        "QPushButton#PrimaryButton:hover {"
        "   background-color: #27ae60;"
        "}"
        "QPushButton#PrimaryButton:pressed {"
        "   background-color: #219150;"
        "}"
        );

    connect(saveToFile,&QPushButton::clicked,this,&WaveSettings::saveFile);
    connect(OpenFromFile,&QPushButton::clicked,this,&WaveSettings::OpenFile);
    connect(save, &QPushButton::clicked,this,&WaveSettings::Set);
}

WaveSettings::~WaveSettings()
{

}
