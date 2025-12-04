#include "include/TestingSys/TestingSystem.h"
#include <QFile>
#include <ctime>
#include <cstdlib>
#include <QDebug>
#include <random>
void TestingSystem::Reshuffle()
{
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(TestDB.begin(), TestDB.end(), g);
}

TestingSystem::TestingSystem() {
    OpenTests(Default_save);
    pathFile = Default_save;
}

TestingSystem::TestingSystem(QString title, QString path):Title(title)
{
    OpenTests(path);
    pathFile = path;
}

QString TestingSystem::GetTitle() const
{
    return Title;
}

void TestingSystem::OpenTests(QString path)
{
    Clear();
    QFile file(path);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&file);
        while(!in.atEnd()){
            QStringList list = in.readLine().split("*$*");
            if(list[0] == "q"){
                QStringList test = list[1].split("$$");
                QString question = test[0];
                QString RightAnswer = test[1];
                TestDB.push_back(new Question(question,RightAnswer));
            }else if(list[0] == "t"){
                QStringList test = list[1].split("$$");
                QString question = test[0];
                QString RightAns = test[1];
                QStringList answers = test[2].split("&#&");
                TestDB.push_back(new Test(question,RightAns,answers.toVector()));
            }
        }
    }
}

void TestingSystem::AddTest(Question* test)
{
    TestDB.push_back(test);
}

void TestingSystem::Clear()
{
    TestDB.clear();
}

void TestingSystem::SaveTests(QString path)
{
    QFile file(path);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);
        for(unsigned int i = 0; i < TestDB.size(); i++){
            TestDB[i]->WriteToFile(out);
        }
    }

}

QVector<TestInterface*> TestingSystem::GetTests(){

    Reshuffle();
    QVector<TestInterface*> tests;
    for(unsigned int i = 0; i < TestDB.size(); i++){
        tests.push_back(TestDB[i]->Copy());
    }
    return tests;
}

int TestingSystem::GetQuestionNumber() const
{
    return TestDB.size();
}



TestingSystem::~TestingSystem()
{
    SaveTests(pathFile);
}



