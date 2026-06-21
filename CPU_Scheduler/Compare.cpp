#include "Compare.h"
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>

using namespace std;

void Compare::compareAlgorithms(
    vector<Process> processes,
    int quantum)
{
    int n = processes.size();

    double fcfsAvg = 0;
    double priorityAvg = 0;
    double rrAvg = 0;

    // ===================
    // FCFS
    // ===================

    int currentTime = 0;

    for (Process p : processes)
    {
        fcfsAvg += currentTime;
        currentTime += p.burstTime;
    }

    fcfsAvg /= n;

    // ===================
    // Priority Scheduling
    // ===================

    vector<Process> priorityList = processes;

    sort(
        priorityList.begin(),
        priorityList.end(),
        [](Process a, Process b)
        {
            return a.priority < b.priority;
        });

    currentTime = 0;

    for (Process p : priorityList)
    {
        priorityAvg += currentTime;
        currentTime += p.burstTime;
    }

    priorityAvg /= n;

    // ===================
    // Round Robin
    // ===================

    vector<int> remaining(n);
    vector<int> waiting(n, 0);
    vector<int> turnaround(n, 0);

    queue<int> q;

    for (int i = 0; i < n; i++)
    {
        remaining[i] = processes[i].burstTime;
        q.push(i);
    }

    currentTime = 0;

    while (!q.empty())
    {
        int i = q.front();
        q.pop();

        if (remaining[i] > quantum)
        {
            currentTime += quantum;
            remaining[i] -= quantum;
            q.push(i);
        }
        else
        {
            currentTime += remaining[i];

            turnaround[i] = currentTime;

            waiting[i] =
                turnaround[i]
                - processes[i].burstTime;

            remaining[i] = 0;
        }
    }

    for (int w : waiting)
    {
        rrAvg += w;
    }

    rrAvg /= n;

    cout << "\n===================================";
    cout << "\n      ALGORITHM COMPARISON";
    cout << "\n===================================\n\n";

    cout << left
        << setw(20) << "Algorithm"
        << setw(20) << "Avg Waiting Time"
        << endl;

    cout << setw(20) << "FCFS"
        << setw(20) << fcfsAvg
        << endl;

    cout << setw(20) << "Priority"
        << setw(20) << priorityAvg
        << endl;

    cout << setw(20) << "Round Robin"
        << setw(20) << rrAvg
        << endl;

    double best =
        min(fcfsAvg,
            min(priorityAvg, rrAvg));

    cout << "\nBest Algorithm: ";

    if (best == fcfsAvg)
        cout << "FCFS";
    else if (best == priorityAvg)
        cout << "Priority Scheduling";
    else
        cout << "Round Robin";

    cout << endl;
}