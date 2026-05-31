#pragma once
#include <atomic>
#include <JuceHeader.h>

template <typename T, int N>
class LockFreeQueue
{
public:
    LockFreeQueue() : fifo (N) {}
    
    bool enqueue (const T& item)
    {
        int start, size;
        fifo.prepareToWrite (1, start, size);
        if (size == 0) return false;
        buffer[start] = item;
        fifo.finishWrite (1);
        return true;
    }
    
    bool dequeue (T& out)
    {
        int start, size;
        fifo.prepareToRead (1, start, size);
        if (size == 0) return false;
        out = buffer[start];
        fifo.finishRead (1);
        return true;
    }
    
private:
    juce::AbstractFifo fifo;
    T buffer[N];
};
