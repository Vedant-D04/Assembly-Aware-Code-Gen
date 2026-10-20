#include <bits/stdc++.h>
using namespace std;

struct Apartment {
    int x;
    int p;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long S;
    cin >> N >> S;

    vector<Apartment> apartments(N);
    for (int i = 0; i < N; ++i) {
        cin >> apartments[i].x >> apartments[i].p;
    }

    // Sort apartments by their coordinates
    sort(apartments.begin(), apartments.end(), [](const Apartment& a, const Apartment& b) {
        return a.x < b.x;
    });

    // Calculate the total number of employees
    long long totalEmployees = 0;
    for (const auto& ap : apartments) {
        totalEmployees += ap.p;
    }

    // Initialize the bus position and the time taken
    long long busPosition = S;
    long long totalTime = 0;

    // Priority queue to keep track of the next apartment to visit
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

    // Add all apartments to the priority queue
    for (int i = 0; i < N; ++i) {
        pq.push({abs(apartments[i].x - busPosition), i});
    }

    // Map to keep track of the number of employees still on the bus
    map<int, long long> employeesOnBus;
    for (const auto& ap : apartments) {
        employeesOnBus[ap.x] = ap.p;
    }

    while (!pq.empty()) {
        auto [distance, index] = pq.top();
        pq.pop();

        // Move the bus to the next apartment
        busPosition = apartments[index].x;
        totalTime += distance;

        // Remove the employees from the current apartment
        long long employeesToGetOff = employeesOnBus[busPosition];
        totalEmployees -= employeesToGetOff;
        employeesOnBus.erase(busPosition);

        // If all employees have arrived, break the loop
        if (totalEmployees == 0) {
            break;
        }

        // Update the priority queue with the new distances to the remaining apartments
        for (int i = 0; i < N; ++i) {
            if (employeesOnBus.find(apartments[i].x) != employeesOnBus.end()) {
                pq.push({abs(apartments[i].x - busPosition), i});
            }
        }
    }

    cout << totalTime << "\n";

    return 0;
}
