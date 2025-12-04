#ifndef DIFFWAVEMODEL_H
#define DIFFWAVEMODEL_H
#include <QString>
class Wave;

class DiffractionModel{
    Wave* wave;
    const QString defaultPath = "DiffModel.txt";
public:
    DiffractionModel();
    void SetWave(const Wave&);
    Wave GetWave() const;
    void SaveToFile(QString path);
    void OpenFromFile(QString path);
};

#endif
