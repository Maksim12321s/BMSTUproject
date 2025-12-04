#ifndef TESTPAGE_H
#define TESTPAGE_H
#include "include/TestingSys/TestingSystem.h"
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QProgressBar>


class testpage:public QWidget
{
    Q_OBJECT

    TestingSystem * sys;

    QVBoxLayout* main;
    //Tools
    QHBoxLayout* panel;
    QPushButton* next;

    //paginator :)
    QWidget* questionPage;
    QVBoxLayout* questionLay;
    QStackedWidget* AllPages;


    QWidget* panelTool;
    int pageNum;
    void GenerateTest();
    int correct;
    int incorrect;

    //first page
    QWidget *firstPage;
    QPushButton* start;
    QLabel* info;
    QLabel* title;
    QVBoxLayout* firstLay;


    //last page
    QWidget* lastPage;
    QPushButton* reset;
    QLabel* rightAns;
    QLabel* wrongAns;
    QVBoxLayout* lastLay;


    QPushButton* exit;
    QProgressBar *ratioBar;
    void MakeResults();
private slots:
    void NextPage();
    void StartTest();
    void ResetTest();


public:
    testpage(TestingSystem* ,QWidget* parent = nullptr);
    ~testpage();
};




#endif // TESTPAGE_H
