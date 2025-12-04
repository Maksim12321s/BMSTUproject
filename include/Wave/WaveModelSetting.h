#ifndef WAVEMODELSETTING_H
#define WAVEMODELSETTING_H

#include "Wave.h"
#include <QString>
class WaveModel
{
protected:
    Wave *wave1;
    Wave *wave2;
public:
    WaveModel(QString path);
    WaveModel();
    void SaveModel(QString path);
    void OpenModel(QString path);
    Wave GetWave1();
    Wave GetWave2();
    void SetWaves(const Wave& w1, const Wave& w2);
    ~WaveModel();
};

#endif // WAVEMODELSETTING_H
