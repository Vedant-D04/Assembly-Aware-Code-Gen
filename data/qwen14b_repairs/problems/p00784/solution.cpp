#include <string>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<string> reservation(5, string(n, ' '));
        for (int i = 0; i < 5; ++i) {
            cin >> reservation[i];
        }

        // Find the maximum number of tasks that can be scheduled per cycle
        vector<int> max_tasks_per_cycle(n, 0);
        for (int j = 0; j < n; ++j) {
            bool conflict = false;
            for (int i = 0; i < 5; ++i) {
                if (reservation[i][j] == 'X') {
                    conflict = true;
                    break;
                }
            }
            if (!conflict) {
                max_tasks_per_cycle[j] = 1;
            }
        }

        // Calculate the minimum number of cycles needed to schedule 10 tasks
        int total_cycles = 0;
        int tasks_scheduled = 0;
        while (tasks_scheduled < 10) {
            int max_tasks = 0;
            for (int j = 0; j < n; ++j) {
                max_tasks += max_tasks_per_cycle[j];
            }
            total_cycles += n;
            tasks_scheduled += max_tasks;
        }

        cout << total_cycles << endl;
    }
    return 0;
}
