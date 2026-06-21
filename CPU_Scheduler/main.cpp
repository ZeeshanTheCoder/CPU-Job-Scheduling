#include <iostream>
#include <vector>

#include "Process.h"
#include "FCFS.h"
#include "PriorityScheduler.h"
#include "RoundRobin.h"

using namespace std;

int main()
{
    vector<Process> processes;

    int choice;

    do
    {
        cout << "\n==============================";
        cout << "\nCPU SCHEDULER SIMULATOR";
        cout << "\n==============================";

        cout << "\n1. Add Process";
        cout << "\n2. Display Processes";
        cout << "\n3. FCFS Scheduling";
        cout << "\n4. Priority Scheduling";
        cout << "\n5. Round Robin";
        cout << "\n6. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch(choice)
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
            cout << "\nStored Processes\n";

            for(Process p : processes)
            {
                cout << "P" << p.pid
                     << " Burst="
                     << p.burstTime
                     << " Priority="
                     << p.priority
                     << endl;
            }

            break;
        }

        case 3:
        {
            if(processes.empty())
            {
                cout << "\nNo Processes Available\n";
                break;
            }

            FCFS fcfs;
            fcfs.schedule(processes);

            break;
        }

        case 4:
        {
            if(processes.empty())
            {
                cout << "\nNo Processes Available\n";
                break;
            }

            PriorityScheduler ps;
            ps.schedule(processes);

            break;
        }

        case 5:
        {
            if(processes.empty())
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

        case 6:
            cout << "\nProgram Ended\n";
            break;

        default:
            cout << "\nInvalid Choice\n";
        }

    } while(choice != 6);

    return 0;
}