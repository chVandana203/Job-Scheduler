// Job Scheduler in C++ (FCFS, Priority, Round-Robin)
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Job {
    int id, arrival, burst, priority;
    int start, finish, waiting, turnaround;
};

void displayGantt(const vector<Job>& jobs) {
    cout << "\nGantt Chart:\n";
    for (auto& job : jobs)
        cout << "|  J" << job.id << "  ";
    cout << "|\n";

    int time = 0;
    for (auto& job : jobs) {
        cout << time << "\t";
        time += job.burst;
    }
    cout << time << endl;
}

void FCFS(vector<Job> jobs) {
    cout << "\n--- FCFS Scheduling ---\n";
    sort(jobs.begin(), jobs.end(), [](Job a, Job b) {
        return a.arrival < b.arrival;
    });

    int currentTime = 0;
    for (auto& job : jobs) {
        if (currentTime < job.arrival)
            currentTime = job.arrival;
        job.start = currentTime;
        currentTime += job.burst;
        job.finish = currentTime;
        job.turnaround = job.finish - job.arrival;
        job.waiting = job.start - job.arrival;
    }

    cout << "ID\tAT\tBT\tST\tFT\tWT\tTAT\n";
    for (auto& job : jobs) {
        cout << job.id << "\t" << job.arrival << "\t" << job.burst << "\t"
             << job.start << "\t" << job.finish << "\t" << job.waiting << "\t" << job.turnaround << endl;
    }
    displayGantt(jobs);
}

void PriorityScheduling(vector<Job> jobs) {
    cout << "\n--- Priority Scheduling ---\n";
    sort(jobs.begin(), jobs.end(), [](Job a, Job b) {
        return a.arrival < b.arrival;
    });

    vector<Job> result;
    int time = 0;
    while (!jobs.empty()) {
        auto it = min_element(jobs.begin(), jobs.end(), [time](Job a, Job b) {
            if (a.arrival > time && b.arrival > time) return a.arrival < b.arrival;
            if (a.arrival > time) return false;
            if (b.arrival > time) return true;
            return a.priority < b.priority;
        });

        if (it->arrival > time) time = it->arrival;
        it->start = time;
        time += it->burst;
        it->finish = time;
        it->turnaround = it->finish - it->arrival;
        it->waiting = it->start - it->arrival;
        result.push_back(*it);
        jobs.erase(it);
    }

    cout << "ID\tAT\tBT\tPR\tST\tFT\tWT\tTAT\n";
    for (auto& job : result) {
        cout << job.id << "\t" << job.arrival << "\t" << job.burst << "\t" << job.priority
             << "\t" << job.start << "\t" << job.finish << "\t" << job.waiting << "\t" << job.turnaround << endl;
    }
    displayGantt(result);
}

void RoundRobin(vector<Job> jobs, int quantum) {
    cout << "\n--- Round Robin Scheduling (q=" << quantum << ") ---\n";
    queue<Job> q;
    vector<Job> result;
    vector<int> remTime(jobs.size());
    int time = 0, done = 0;

    for (int i = 0; i < jobs.size(); ++i) remTime[i] = jobs[i].burst;
    vector<bool> inQueue(jobs.size(), false);

    while (done < jobs.size()) {
        for (int i = 0; i < jobs.size(); ++i) {
            if (!inQueue[i] && jobs[i].arrival <= time) {
                q.push(jobs[i]);
                inQueue[i] = true;
            }
        }

        if (!q.empty()) {
            Job curr = q.front(); q.pop();
            int idx = curr.id - 1;

            if (remTime[idx] > quantum) {
                time += quantum;
                remTime[idx] -= quantum;
                for (int i = 0; i < jobs.size(); ++i)
                    if (!inQueue[i] && jobs[i].arrival <= time)
                        q.push(jobs[i]), inQueue[i] = true;
                q.push(curr);
            } else {
                time += remTime[idx];
                remTime[idx] = 0;
                curr.start = time - curr.burst;
                curr.finish = time;
                curr.waiting = curr.finish - curr.arrival - curr.burst;
                curr.turnaround = curr.finish - curr.arrival;
                result.push_back(curr);
                done++;
            }
        } else time++;
    }

    cout << "ID\tAT\tBT\tST\tFT\tWT\tTAT\n";
    for (auto& job : result) {
        cout << job.id << "\t" << job.arrival << "\t" << job.burst << "\t"
             << job.start << "\t" << job.finish << "\t" << job.waiting << "\t" << job.turnaround << endl;
    }
    displayGantt(result);
}

int main() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;

    vector<Job> jobs(n);
    for (int i = 0; i < n; ++i) {
        jobs[i].id = i + 1;
        cout << "Enter arrival time, burst time, and priority for Job " << i + 1 << ": ";
        cin >> jobs[i].arrival >> jobs[i].burst >> jobs[i].priority;
    }

    FCFS(jobs);
    PriorityScheduling(jobs);
    int quantum;
    cout << "\nEnter time quantum for Round Robin: ";
    cin >> quantum;
    RoundRobin(jobs, quantum);

    return 0;
}
