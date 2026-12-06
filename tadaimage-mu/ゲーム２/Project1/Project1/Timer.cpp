#include "DxLib.h"
#include "Timer.h"

void Timer::Initialize(int time, int knifeTime)
{
    startTime = GetNowCount();

    limitTime = time * 1000;

    knifeStartTime = knifeTime * 1000;
}

// 経過時間
int Timer::GetElapsedTime()
{
    return GetNowCount() - startTime;
}

// 残り時間
int Timer::GetRemainingTime()
{
    int remaining = limitTime - GetElapsedTime();

    if (remaining < 0)
    {
        remaining = 0;
    }

    return remaining / 1000;
}

// 1分経過したか
bool Timer::IsTimeUp()
{
    return GetElapsedTime() >= limitTime;
}

// ナイフを出現させる時間になったか
bool Timer::CanKnifeAppear()
{
    return GetElapsedTime() >= knifeStartTime;
}
