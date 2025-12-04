#ifndef TEST_H
#define TEST_H
#include "include/TestingSys/TestInterface.h"
#include <QVector>


class Test: public TestInterface
{
protected:
    QVector<QString> answers;
public:
    void WriteToFile(QTextStream& out) const override;
    TestInterface* Copy() const override;

    QString GetQuestion() const {return question;};
    QString GetCorrectAns() const {return RightAnswer;};
    QVector<QString> GetAnswers() const {return answers;};
    Test(QString q,QString correctAns, QVector<QString> AnsList);
    ~Test();
};


class Question: public TestInterface{

public:
    QString GetQuestion() const {return question;};
    QString GetCorrectAns() const {return RightAnswer;};
    void WriteToFile(QTextStream& out) const override;
    TestInterface* Copy() const override;
    Question(QString q,QString correctAns);
    ~Question();

};

#endif // TEST_H
