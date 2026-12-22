#pragma once

template<typename T>
void Swap(T& IN_rValueA, T& IN_rValueB)
{
    T rTemp = IN_rValueA;

    IN_rValueA = IN_rValueB;
    IN_rValueB = rTemp;
};
