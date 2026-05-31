#include "ThreadUtilities.h"
#if JUCE_WINDOWS
#include <windows.h>
#endif

void ThreadUtilities::setRealtimePriority()
{
#if JUCE_WINDOWS
    SetThreadPriority (GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    timeBeginPeriod (1);
#endif
}
