#include <iostream>
#include <vector>

#include "Process.h"
#include "FCFS.h"
#include "PriorityScheduler.h"
#include "RoundRobin.h"
#include "Compare.h"

using namespace std;

int main()
{
    vector<Process> processes;

    int choice;

    do
    {
        cout << "\n======================================";
        cout << "\n      CPU SCHEDULER SIMULATOR";
        cout << "\n======================================";

        cout << "\n1. Add Process";
        cout << "\n2. Delete Process";
        cout << "\n3. Display Processes";
        cout << "\n4. FCFS Scheduling";
        cout << "\n5. Priority Scheduling";
        cout << "\n6. Round Robin";
        cout << "\n7. Compare All Algorithms";
        cout << "\n8. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            Process p;

            cout << "\nProcess ID: ";
            cin >> p.pid;

            cout << "Burst Time: ";
            cin >> p.burstTime;

            cout << "Priority: ";
            cin >> p.priority;

            p.arrivalTime = 0;

            processes.push_back(p);

            cout << "\nProcess Added Successfully\n";
            break;
        }

        case 2:
        {
            if (processes.empty())
            {
                cout << "\nNo Process Available\n";
                break;
            }

            int pid;
            cout << "\nEnter PID to Delete: ";
            cin >> pid;

            bool found = false;

            for (auto it = processes.begin();
                it != processes.end();
                ++it)
            {
                if (it->pid == pid)
                {
                    processes.erase(it);
                    found = true;

                    cout << "\nProcess Deleted Successfully\n";
                    break;
                }
            }

            if (!found)
            {
                cout << "\nProcess Not Found\n";
            }

            break;
        }

        case 3:
        {
            if (processes.empty())
            {
                cout << "\nNo Processes Found\n";
                break;
            }

            cout << "\nStored Processes\n\n";

            cout << "PID\tBurst\tPriority\n";

            for (Process p : processes)
            {
                cout << p.pid << "\t"
                    << p.burstTime << "\t"
                    << p.priority << endl;
            }

            break;
        }

        case 4:
        {
            if (processes.empty())
            {
                cout << "\nNo Processes Available\n";
                break;
            }

            FCFS fcfs;
            fcfs.schedule(processes);

            break;
        }

        case 5:
        {
            if (processes.empty())
            {
                cout << "\nNo Processes Available\n";
                break;
            }

            PriorityScheduler ps;
            ps.schedule(processes);

            break;
        }

        case 6:
        {
            if (processes.empty())
            {
                cout << "\nNo Processes Available\n";
                break;
            }

            int quantum;

            cout << "\nEnter Time Quantum: ";
            cin >> quantum;

            RoundRobin rr(quantum);
            rr.schedule(processes);

            break;
        }

        case 7:
        {
            if (processes.empty())
            {
                cout << "\nNo Processes Available\n";
                break;
            }

            int quantum;

            cout << "\nEnter Quantum For Round Robin: ";
            cin >> quantum;

            Compare c;
            c.compareAlgorithms(processes, quantum);

            break;
        }

        case 8:
        {
            cout << "\nProgram Ended\n";
            break;
        }

        default:
        {
            cout << "\nInvalid Choice\n";
        }
        }

    } while (choice != 8);

    return 0;
}