#include <bits/stdc++.h>
using namespace std;

struct Process {
    string pid;
    int at, bt, pr;
    int rt; // remaining time
    int ct, tat, wt;
};

struct Gantt {
    string pid;
    int start, end;
};

void printTable(vector<Process> &procs) {
    cout << "\nPID\tAT\tBT\tPri\tCT\tTAT\tWT\n";
    for (auto &p : procs) {
        cout << p.pid << "\t" << p.at << "\t" << p.bt << "\t" << p.pr
             << "\t" << p.ct << "\t" << p.tat << "\t" << p.wt << "\n";
    }
}

void printAvg(vector<Process> &procs) {
    double totalWT = 0, totalTAT = 0;
    for (auto &p : procs) {
        totalWT += p.wt;
        totalTAT += p.tat;
    }
    cout << "\nAverage Waiting Time: " << fixed << setprecision(2) << totalWT / procs.size();
    cout << "\nAverage Turnaround Time: " << totalTAT / procs.size() << "\n";
}

void printGantt(vector<Gantt> &gc) {
    cout << "\nGantt Chart:\n ";
    for (auto &g : gc) cout << "|  " << g.pid << "  ";
    cout << "|\n";
    for (auto &g : gc) cout << g.start << "\t";
    cout << gc.back().end << "\n";
}



//ALGORITHMS:---

// FCFS
vector<Process> fcfs(vector<Process> procs, vector<Gantt> &gc) {
    sort(procs.begin(), procs.end(), [](auto &a, auto &b) {
        return a.at < b.at;
    });
    int time = 0;
    for (auto &p : procs) {
        if (time < p.at) time = p.at;
        gc.push_back({p.pid, time, time + p.bt});
        time += p.bt;
        p.ct = time;
        p.tat = p.ct - p.at;
        p.wt = p.tat - p.bt;
    }
    return procs;
}

// SJF Non-preemptive
vector<Process> sjf(vector<Process> procs, vector<Gantt> &gc) {
    sort(procs.begin(), procs.end(), [](auto &a, auto &b) { return a.at < b.at; });
    int time = 0;
    vector<Process> done;
    vector<Process> ready;
    while (!procs.empty() || !ready.empty()) {
        while (!procs.empty() && procs.front().at <= time) {
            ready.push_back(procs.front());
            procs.erase(procs.begin());
        }
        if (!ready.empty()) {
            sort(ready.begin(), ready.end(), [](auto &a, auto &b) { return a.bt < b.bt; });
            auto p = ready.front();
            ready.erase(ready.begin());
            gc.push_back({p.pid, time, time + p.bt});
            time += p.bt;
            p.ct = time;
            p.tat = p.ct - p.at;
            p.wt = p.tat - p.bt;
            done.push_back(p);
        } else {
            time = procs.front().at;
        }
    }
    return done;
}

// Preemptive SJF
vector<Process> preemptiveSJF(vector<Process> procs, vector<Gantt> &gc) {
    int n = procs.size();
    sort(procs.begin(), procs.end(), [](auto &a, auto &b) { return a.at < b.at; });
    for (auto &p : procs) p.rt = p.bt;
    int time = 0, completed = 0;
    string current = "";
    while (completed < n) {
        vector<int> idx;
        for (int i = 0; i < n; i++)
            if (procs[i].at <= time && procs[i].rt > 0) idx.push_back(i);
        if (!idx.empty()) {
            int minIdx = idx[0];
            for (int id : idx)
                if (procs[id].rt < procs[minIdx].rt) minIdx = id;
            if (procs[minIdx].pid != current) {
                gc.push_back({procs[minIdx].pid, time, time + 1});
                current = procs[minIdx].pid;
            } else {
                gc.back().end++;
            }
            procs[minIdx].rt--;
            time++;
            if (procs[minIdx].rt == 0) {
                completed++;
                procs[minIdx].ct = time;
                procs[minIdx].tat = procs[minIdx].ct - procs[minIdx].at;
                procs[minIdx].wt = procs[minIdx].tat - procs[minIdx].bt;
            }
        } else {
            time++;
        }
    }
    return procs;
}

// Priority Non-preemptive
vector<Process> priorityNP(vector<Process> procs, vector<Gantt> &gc) {
    sort(procs.begin(), procs.end(), [](auto &a, auto &b) { return a.at < b.at; });
    int time = 0;
    vector<Process> done;
    vector<Process> ready;
    while (!procs.empty() || !ready.empty()) {
        while (!procs.empty() && procs.front().at <= time) {
            ready.push_back(procs.front());
            procs.erase(procs.begin());
        }
        if (!ready.empty()) {
            sort(ready.begin(), ready.end(), [](auto &a, auto &b) { return a.pr < b.pr; });
            auto p = ready.front();
            ready.erase(ready.begin());
            gc.push_back({p.pid, time, time + p.bt});
            time += p.bt;
            p.ct = time;
            p.tat = p.ct - p.at;
            p.wt = p.tat - p.bt;
            done.push_back(p);
        } else {
            time = procs.front().at;
        }
    }
    return done;
}

