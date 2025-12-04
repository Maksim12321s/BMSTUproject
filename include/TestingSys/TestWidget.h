#ifndef TESTWIDGET_H
#define TESTWIDGET_H
#include "include/TestingSys/test.h"
#include "include/TestingSys/TestWidgetInterface.h"
#include <QVector>
#include <QWidget>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>


class TestWidget : public TestWidgetInterface{
    Q_OBJECT
    QVector<QCheckBox*> testsArr;
    QLabel* q;
    QVBoxLayout* main;
    const Test test;
    void ClearAll();
private slots:
    void setAnsw();
public slots:
    void Reset() override;
    void MakeAnsw() override;
public:
    TestWidget(const Test& test, QWidget* parent = nullptr);
    ~TestWidget() override;
};
#endif
