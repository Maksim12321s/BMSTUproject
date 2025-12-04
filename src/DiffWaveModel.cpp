#include "include/Wave/DiffWaveModel.h"
#include "include/Wave/Wave.h"
#include <QFile>
#include <QTextStream>

DiffractionModel::DiffractionModel(){
    wave = nullptr;
}
void DiffractionModel::SetWave(const Wave& w){
    if(wave == nullptr){
        wave = new Wave(w);
        return;
    }
    *wave = w;
}
Wave DiffractionModel::GetWave() const{
    if(wave == nullptr) return Wave();
    return *wave;
}
void DiffractionModel::SaveToFile(QString path){
    if(wave == nullptr) return;
    QFile file(path);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);
        out << wave->GetMaxAmplitude() << ';' << wave->GetFrequency() << ';'<<wave->GetPhase()<< "\n";
        file.close();
    }
}

void DiffractionModel::OpenFromFile(QString path){
    QFile file(path);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&file);
        QStringList w1 = in.readLine().split(';');
        double A1 = w1[0].toDouble();
        double F1 = w1[1].toDouble();
        double P1 = w1[2].toDouble();
        wave = new Wave(F1,A1,P1);
        file.close();
    }
}
