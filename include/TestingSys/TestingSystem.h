#ifndef TESTINGSYSTEM_H
#define TESTINGSYSTEM_H
#include <QString>
#include "include/TestingSys/test.h"
#include <QVector>

class TestingSystem
{
    QVector<TestInterface*> TestDB;
    const QString Default_save = "Tests.txt";
    void Reshuffle();
    QString Title;
    QString pathFile;
public:
    TestingSystem();
    TestingSystem(QString title, QString path);
    QString GetTitle() const;
    void OpenTests(QString path);
    void AddTest(Question*);
    void Clear();
    void SaveTests(QString path);
    QVector<TestInterface*> GetTests();
    int GetQuestionNumber() const;
    ~TestingSystem();
};

#endif
