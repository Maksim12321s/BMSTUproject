#include "include/pages/TestPage.h"
#include "include/TestingSys/TestWidget.h"
#include "include/TestingSys/QuestionWidget.h"
#include <QVector>

void testpage::GenerateTest()
{
    QVector<TestInterface*> tests = sys->GetTests();
    for(unsigned int i = 0; i < tests.size(); i++){
        Question* q = dynamic_cast<Question*>(tests[i]);
        Test* t = dynamic_cast<Test*>(tests[i]);
        if(q != nullptr){
            AllPages->addWidget(new QuestionWidget(*q,AllPages));
        }else if(t != nullptr){
            AllPages->addWidget(new TestWidget(*t,AllPages));
        }
        delete tests[i];
    }
}

void testpage::MakeResults()
{
    rightAns->setText(QString("correct ans: ") + QString::number(correct));
    wrongAns->setText(QString("incorrect ans: ") + QString::number(incorrect));
    ratioBar->setRange(0, correct + incorrect);
    ratioBar->setValue(correct);
}

void testpage::NextPage()
{
    QWidget* obj = AllPages->currentWidget();
    TestWidgetInterface* question = dynamic_cast<TestWidgetInterface*>(obj);
    if(question != nullptr){
        question->MakeAnsw();
        correct += question->AnswStatus();
        incorrect += !question->AnswStatus();
    }
    if(pageNum == sys->GetQuestionNumber() - 1){
        MakeResults();
        questionPage->hide();
        lastPage->show();

    }
    AllPages->setCurrentIndex(++pageNum);


}


void testpage::StartTest()
{
    GenerateTest();
    firstPage->hide();
    AllPages->setCurrentIndex(pageNum);
    questionPage->show();
}

void testpage::ResetTest()
{
    pageNum = 0;
    lastPage->hide();
    firstPage->show();
    correct = 0;
    incorrect = 0;
}

testpage::testpage(TestingSystem* testsys,QWidget* parent):QWidget(parent),sys(testsys) {
    main = new QVBoxLayout(this);
    next = new QPushButton("next");
    exit = new QPushButton("exit");

    //First Page
    firstPage = new QWidget(this);
    firstLay = new QVBoxLayout(firstPage);
    title = new QLabel("Тест по теме: "+sys->GetTitle(),firstPage);
    info = new QLabel("В тесте будет "+QString::number(sys->GetQuestionNumber()) + QString(" вопроса"),firstPage);
    start = new QPushButton("start",firstPage);
    firstLay->addWidget(title);
    firstLay->addWidget(info);
    firstLay->addWidget(start);

    firstLay->setSpacing(30);
    firstLay->setContentsMargins(50, 50, 50, 50);
    firstLay->setAlignment(Qt::AlignCenter);



    title->setAlignment(Qt::AlignCenter);
    info->setAlignment(Qt::AlignCenter);


    title->setWordWrap(true);

    firstLay->insertStretch(0, 1);
    firstLay->addStretch(1);

    title->setObjectName("Header");
    info->setObjectName("SubHeader");
    start->setCursor(Qt::PointingHandCursor);

    firstPage->setStyleSheet(
        "QLabel { background: transparent; }"
        "QWidget {"
        "   background-color: #2b2b2b;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel#Header {"
        "   color: #ffffff;"
        "   font-size: 26px;"
        "   font-weight: bold;"
        "   background: transparent;"
        "   padding-bottom: 10px;"
        "}"
        "QLabel#SubHeader {"
        "   color: #a0a0a0;"
        "   font-size: 18px;"
        "   background: transparent;"
        "   margin-bottom: 20px;"
        "}"
        "QPushButton {"
        "   background-color: #4a4a4a;"
        "   color: #ffffff;"
        "   border: 1px solid #606060;"
        "   border-radius: 6px;"
        "   padding: 15px 40px;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   min-width: 200px;"
        "   text-transform: uppercase;"
        "}"
        "QPushButton:hover {"
        "   background-color: #2ecc71;"
        "   border-color: #27ae60;"
        "   color: #ffffff;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #27ae60;"
        "}"
        );

    //paginator
    questionPage = new QWidget(this);
    questionLay = new QVBoxLayout(questionPage);
    AllPages = new QStackedWidget(this);
    panelTool = new QWidget(this);
    panel = new QHBoxLayout(panelTool);
    panel->addWidget(next);
    // panelTool->hide();

    questionLay->addWidget(AllPages);
    questionLay->addWidget(panelTool);
    //Last Page
    lastPage = new QWidget(this);
    lastLay = new QVBoxLayout(lastPage);
    rightAns = new QLabel(lastPage);
    wrongAns = new QLabel(lastPage);
    reset = new QPushButton("Test again?",lastPage);
    lastLay->addWidget(rightAns);
    lastLay->addWidget(wrongAns);
    lastLay->addWidget(reset);

    lastLay->setSpacing(20);
    lastLay->setContentsMargins(50, 50, 50, 50);
    lastLay->setAlignment(Qt::AlignCenter);

    QLabel *titleResults = new QLabel("РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ", lastPage);
    titleResults->setAlignment(Qt::AlignCenter);
    lastLay->insertWidget(0, titleResults);

    ratioBar = new QProgressBar(lastPage);
    ratioBar->setTextVisible(false);
    ratioBar->setFixedHeight(20);

    lastLay->insertWidget(3, ratioBar);

    lastLay->insertStretch(0, 1);
    lastLay->addWidget(exit);
    lastLay->addStretch(1);

    lastPage->setStyleSheet(
        "QWidget {"
        "   background-color: #2b2b2b;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "   color: #e0e0e0;"
        "   font-size: 28px;"
        "   font-weight: bold;"
        "   background: transparent;"
        "   margin-bottom: 20px;"
        "}"

        "QProgressBar {"
        "   border: 2px solid #4a4a4a;"
        "   border-radius: 15px;"
        "   background-color: #e74c3c;"
        "   text-align: center;"
        "}"
        "QProgressBar::chunk {"
        "   background-color: #2ecc71;"
        "   border-radius: 13px;"
        "}"
        "QPushButton {"
        "   background-color: #4a4a4a;"
        "   color: #ffffff;"
        "   border: 1px solid #606060;"
        "   border-radius: 6px;"
        "   padding: 12px;"
        "   font-size: 16px;"
        "   margin-top: 20px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #5a5a5a;"
        "   border-color: #808080;"
        "}"
        );


    pageNum = 0;
    main->addWidget(firstPage);
    main->addWidget(questionPage);
    main->addWidget(lastPage);
    firstPage->show();
    questionPage->hide();
    lastPage->hide();

    correct = 0;
    incorrect = 0;

    this->setStyleSheet(
        "QPushButton {"
        "   background-color: #4a4a4a;"
        "   color: #ffffff;"
        "   border: 1px solid #606060;"
        "   border-radius: 6px;"
        "   padding: 12px;"
        "   font-size: 16px;"
        "   min-width: 200px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #5a5a5a;"
        "   border-color: #808080;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #353535;"
        "}"
        );
    connect(next,&QPushButton::clicked,this,&testpage::NextPage);
    connect(reset,&QPushButton::clicked,this,&testpage::ResetTest);
    connect(start,&QPushButton::clicked,this,&testpage::StartTest);
    connect(exit,&QPushButton::clicked, this,&testpage::hide);
}

testpage::~testpage()
{

}
