#include "include/pages/mainwindow.h"
#include "include/pages/MainPage.h"
#include "include/pages/TestPage.h"
#include "include/TestingSys/TestingSystem.h"
#include "include/pages/WaveModelSettingPage.h"
#include "include/pages/InterferenceVisualPage.h"
#include "include/Visualisation/InterferenceWidget.h"
#include <QDebug>
#include "include/Graphic/InterferenceGraphic.h"
#include "include/pages/GraphicPage.h"
#include "include/Graphic/IntencityGraphic.h"
#include "include/pages/DiffractionVisualPage.h"
#include "include/Visualisation/DiffractionWidget.h"
#include "include/Wave/DiffWaveModel.h"
#include "include/pages/DiffModelPage.h"
#include "include/StudyRepo/LearnPage.h"
#include "include/Graphic/DiffractionGraphic.h"


void MainWindow::ShowInterference()
{

    InterVisualWid->setWaves(InterSettings->GetWave1(),InterSettings->GetWave2());
    mainpage->hide();
    InterSettings->hide();
    InterVisualPage->show();
    this->resize(1000,1000);
}
void MainWindow::ShowDiffraction()
{

    DiffVisualWid->setWave(DiffSettings->GetWave());
    DiffVisualWid->setGapLegth(1);
    mainpage->hide();
    DiffSettings->hide();
    DiffVisualPage->show();
    this->resize(1000,1000);
}

MainWindow::MainWindow(QWidget* parent): QMainWindow(parent){
    Wave wave1 = Wave(100,10,0), wave2 = Wave(100,10,0);


    study = new StudyPage();


    diffModel = new DiffractionModel();
    DiffSettings = new DiffModelPage(diffModel);

    DiffVisualWid = new difractionwidget(nullptr);
    DiffVisualWid->setWave(wave1);
    DiffVisualPage = new DiffractionPage(DiffVisualWid);

    InterVisualWid = new InterferenceWidget();

    InterVisualWid->setWaves(wave1,wave2);
    InterVisualPage = new InterferencePage(InterVisualWid);

    diffWidget = new DiffractionGraphic();
    diffWidget->DrawWaves(wave1);
    intenceWidget = new IntencityGraphic();
    intenceWidget->DrawWaves(wave1,wave2);
    graphicWidget = new WaveGraphic();
    graphicWidget->DrawWaves(wave1,wave2);
    graphic = new GraphicPage(graphicWidget);

    CentralWidget = new QWidget();
    mainpage = new MainPage(CentralWidget);
    mainLayout = new QVBoxLayout(nullptr);
    CentralWidget->setLayout(mainLayout);
    mainLayout->addWidget(mainpage);
    mainLayout->addWidget(InterVisualPage);
    mainLayout->addWidget(DiffVisualPage);
    mainLayout->addWidget(study);
    DiffVisualPage->hide();
    InterVisualPage->hide();
    study->hide();
    setCentralWidget(CentralWidget);

    testingSys = new TestingSystem("Тест по курсу волновая оптика","test.txt");
    TestPage = new testpage(testingSys);

    InterSettings = new WaveSettings();

    connect(mainpage,&MainPage::Learn,this,[this](){
        mainpage->hide();
        study->show();
    });
    connect(study,&StudyPage::EX,this,[this](){
        study->hide();
        mainpage->show();
        resize(600,300);
    });
    connect(InterVisualPage,&InterferencePage::CLOSED,this,[this](){
        InterVisualPage->hide();
        mainpage->show();
        this->resize(600,300);
    });
    connect(InterVisualPage,&InterferencePage::GRAPHIC, this, [this](){
        graphicWidget->DrawWaves(InterSettings->GetWave1(),InterSettings->GetWave2());
        graphic->SetGraphic(graphicWidget);
        graphic->show();
    });
    connect(InterVisualPage,&InterferencePage::INTENCE, this, [this](){
        intenceWidget->DrawWaves(InterSettings->GetWave1(),InterSettings->GetWave2());
        graphic->SetGraphic(intenceWidget);
        graphic->show();
    });
    connect(DiffVisualPage,&DiffractionPage::EX,this,[this](){
        DiffVisualPage->hide();
        mainpage->show();
        this->resize(600,300);
    });
    connect(mainpage,&MainPage::Diff,DiffSettings,&DiffModelPage::show);
    connect(DiffSettings,&DiffModelPage::Saved,this,&MainWindow::ShowDiffraction);
    connect(InterSettings,&WaveSettings::Saved, this, &MainWindow::ShowInterference);
    connect(mainpage,&MainPage::Test,TestPage,&testpage::show);
    connect(mainpage,&MainPage::Int,InterSettings,&WaveSettings::show);
    connect(mainpage,&MainPage::Exit,this,&MainWindow::close);
    connect(DiffVisualPage,&DiffractionPage::Graph,this,[this](){
        diffWidget->DrawWaves(DiffSettings->GetWave());
        graphic->SetGraphic(diffWidget);
        graphic->show();
    });
}

MainWindow::~MainWindow(){

}
