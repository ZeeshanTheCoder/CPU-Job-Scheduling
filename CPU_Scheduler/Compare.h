#ifndef COMPARE_H
#define COMPARE_H

#include <vector>
#include "Process.h"

class Compare
{
public:
    void compareAlgorithms(
        std::vector<Process> processes,
        int quantum
    );
};

#endif