#include "include/pages/DiffractionVisualPage.h"



void DiffractionPage::SetGap()
{
    picture->setGapLegth(distSlider->sliderPosition());
}

void DiffractionPage::SetLabel()
{
    distVal->setText(QString::number(distSlider->sliderPosition())+ " lambda");
}

void DiffractionPage::BlockButton()
{
    QObject* obj = sender();
    QPushButton* but = dynamic_cast<QPushButton*>(obj);
    if(but != nullptr){
        if(but == start){
            start->setEnabled(false);
            stop->setEnabled(true);
        }else{
            start->setEnabled(true);
            stop->setEnabled(false);
        }
    }
}

DiffractionPage::DiffractionPage(difractionwidget* pic,QWidget* parent) : QWidget(parent),picture(pic){
    setMaximumSize(1000,1000);
    exit = new QPushButton("Закрыть");
    main = new QHBoxLayout(this);
    tools = new QVBoxLayout();
    graphic = new QPushButton("показать график");

    main->addWidget(picture);

    stop = new QPushButton("stop timer",this);
    start = new QPushButton("start timer",this);
    distSlider = new QSlider(Qt::Orientation::Horizontal,this);
    distSlider->setFixedWidth(200);
    distSlider->setTickInterval(1);
    distSlider->setMinimum(1);
    distSlider->setMaximum(10);
    distance = new QLabel("Расстояние между источниками",this);
    distVal = new QLabel(QString::number(distSlider->sliderPosition()) + " lambda",this);
    tools->addWidget(distance);
    tools->addWidget(distSlider);
    tools->addWidget(distVal);
    tools->addWidget(start);
    tools->addWidget(stop);
    tools->addWidget(graphic);
    tools->addWidget(exit);
    tools->addStretch();


    connect(stop,&QPushButton::clicked,picture,&difractionwidget::stopTimer);
    connect(start,&QPushButton::clicked,picture,&difractionwidget::startTimer);
    connect(stop,&QPushButton::clicked,this,&DiffractionPage::BlockButton);
    connect(start,&QPushButton::clicked,this,&DiffractionPage::BlockButton);
    connect(distSlider,&QSlider::sliderMoved,this,&DiffractionPage::SetLabel);
    connect(distSlider,&QSlider::sliderReleased,this,&DiffractionPage::SetGap);
    connect(exit,&QPushButton::clicked,this,&DiffractionPage::EX);
    connect(graphic,&QPushButton::clicked, this, &DiffractionPage::Graph);

    start->setEnabled(false);
    main->addLayout(tools);
}

DiffractionPage::~DiffractionPage()
{

}



