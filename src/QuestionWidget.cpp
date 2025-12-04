#include "include/TestingSys/QuestionWidget.h"

void QuestionWidget::Reset()
{
    Answedit->clear();
    AnswState = States::none;
    ok = false;
}


void QuestionWidget::MakeAnsw()
{
    qDebug() << Answedit->text();
    if(Answedit->text() == "") return;
    AnswState = States::answered;

    if(test.GetCorrectAns() == Answedit->text()){
        ok = true;
        return;
    }
    ok = false;
}

QuestionWidget::QuestionWidget(const Question & q, QWidget *parent):TestWidgetInterface(parent),test(q)
{
    main = new QVBoxLayout(this);
    questionLabel = new QLabel(test.GetQuestion(),this);
    Answedit = new QLineEdit(this);
    main->addWidget(questionLabel);
    main->addWidget(Answedit);
    main->addStretch();
    // main->setSpacing(20);
    // resize(50,50);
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
        "   padding: 10px;"
        "}"
        "QLineEdit {"
        "   background-color: #3a3a3a;"
        "   color: #ffffff;"
        "   border: 1px solid #606060;"
        "   border-radius: 4px;"
        "   padding: 8px;"
        "   font-size: 16px;"
        "   margin-bottom: 20px;"
        "}"
        "QLineEdit:focus {"
        "   border: 1px solid #a0a0a0;"
        "}"
        );
}

QuestionWidget::~QuestionWidget()
{
    delete main;
    delete questionLabel;
    delete Answedit;
}
