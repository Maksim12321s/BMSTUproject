#include "include/pages/InterferenceVisualPage.h"


void InterferencePage::SetDistance()
{
    picture->setSourceDistance(distSlider->sliderPosition());
}

void InterferencePage::SetLabel()
{
    distVal->setText(QString::number(distSlider->sliderPosition())+ " px");
}

void InterferencePage::BlockButton()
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

InterferencePage::InterferencePage(InterferenceWidget* pic,QWidget* parent) : QWidget(parent),picture(pic){
    setMaximumSize(1000,1000);
    close = new QPushButton("Закрыть");
    graph = new QPushButton("Показать график волн");
    intence = new QPushButton("Показать график интенсивностей");

    main = new QHBoxLayout(this);
    tools = new QVBoxLayout();
    main->addWidget(picture);

    stop = new QPushButton("stop timer",this);
    start = new QPushButton("start timer",this);
    distSlider = new QSlider(Qt::Orientation::Horizontal,this);
    distSlider->setFixedWidth(200);
    distSlider->setTickInterval(20);
    distSlider->setMinimum(20);
    distSlider->setMaximum(300);
    distance = new QLabel("Расстояние между источниками",this);
    distVal = new QLabel(QString::number(distSlider->sliderPosition()) + " px",this);
    tools->addWidget(distance);
    tools->addWidget(distSlider);
    tools->addWidget(distVal);
    tools->addWidget(start);
    tools->addWidget(stop);
    tools->addWidget(graph);
    tools->addWidget(intence);
    tools->addWidget(close);
    tools->addStretch();

    connect(graph,&QPushButton::clicked,this,&InterferencePage::GRAPHIC);
    connect(intence,&QPushButton::clicked,this,&InterferencePage::INTENCE);
    connect(close,&QPushButton::clicked,this,&InterferencePage::CLOSED);
    connect(stop,&QPushButton::clicked,picture,&InterferenceWidget::stopTimer);
    connect(start,&QPushButton::clicked,picture,&InterferenceWidget::startTimer);
    connect(stop,&QPushButton::clicked,this,&InterferencePage::BlockButton);
    connect(start,&QPushButton::clicked,this,&InterferencePage::BlockButton);
    connect(distSlider,&QSlider::sliderMoved,this,&InterferencePage::SetLabel);
    connect(distSlider,&QSlider::sliderReleased,this,&InterferencePage::SetDistance);
    start->setEnabled(false);

    main->addLayout(tools);
}

InterferencePage::~InterferencePage()
{

}



