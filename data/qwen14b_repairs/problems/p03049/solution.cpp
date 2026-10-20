#include <numeric>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<string> s(N);
    for (int i = 0; i < N; ++i) {
        cin >> s[i];
    }
    
    // Count occurrences of "AB" in each string
    vector<int> ab_count(N, 0);
    for (int i = 0; i < N; ++i) {
        for (size_t j = 0; j < s[i].size() - 1; ++j) {
            if (s[i][j] == 'A' && s[i][j + 1] == 'B') {
                ++ab_count[i];
            }
        }
    }
    
    // Sort strings based on the number of "AB" occurrences
    vector<int> indices(N);
    iota(indices.begin(), indices.end(), 0);
    sort(indices.begin(), indices.end(), [&](int i, int j) {
        return ab_count[i] > ab_count[j];
    });
    
    // Calculate the maximum number of "AB" occurrences
    int max_ab = 0;
    int current_ab = 0;
    for (int i = 0; i < N; ++i) {
        int idx = indices[i];
        if (i > 0) {
            // Check if the last character of the previous string is 'A'
            if (s[indices[i - 1]].back() == 'A' && s[idx].front() == 'B') {
                ++current_ab;
            }
        }
        max_ab = max(max_ab, current_ab + ab_count[idx]);
    }
    
    cout << max_ab << endl;
    
    return 0;
}
