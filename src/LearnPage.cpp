#include "include/StudyRepo/LearnPage.h"
#include "include/StudyRepo/DiffStudyPage.h"
#include "include/StudyRepo/InterStudyPage.h"
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QLabel>

StudyPage::StudyPage(QWidget* parent):QWidget(parent) {
    main = new QVBoxLayout(this);
    menu = new QWidget();
    menuLay = new QVBoxLayout(menu);
    scrollInter = new QScrollArea();
    scrollInter->setWidgetResizable(true);
    scrollInter->setFrameShape(QFrame::NoFrame);
    scrollDiff = new QScrollArea();
    scrollDiff->setWidgetResizable(true);
    scrollDiff->setFrameShape(QFrame::NoFrame);

    diffPage = new DiffStudyPage();
    interPage = new InterLearnPage();
    title = new QLabel();

    inter = new QPushButton("интерференция");
    diff = new QPushButton("дифракция");
    back = new QPushButton("назад");
    exit = new QPushButton("закрыть");

    menuLay->addWidget(title);
    menuLay->addWidget(inter);
    menuLay->addWidget(diff);

    main->addWidget(menu);
    main->addWidget(scrollInter);
    main->addWidget(scrollDiff);
    main->addWidget(back);
    main->addWidget(exit);
    back->hide();
    scrollInter->hide();
    scrollDiff->hide();
    scrollInter->setWidget(interPage);
    scrollDiff->setWidget(diffPage);
    connect(back,&QPushButton::clicked,this,[this](){
        this->scrollInter->hide();
        this->scrollDiff->hide();
        back->hide();
        menu->show();

    });
    connect(inter,&QPushButton::clicked,this,[this](){
        menu->hide();
        scrollDiff->hide();
        scrollInter->show();

        back->show();

    });
    connect(diff,&QPushButton::clicked,this,[this](){
        scrollInter->hide();
        menu->hide();
        scrollDiff->show();
        back->show();
    });
    connect(exit,&QPushButton::clicked,this,&StudyPage::EX);
}

StudyPage::~StudyPage()
{

}
