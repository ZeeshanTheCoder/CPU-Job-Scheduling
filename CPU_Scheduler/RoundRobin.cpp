#include "RoundRobin.h"
#include <iostream>
#include <queue>
#include <vector>
#include <iomanip>

using namespace std;

RoundRobin::RoundRobin(int q)
{
    quantum = q;
}

void RoundRobin::schedule(vector<Process> processes)
{
    int n = processes.size();

    vector<int> remainingTime(n);
    vector<int> waitingTime(n, 0);
    vector<int> turnaroundTime(n, 0);

    queue<int> q;

    for (int i = 0; i < n; i++)
    {
        remainingTime[i] = processes[i].burstTime;
        q.push(i);
    }

    int currentTime = 0;

    cout << "\n===== Round Robin Scheduling =====\n";

    cout << "\nExecution Order:\n";

    while (!q.empty())
    {
        int i = q.front();
        q.pop();

        cout << "P" << processes[i].pid << " ";

        if (remainingTime[i] > quantum)
        {
            currentTime += quantum;
            remainingTime[i] -= quantum;
            q.push(i);
        }
        else
        {
            currentTime += remainingTime[i];

            turnaroundTime[i] = currentTime;

            waitingTime[i] =
                turnaroundTime[i]
                - processes[i].burstTime;

            remainingTime[i] = 0;
        }
    }

    cout << "\n\n";

    double totalWaiting = 0;
    double totalTurnaround = 0;

    cout << left
        << setw(10) << "PID"
        << setw(15) << "Waiting"
        << setw(15) << "Turnaround"
        << endl;

    for (int i = 0; i < n; i++)
    {
        totalWaiting += waitingTime[i];
        totalTurnaround += turnaroundTime[i];

        cout << setw(10)
            << processes[i].pid
            << setw(15)
            << waitingTime[i]
            << setw(15)
            << turnaroundTime[i]
            << endl;
    }

    cout << "\nAverage Waiting Time: "
        << totalWaiting / n;

    cout << "\nAverage Turnaround Time: "
        << totalTurnaround / n;

    cout << endl;
}