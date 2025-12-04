#include "include/TestingSys/test.h"


void Test::WriteToFile(QTextStream &out) const
{
    out << "t*$*" << question << "$$" << RightAnswer << "$$";
    for(unsigned int i = 0; i < answers.size(); i++){
        out << answers[i];
        if(i != answers.size() - 1){
            out << "&#&";
        }
    }
    out << "\n";

}

TestInterface *Test::Copy() const
{
    return new Test(*this);
}

Test::Test(QString q,QString correctAns, QVector<QString> AnsList):answers(AnsList)
{
    this->question = q;
    this->RightAnswer = correctAns;
}

Test::~Test(){

}

void Question::WriteToFile(QTextStream &out) const
{
    out << "q*$*" << question << "$$" << RightAnswer << "\n";
}

TestInterface *Question::Copy() const
{
    return new Question(*this);
}

Question::Question(QString q, QString correctAns)
{
    question = q;
    RightAnswer = correctAns;
}

Question::~Question()
{

}
