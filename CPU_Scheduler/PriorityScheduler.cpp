#include "PriorityScheduler.h"
#include <iostream>
#include <queue>
#include <iomanip>

using namespace std;

struct ComparePriority
{
    bool operator()(Process a, Process b)
    {
        return a.priority > b.priority;
    }
};

void PriorityScheduler::schedule(vector<Process> processes)
{
    priority_queue<
        Process,
        vector<Process>,
        ComparePriority
    > pq;

    for (Process p : processes)
    {
        pq.push(p);
    }

    int currentTime = 0;
    double totalWaiting = 0;
    double totalTurnaround = 0;

    cout << "\n===== Priority Scheduling =====\n";

    priority_queue<
        Process,
        vector<Process>,
        ComparePriority
    > temp = pq;

    cout << "\nGantt Chart:\n|";

    while (!temp.empty())
    {
        cout << " P" << temp.top().pid << " |";
        temp.pop();
    }

    cout << "\n0";

    temp = pq;

    while (!temp.empty())
    {
        currentTime += temp.top().burstTime;
        cout << setw(6) << currentTime;
        temp.pop();
    }

    cout << "\n\n";

    currentTime = 0;

    cout << left
        << setw(10) << "PID"
        << setw(15) << "Priority"
        << setw(15) << "Waiting"
        << setw(15) << "Turnaround"
        << endl;

    while (!pq.empty())
    {
        Process p = pq.top();
        pq.pop();

        int waitingTime = currentTime;
        int turnaroundTime = waitingTime + p.burstTime;

        totalWaiting += waitingTime;
        totalTurnaround += turnaroundTime;

        cout << setw(10) << p.pid
            << setw(15) << p.priority
            << setw(15) << waitingTime
            << setw(15) << turnaroundTime
            << endl;

        currentTime += p.burstTime;
    }

    cout << "\nAverage Waiting Time: "
        << totalWaiting / processes.size();

    cout << "\nAverage Turnaround Time: "
        << totalTurnaround / processes.size();

    cout << endl;
}