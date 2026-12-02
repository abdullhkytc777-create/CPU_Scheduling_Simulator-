
#include <iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<queue>
#include<climits>
#include<iomanip>
#include<tuple>
using namespace std;
struct Process
{
    string pid = "";
    int arrival_time = 0;
    int burst_time = 0;
    int priority = 0;
    int start_time = 0;
    int finish_time = 0;
    int turnaround_time = 0;
    int waiting_time = 0;
    int remaining_time = 0;
    int completion_time = 0;
    int response_time = 0;


};

/*=====================================*/
void FCFS(vector<Process>& processes)
{

    sort
    (
        processes.begin(), processes.end(), [](const Process& a, const Process& b)
        {
            if (a.arrival_time == b.arrival_time)
            {
                return a.pid < b.pid;
            }
            return a.arrival_time < b.arrival_time;





        }


    );
    int current_time = 0;
    
    for (int i = 0; i < processes.size(); i++)
    {
        if (current_time < processes[i].arrival_time)
        {
            current_time = processes[i].arrival_time;

        }

        else if (current_time >= processes[i].arrival_time)
        {
            processes[i].start_time = current_time;

            processes[i].finish_time = processes[i].start_time + processes[i].burst_time;

            processes[i].turnaround_time = processes[i].finish_time - processes[i].arrival_time;

            processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;

            current_time = processes[i].finish_time;

        }



    }

    cout << "================================" << endl;

    for (int i = 0; i < processes.size(); i++)
    {
        cout << "Process ID: " << processes[i].pid << endl;
        cout << "Arrival Time: " << processes[i].arrival_time << endl;
        cout << "Burst Time: " << processes[i].burst_time << endl;
        cout << "Start Time: " << processes[i].start_time << endl;
        cout << "Finish Time: " << processes[i].finish_time << endl;
        cout << "Turnaround Time: " << processes[i].turnaround_time << endl;
        cout << "Waiting Time: " << processes[i].waiting_time << endl;

    }
   
    cout << "\n Gantt Chart:\n";
    for (int i = 0; i < processes.size(); i++)
    {
        cout << "|" << processes[i].pid << " ";
    }
    cout << "|\n";

    cout << processes[0].arrival_time << " ";

    for (int i = 0; i < processes.size(); i++)
    {
        cout << "     " << processes[i].finish_time;
    }

    cout << endl;

    cout << "==================================" << endl;
    cout << "Averge waiting time and turnaround time are:" << endl;
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    double avg_waiting_time = total_waiting_time / processes.size();
    double avg_turnaround_time = total_turnaround_time / processes.size();
    cout << "Average Waiting Time = " << avg_waiting_time << endl;
    cout << "Average Turnaround Time = " << avg_turnaround_time << endl;

    
   
}
/*=======================================*/
void SJF(vector<Process>& processes)
{
    int n = processes.size(), t = 0, completed = 0;
    vector<bool> done(n, false);
    vector<string> gantt;
    vector<int> times = { 0 };

    while (completed < n)
    {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && processes[i].arrival_time <= t
                && (idx == -1 || processes[i].burst_time < processes[idx].burst_time))
                idx = i;

        if (idx == -1) 
        {
            if (gantt.empty() || gantt.back() != "Idle")
            {
                gantt.push_back("Idle");
                times.push_back(t + 1);
            }
            else times.back() = t + 1;
            t++;
            continue;
        }

        t += processes[idx].burst_time;
        processes[idx].finish_time = t;
        processes[idx].turnaround_time = t - processes[idx].arrival_time;
        processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
        done[idx] = true;
        completed++;
        gantt.push_back(processes[idx].pid);
        times.push_back(t);
    }

    double wt = 0, tat = 0;
    cout << "==================================" << endl;
    for (auto& p : processes)
    {
        cout << "Process ID: " << p.pid << endl;
        cout << "Arrival Time: " << p.arrival_time << endl;
        cout << "Burst Time: " << p.burst_time << endl;
        cout << "Finish Time: " << p.finish_time << endl;
        cout << "Turnaround Time: " << p.turnaround_time << endl;
        cout << "Waiting Time: " << p.waiting_time << endl;
        wt += p.waiting_time;
        tat += p.turnaround_time;
    }

    cout << "\n Gantt Chart:\n|";
    for (auto& id : gantt) cout << id << "\t|";
    cout << endl;
    for (int x : times) cout << x << "\t";
    cout << endl;

    cout << "==================================" << endl;
    cout << "Average Waiting Time = " << wt / n << endl;
    cout << "Average Turnaround Time = " << tat / n << endl;
}
/*******************************************/
void SRTF(vector<Process>& processes)
{
    int current_time = 0;
    int completed = 0;
    int num_processes = processes.size();
    vector<bool> done(num_processes, false);
    for (int i = 0; i < num_processes; i++)
    {
        processes[i].remaining_time = processes[i].burst_time;
    }
    while (completed < num_processes)
    {
        int index = -1;
        int min_remaining_time = INT_MAX;
        for (int i = 0; i < num_processes; i++)
        {
            if (processes[i].arrival_time <= current_time && !done[i])
            {
                if (processes[i].remaining_time < min_remaining_time)
                {
                    min_remaining_time = processes[i].remaining_time;
                    index = i;
                }
            }
        }
        if (index == -1)
        {
            current_time++;
            continue;
        }
        processes[index].remaining_time--;
        if (processes[index].remaining_time == 0)
        {
            processes[index].finish_time = current_time + 1;
            processes[index].turnaround_time = processes[index].finish_time - processes[index].arrival_time;
            processes[index].waiting_time = processes[index].turnaround_time - processes[index].burst_time;
            done[index] = true;
            completed++;
        }
        current_time++;
    }
    cout << "==================================" << endl;
    for (int i = 0; i < num_processes;i++)
    {
        cout << "Process ID: " << processes[i].pid << endl;
        cout << "Arrival Time: " << processes[i].arrival_time << endl;
        cout << "Burst Time: " << processes[i].burst_time << endl;
        cout << "Finish Time: " << processes[i].finish_time << endl;
        cout << "Turnaround Time: " << processes[i].turnaround_time << endl;
        cout << "Waiting Time: " << processes[i].waiting_time << endl;
    }
    
    cout << "\n Gantt Chart:\n";
    vector<int> rem, times;
    for (int i = 0; i < num_processes; i++)
        rem.push_back(processes[i].burst_time);

    int t = 0, left = num_processes, last = -2;
    cout << "|";
    while (left > 0)
    {
        int idx = -1;
        for (int i = 0; i < num_processes; i++)
            if (processes[i].arrival_time <= t && rem[i] > 0
                && (idx == -1 || rem[i] < rem[idx]))
                idx = i;

        if (idx != last)
        {
            if (idx == -1) cout << "Idle\t|";
            else cout << processes[idx].pid << "\t|";
            times.push_back(t);
            last = idx;
        }

        if (idx != -1 && --rem[idx] == 0)
            left--;
        t++;
    }
    times.push_back(t);

    cout << endl;
    for (int x : times)
        cout << x << "\t";
    cout << endl;

    cout << "==================================" << endl;
    cout << "Averge waiting time and turnaround time are:" << endl;
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    double avg_waiting_time = total_waiting_time / processes.size();
    double avg_turnaround_time = total_turnaround_time / processes.size();
    cout << "Average Waiting Time = " << avg_waiting_time << endl;
    cout << "Average Turnaround Time = " << avg_turnaround_time << endl;

   

    
}
/**********************************************************/
void PRIO(vector<Process>& processes)
{
    int n = processes.size(), t = 0, completed = 0;
    vector<bool> done(n, false);
    vector<string> gantt;
    vector<int> times = { 0 };

    while (completed < n)
    {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && processes[i].arrival_time <= t
                && (idx == -1 || processes[i].priority < processes[idx].priority))
                idx = i;

        if (idx == -1) 
        {
            if (gantt.empty() || gantt.back() != "Idle")
            {
                gantt.push_back("Idle");
                times.push_back(t + 1);
            }
            else times.back() = t + 1;
            t++;
            continue;
        }

        t += processes[idx].burst_time;
        processes[idx].finish_time = t;
        processes[idx].turnaround_time = t - processes[idx].arrival_time;
        processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
        done[idx] = true;
        completed++;
        gantt.push_back(processes[idx].pid);
        times.push_back(t);
    }

    double wt = 0, tat = 0;
    cout << "==================================" << endl;
    for (auto& p : processes)
    {
        cout << "Process ID: " << p.pid << endl;
        cout << "Arrival Time: " << p.arrival_time << endl;
        cout << "Burst Time: " << p.burst_time << endl;
        cout << "Finish Time: " << p.finish_time << endl;
        cout << "Turnaround Time: " << p.turnaround_time << endl;
        cout << "Waiting Time: " << p.waiting_time << endl;
        wt += p.waiting_time;
        tat += p.turnaround_time;
    }

    cout << "\n Gantt Chart:\n|";
    for (auto& id : gantt) cout << id << "\t|";
    cout << endl;
    for (int x : times) cout << x << "\t";
    cout << endl;

    cout << "==================================" << endl;
    cout << "Average Waiting Time = " << wt / n << endl;
    cout << "Average Turnaround Time = " << tat / n << endl;
}
/************************************/
void PRIOP(vector<Process>& processes)
{
    int n = processes.size(), t = 0, completed = 0, last = -2;
    vector<int> rem, times;
    vector<string> gantt;
    for (auto& p : processes) rem.push_back(p.burst_time);

    while (completed < n)
    {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (processes[i].arrival_time <= t && rem[i] > 0
                && (idx == -1 || processes[i].priority < processes[idx].priority))
                idx = i;

        if (idx != last) 
        {
            gantt.push_back(idx == -1 ? "Idle" : processes[idx].pid);
            times.push_back(t);
            last = idx;
        }
        t++;

        if (idx != -1 && --rem[idx] == 0)
        {
            processes[idx].finish_time = t;
            processes[idx].turnaround_time = t - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
            completed++;
        }
    }
    times.push_back(t);

    double wt = 0, tat = 0;
    cout << "==================================" << endl;
    for (auto& p : processes)
    {
        cout << "Process ID: " << p.pid << endl;
        cout << "Arrival Time: " << p.arrival_time << endl;
        cout << "Burst Time: " << p.burst_time << endl;
        cout << "Finish Time: " << p.finish_time << endl;
        cout << "Turnaround Time: " << p.turnaround_time << endl;
        cout << "Waiting Time: " << p.waiting_time << endl;
        wt += p.waiting_time;
        tat += p.turnaround_time;
    }

    cout << "\n Gantt Chart:\n|";
    for (auto& id : gantt) cout << id << "\t|";
    cout << endl;
    for (int x : times) cout << x << "\t";
    cout << endl;

    cout << "==================================" << endl;
    cout << "Average Waiting Time = " << wt / n << endl;
    cout << "Average Turnaround Time = " << tat / n << endl;
}

