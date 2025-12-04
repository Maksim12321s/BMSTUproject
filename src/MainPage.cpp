#include "include/pages/MainPage.h"

MainPage::MainPage(QWidget* parent):QWidget(parent){
    main = new QVBoxLayout(this);
    // main->addSpacing(50);
    // this->setLayout(main);

    title = new QLabel("ФИЗИКА: ВОЛНОВАЯ ОПТИКА",this);
    title->setAlignment(Qt::AlignCenter);
    inter = new QPushButton("интерференция", this);
    diff = new QPushButton("дифракция",this);
    exit = new QPushButton("выйти", this);
    test = new QPushButton("пройти тестирование",this);
    learn = new QPushButton("изучить материалы", this);
    main->addWidget(title);
    main->addSpacing(200);
    main->addWidget(inter);
    main->addWidget(diff);
    main->addWidget(test);
    main->addWidget(learn);
    main->addWidget(exit);
    // main->addStretch();

    main->setAlignment(Qt::AlignCenter);

    this->setStyleSheet(
        "QWidget {"
        "   background-color: #2b2b2b;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "   color: #e0e0e0;"
        "   font-size: 24px;"
        "   font-weight: bold;"
        "   background: transparent;"
        "   padding-bottom: 20px;"
        "}"
        "QPushButton {"
        "   background-color: #4a4a4a;"
        "   color: #ffffff;"
        "   border: 1px solid #606060;"
        "   border-radius: 6px;"
        "   padding: 14px;"
        "   font-size: 16px;"
        "   min-width: 250px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #5a5a5a;"
        "   border-color: #808080;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #353535;"
        "}"
        );

    connect(test,&QPushButton::clicked,this,&MainPage::Test);
    connect(learn,&QPushButton::clicked,this,&MainPage::Learn);
    connect(diff,&QPushButton::clicked,this,&MainPage::Diff);
    connect(inter,&QPushButton::clicked,this,&MainPage::Int);
    connect(exit,&QPushButton::clicked,this,&MainPage::Exit);
}
