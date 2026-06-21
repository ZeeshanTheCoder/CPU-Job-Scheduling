#include "FCFS.h"
#include <iostream>
#include <queue>
#include <iomanip>

using namespace std;

void FCFS::schedule(vector<Process> processes)
{
    queue<Process> q;

    for (Process p : processes)
    {
        q.push(p);
    }

    int currentTime = 0;
    double totalWaiting = 0;
    double totalTurnaround = 0;

    cout << "\n===== FCFS Scheduling =====\n";

    cout << "\nGantt Chart:\n|";

    queue<Process> temp = q;

    while (!temp.empty())
    {
        cout << " P" << temp.front().pid << " |";
        temp.pop();
    }

    cout << "\n0";

    temp = q;

    while (!temp.empty())
    {
        currentTime += temp.front().burstTime;
        cout << setw(6) << currentTime;
        temp.pop();
    }

    cout << "\n\n";

    currentTime = 0;

    cout << left
        << setw(10) << "PID"
        << setw(15) << "Waiting"
        << setw(15) << "Turnaround"
        << endl;

    while (!q.empty())
    {
        Process p = q.front();
        q.pop();

        int waitingTime = currentTime;
        int turnaroundTime = waitingTime + p.burstTime;

        totalWaiting += waitingTime;
        totalTurnaround += turnaroundTime;

        cout << setw(10) << p.pid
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