/**************************************/
void RR(vector<Process>& processes, int quantum)
{
    int n = static_cast<int>(processes.size());
    vector<int> order;
    for (int i = 0; i < n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        order.push_back(i);
    }
    sort(order.begin(), order.end(), [&](int a, int b) {
        if (processes[a].arrival_time != processes[b].arrival_time)
            return processes[a].arrival_time < processes[b].arrival_time;
        return processes[a].pid < processes[b].pid;
        });

    deque<int> q;
    int time = 0, next = 0, completed = 0;
    auto addArrivals = [&]() {
        while (next < n && processes[order[next]].arrival_time <= time)
            q.push_back(order[next++]);
        };
    addArrivals();

    while (completed < n) {
        if (q.empty()) { time++; addArrivals(); continue; }

        int i = q.front();
        q.pop_front();
        Process& p = processes[i];

        if (p.remaining_time == p.burst_time) p.start_time = time;
        int run = min(quantum, p.remaining_time);
        time += run;
        p.remaining_time -= run;
        addArrivals(); 

        if (p.remaining_time > 0) q.push_back(i);
        else {
            p.finish_time = time;
            p.turnaround_time = time - p.arrival_time;
            p.waiting_time = p.turnaround_time - p.burst_time;
            completed++;
        }
    }
    cout << "=====================================" << endl;
    for(int i=0; i<n; i++)
    {
        cout << "Process ID: " << processes[i].pid << endl;
        cout << "Arrival Time: " << processes[i].arrival_time << endl;
        cout << "Burst Time: " << processes[i].burst_time << endl;
        cout << "Finish Time: " << processes[i].finish_time << endl;
        cout << "Turnaround Time: " << processes[i].turnaround_time << endl;
        cout << "Waiting Time: " << processes[i].waiting_time << endl;
    }
    cout << "\n Gantt Chart:\n";
    for (int i = 0; i < processes.size(); i++)
    {
        cout << "|" << processes[i].pid << " ";
    }
    cout << "|\n";

    cout << processes[0].arrival_time << " ";

    for (int i = 0; i < processes.size(); i++)
    {
        cout << "     " << processes[i].finish_time;
    }

    cout << endl;

    cout << "==================================" << endl;
    cout << "Averge waiting time and turnaround time are:" << endl;
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    double avg_waiting_time = total_waiting_time / processes.size();
    double avg_turnaround_time = total_turnaround_time / processes.size();
    cout << "Average Waiting Time = " << avg_waiting_time << endl;
    cout << "Average Turnaround Time = " << avg_turnaround_time << endl;

    
}


