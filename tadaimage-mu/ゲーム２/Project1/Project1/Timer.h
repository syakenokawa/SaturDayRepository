#pragma once

class Timer
{
private:
    int startTime;
    int limitTime;
    int knifeStartTime;

public:
    void Initialize(int time, int knifeTime);

    int GetRemainingTime();

    int GetElapsedTime();

    bool IsTimeUp();

    bool CanKnifeAppear();
};