// Preemptive Priority
vector<Process> preemptivePriority(vector<Process> procs, vector<Gantt> &gc) {
    int n = procs.size();
    sort(procs.begin(), procs.end(), [](auto &a, auto &b) { return a.at < b.at; });
    for (auto &p : procs) p.rt = p.bt;
    int time = 0, completed = 0;
    string current = "";
    while (completed < n) {
        vector<int> idx;
        for (int i = 0; i < n; i++)
            if (procs[i].at <= time && procs[i].rt > 0) idx.push_back(i);
        if (!idx.empty()) {
            int minIdx = idx[0];
            for (int id : idx)
                if (procs[id].pr < procs[minIdx].pr) minIdx = id;
            if (procs[minIdx].pid != current) {
                gc.push_back({procs[minIdx].pid, time, time + 1});
                current = procs[minIdx].pid;
            } else {
                gc.back().end++;
            }
            procs[minIdx].rt--;
            time++;
            if (procs[minIdx].rt == 0) {
                completed++;
                procs[minIdx].ct = time;
                procs[minIdx].tat = procs[minIdx].ct - procs[minIdx].at;
                procs[minIdx].wt = procs[minIdx].tat - procs[minIdx].bt;
            }
        } else {
            time++;
        }
    }
    return procs;
}


// Round Robin
vector<Process> roundRobin(vector<Process> procs, int quantum, vector<Gantt> &gc) {
    sort(procs.begin(), procs.end(), [](auto &a, auto &b) { return a.at < b.at; });
    int n = procs.size();
    
    
    for (auto &p : procs) p.rt = p.bt;
    
    queue<int> q;
    vector<bool> inQueue(n, false);
    int time = procs[0].at;  
    int completed = 0;
    
    q.push(0);
    inQueue[0] = true;
    
    while (!q.empty()) {
        int i = q.front(); q.pop();
        
        if (time < procs[i].at) time = procs[i].at;
        
        int exec = min(quantum, procs[i].rt);
        gc.push_back({procs[i].pid, time, time + exec});
        time += exec;
        procs[i].rt -= exec;
        
        
        for (int j = 0; j < n; j++) {
            if (!inQueue[j] && procs[j].at <= time && procs[j].rt > 0) {
                q.push(j);
                inQueue[j] = true;
            }
        }
        
        if (procs[i].rt > 0) {
            q.push(i); 
        } else {
            procs[i].ct = time;
            procs[i].tat = procs[i].ct - procs[i].at;
            procs[i].wt = procs[i].tat - procs[i].bt;
            completed++;
        }
        
        
        if (q.empty() && completed < n) {
            for (int j = 0; j < n; j++) {
                if (procs[j].rt > 0) {
                    q.push(j);
                    inQueue[j] = true;
                    time = max(time, procs[j].at);
                    break;
                }
            }
        }
    }
    
    return procs;
}




int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = "P" + to_string(i + 1);
        cout << "Arrival Time of " << procs[i].pid << ": ";
        cin >> procs[i].at;
        cout << "Burst Time of " << procs[i].pid << ": ";
        cin >> procs[i].bt;
        cout << "Priority of " << procs[i].pid << " (lower = higher priority): ";
        cin >> procs[i].pr;
        procs[i].rt = procs[i].bt;
    }

    cout << "\nChoose Scheduling Algorithm:\n";
    cout << "1. FCFS\n2. SJF (Non-preemptive)\n3. Preemptive SJF\n4. Priority Scheduling (Non-preemptive)\n5. Preemptive Priority Scheduling\n6. Round Robin\n";
    int choice;
    cin >> choice;

    vector<Gantt> gc;
    vector<Process> result;

    if (choice == 1) result = fcfs(procs, gc);
    else if (choice == 2) result = sjf(procs, gc);
    else if (choice == 3) result = preemptiveSJF(procs, gc);
    else if (choice == 4) result = priorityNP(procs, gc);
    else if (choice == 5) result = preemptivePriority(procs, gc);
    else if (choice == 6) {
        int q;
        cout << "Enter Quantum Time: ";
        cin >> q;
        result = roundRobin(procs, q, gc);
    } else {
        cout << "Invalid choice!\n";
        return 0;
    }

    printTable(result);
    printAvg(result);
    printGantt(gc);

    return 0;
}
