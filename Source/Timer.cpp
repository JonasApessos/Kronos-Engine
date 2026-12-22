#include "Timer.h"

Timer::Timer() {}

Timer::Timer(bool IN_bRunOnce, bool IN_bAutostart) : bRunOnce(IN_bRunOnce), bAutostart(IN_bAutostart)
{
    if(bAutostart)
        iStart = rClock.now();
}




int8 ManagerTimer::Queue(SInfoTimer & IN_rInfoTimer)
{
    IN_rInfoTimer.iHashID = GenerateHash();

    rQueueTimers.push_back(IN_rInfoTimer);
    return 0;
}


void ManagerTimer::ExecQueue()
{
    for (size_t i = 0; i < rQueueTimers.size(); i++)
    {
        if (rQueueTimers[0].pCallback != nullptr)
            rQueueTimers[0].pCallback();
    }
}

uint64 ManagerTimer::GenerateHash()
{
    return 0;
}