int main()
{
    cout << "<<CPU Scheduling Algorithms>>" << endl;
    int num_processes;
    cout<<"Enter the number of processes: ";
    cin>>num_processes;
    vector<Process> processes(num_processes);
  
    for(int i=0; i<num_processes; i++)
    {
        cout<<"Enter the details for process "<<i+1<<":"<<endl;
        cout<<"Process ID: ";
        cin>>processes[i].pid;
        cout<<"Arrival Time: ";
        cin>>processes[i].arrival_time;
        cout<<"Burst Time: ";
        cin>>processes[i].burst_time;
        cout << "Priority:";
        cin>> processes[i].priority;
        processes[i].remaining_time = processes[i].burst_time;
    }

    string algorithmchoice;
    cout << "Enter the scheduling algorithm:" << endl;
    cin >> algorithmchoice;
    if(algorithmchoice =="FCFS")
    {
        cout << "First Come First Serve Scheduling Algorithm" << endl;
        FCFS(processes);
    }
    else if(algorithmchoice =="SJF")
    {
        cout << "Shortest Job First Scheduling Algorithm" << endl;
        SJF(processes);
    }
    else if (algorithmchoice == "SRTF")
    {
        cout<<"Shortest Remaining Job First Scheduling Algorithm" << endl;
         SRTF(processes);
    }
    else if (algorithmchoice == "PRIO")
    {
        cout<<"Priority Scheduling Algorithm" << endl;
        PRIO(processes);
    }
    else if(algorithmchoice == "PRIOP")
    {
        cout<<"Priority Preemptive Scheduling Algorithm" << endl;
        PRIOP(processes);
    }
    else if (algorithmchoice == "RR")
    {
        cout<<"Round Robin Scheduling Algorithm" << endl;
        int time_quantum;
        cout << "Enter the time quantum: ";
        cin>> time_quantum;
        RR(processes, time_quantum);

    }
    else
    {
        cout << "Invalid algorithm choice!" << endl;
    }
   
    
    return 0;
}

