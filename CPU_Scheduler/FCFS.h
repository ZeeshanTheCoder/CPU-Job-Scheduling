#ifndef FCFS_H
#define FCFS_H

#include "Scheduler.h"

class FCFS : public Scheduler
{
public:
    void schedule(std::vector<Process> processes) override;
};

#endif#pragma once
