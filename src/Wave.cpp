#include "include/Wave/Wave.h"
#include <cmath>

Wave::Wave(){

}

Wave::Wave(double f, double a, double p):frequency(f),phase(p),amplitude(a)
{
    angle_speed = 2* M_PI * frequency;
    period = 1/frequency;
    speed = wave_speed;
    wave_length = period*speed;
    k = 2*M_PI/wave_length;


}

double Wave::GetK() const
{
    return k;
}

double Wave::GetSpeed() const
{
    return speed;
}

double Wave::GetFrequency() const
{
    return frequency;
}

double Wave::GetPhase() const
{
    return phase;
}

double Wave::GetMaxAmplitude() const
{
    return amplitude;
}

double Wave::GetWaveLength() const
{
    return wave_length;
}

double Wave::GetAngleSpeed() const
{
    return angle_speed;
}

double Wave::GetPeriod() const
{
    return period;
}

double Wave::GetAmplitude(double x, double t) const
{
    return amplitude*cos(k*x - angle_speed*t + phase);
}

double Wave::GetIntencity(double x, double t) const
{
    return GetAmplitude(x,t)*GetAmplitude(x,t);
}
