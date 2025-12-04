#ifndef QUESTIONWIDGET_H
#define QUESTIONWIDGET_H
#include "include/TestingSys/TestWidgetInterface.h"
#include "include/TestingSys/test.h"
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>


class QuestionWidget : public TestWidgetInterface{
    Q_OBJECT
    QLabel* questionLabel;
    QLineEdit* Answedit;
    const Question test;
    QVBoxLayout* main;
public slots:
    void Reset() override;
    void MakeAnsw() override;

public:
    QuestionWidget(const Question&, QWidget* parent = nullptr);

    ~QuestionWidget() override;
};

#endif
