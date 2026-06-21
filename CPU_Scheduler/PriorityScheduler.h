#ifndef PRIORITYSCHEDULER_H
#define PRIORITYSCHEDULER_H

#include "Scheduler.h"

class PriorityScheduler : public Scheduler
{
public:
    void schedule(std::vector<Process> processes) override;
};

#endif#pragma once
