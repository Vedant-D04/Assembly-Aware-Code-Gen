#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

struct Process {
    string name;
    int remaining_time;
    int start_time;
};

int main() {
    int n, q;
    cin >> n >> q;

    vector<Process> processes(n);
    for (int i = 0; i < n; ++i) {
        cin >> processes[i].name >> processes[i].remaining_time;
        processes[i].start_time = 0;
    }

    queue<int> ready_queue;
    for (int i = 0; i < n; ++i) {
        ready_queue.push(i);
    }

    int current_time = 0;
    while (!ready_queue.empty()) {
        int index = ready_queue.front();
        ready_queue.pop();

        if (processes[index].remaining_time <= q) {
            current_time += processes[index].remaining_time;
            cout << processes[index].name << " " << current_time << endl;
        } else {
            current_time += q;
            processes[index].remaining_time -= q;
            ready_queue.push(index);
        }
    }

    return 0;
}
