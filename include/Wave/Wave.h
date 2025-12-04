#ifndef WAVE_H
#define WAVE_H
#define wave_speed 300


class Wave{
private:
    double speed;
    double frequency;
    double wave_length;
    double phase;
    double amplitude;
    double k;
    double angle_speed;
    double period;

public:
    Wave();
    Wave(double f, double a, double phase);
    double GetK() const;
    double GetSpeed() const;
    double GetFrequency() const;
    double GetPhase() const;
    double GetMaxAmplitude() const;
    double GetWaveLength() const;
    double GetAngleSpeed() const;
    double GetPeriod() const;
    double GetAmplitude(double x, double t) const;
    double GetIntencity(double x, double t) const;

};



#endif // WAVE_H;
