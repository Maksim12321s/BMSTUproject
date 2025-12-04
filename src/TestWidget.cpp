#include "include/TestingSys/TestWidget.h"

void TestWidget::MakeAnsw()
{
    for(unsigned int i = 0; i < testsArr.size(); i++){
        if(testsArr[i]->isChecked()){
            if(test.GetCorrectAns() == testsArr[i]->text()){
                ok = true;
                AnswState = States::answered;
                return;
            }
        }
    }
    ok = false;
    AnswState = States::answered;
}

TestWidget::TestWidget(const Test &t, QWidget *parent):TestWidgetInterface(parent),test(t)
{
    main = new QVBoxLayout(this);
    q = new QLabel(t.GetQuestion(),this);
    main->addWidget(q);
    QVector<QString> answers = test.GetAnswers();
    for(unsigned int i = 0; i < answers.size(); i++){
        QCheckBox* box = new QCheckBox(answers[i],this);
        testsArr.push_back(box);
        connect(box,&QCheckBox::clicked,this,&TestWidget::setAnsw);
        main->addWidget(box);
    }
    main->addStretch();
    this->setStyleSheet(
        "QWidget {"
        "   background-color: #2b2b2b;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "   color: #e0e0e0;"
        "   font-size: 20px;"
        "   font-weight: bold;"
        "   background: transparent;"
        "   padding: 10px 0px 20px 0px;"
        "}"

        "QCheckBox {"
        "   color: #d0d0d0;"
        "   font-size: 16px;"
        "   padding: 8px;"
        "   spacing: 10px;"
        "   background: transparent;"
        "}"
        "QCheckBox:hover {"
        "   background-color: #3a3a3a;"
        "   border-radius: 5px;"
        "}"
        "QCheckBox::indicator {"
        "   width: 20px;"
        "   height: 20px;"
        "   border: 1px solid #606060;"
        "   border-radius: 4px;"
        "   background-color: #2b2b2b;"
        "}"
        "QCheckBox::indicator:checked {"
        "   background-color: #808080;"
        "   border: 1px solid #a0a0a0;"
        "}"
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
}

TestWidget::~TestWidget()
{
    for(unsigned int i = 0; i < testsArr.size(); i++){
        delete testsArr[i];
    }
}

void TestWidget::ClearAll(){
    for(unsigned int i = 0; i < testsArr.size(); i++){
        testsArr[i]->setCheckState(Qt::Unchecked);
    }
}

void TestWidget::setAnsw()
{
    QObject* obj = sender();
    QCheckBox* box = reinterpret_cast<QCheckBox*>(obj);
    if(box == nullptr) return;
    ClearAll();
    box->setCheckState(Qt::Checked);
}

void TestWidget::Reset()
{
    ClearAll();
    AnswState = States::none;
    ok = false;
}
