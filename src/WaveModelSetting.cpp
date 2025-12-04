#include "include/Wave/WaveModelSetting.h"
#include <QFile>
#include <QTextStream>


WaveModel::WaveModel()
{
    wave1 = nullptr;
    wave2 = nullptr;
}
WaveModel::WaveModel(QString path){
    OpenModel(path);
}
void WaveModel::SaveModel(QString path)
{
    if(wave1 == nullptr || wave2 == nullptr) return;
    QFile file(path);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);
        // out << "1:";
        out << wave1->GetMaxAmplitude() << ';' << wave1->GetFrequency() << ';'<<wave1->GetPhase()<< "\n";
        // out << "2:";
        out << wave2->GetMaxAmplitude() << ';' << wave2->GetFrequency() <<';' << wave2->GetPhase() << "\n";
    }

}

void WaveModel::OpenModel(QString path)
{
    QFile file(path);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&file);
        if(wave1 == nullptr){
            wave1 = new Wave;
        }
        if(wave2 == nullptr){
            wave2 = new Wave;
        }
        QStringList w1 = in.readLine().split(';');
        QStringList w2 = in.readLine().split(';');
        double A1 = w1[0].toDouble();
        double F1 = w1[1].toDouble();
        double P1 = w1[2].toDouble();

        double A2 = w2[0].toDouble();
        double F2= w2[1].toDouble();
        double P2 = w2[2].toDouble();
        SetWaves(Wave(F1,A1,P1),Wave(F2,A2,P2));
        file.close();
    }
}

Wave WaveModel::GetWave1()
{
    return *wave1;
}

Wave WaveModel::GetWave2()
{
    return *wave2;
}

void WaveModel::SetWaves(const Wave &w1, const Wave &w2)
{
    if(wave1  != nullptr) delete wave1;
    if(wave2 != nullptr) delete wave2;
    wave1 = new Wave(w1);
    wave2 = new Wave(w2);
}

WaveModel::~WaveModel()
{

}

