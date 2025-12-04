#ifndef TESTINTERFACE_H
#define TESTINTERFACE_H
#include <QString>
#include <QTextStream>

class TestInterface{

protected:
    QString question;
    QString RightAnswer;
public:
    virtual TestInterface* Copy() const = 0;
    virtual void WriteToFile(QTextStream& out) const = 0;
    virtual ~TestInterface() = default;
};

#endif
