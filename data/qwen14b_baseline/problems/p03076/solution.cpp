#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int A, B, C, D, E;
    cin >> A >> B >> C >> D >> E;

    vector<int> times = {A, B, C, D, E};
    sort(times.begin(), times.end());

    int currentTime = 0;
    for (int time : times) {
        // Round up to the nearest multiple of 10
        if (currentTime % 10 != 0) {
            currentTime += (10 - currentTime % 10);
        }
        currentTime += time;
    }

    cout << currentTime << endl;
    return 0;
}
