#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int &x : a) {
        cin >> x;
    }

    // Count the frequency of each number in the array
    unordered_map<int, int> freq;
    for (int x : a) {
        freq[x]++;
    }

    // Calculate the maximum possible count
    int max_count = 0;
    for (const auto &p : freq) {
        int current_count = p.second;
        // Check if we can increase the count by modifying adjacent numbers
        if (p.first > 0 && freq.count(p.first - 1)) {
            current_count += freq[p.first - 1];
        }
        if (p.first < 100000 && freq.count(p.first + 1)) {
            current_count += freq[p.first + 1];
        }
        max_count = max(max_count, current_count);
    }

    cout << max_count << endl;
    return 0;
}
