#ifndef MAINPAGE_H
#define MAINPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>


class MainPage: public QWidget{
    Q_OBJECT
    QPushButton* exit;
    QPushButton* diff;
    QPushButton* inter;
    QPushButton* test;
    QPushButton* learn;
    QVBoxLayout* main;
    QLabel* title;


public:
    MainPage(QWidget* parent = nullptr);
signals:
    void Diff();
    void Int();
    void Learn();
    void Test();
    void Exit();
};

#endif
