#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> first_ac(N + 1, -1); // Stores the index of the first AC for each problem
    vector<int> penalty(N + 1, 0);   // Stores the penalty for each problem

    int correct_answers = 0;
    int total_penalties = 0;

    for (int i = 0; i < M; ++i) {
        int p;
        string S;
        cin >> p >> S;

        if (S == "AC") {
            if (first_ac[p] == -1) {
                // This is the first AC for problem p
                first_ac[p] = i;
                correct_answers++;
            }
        } else if (S == "WA") {
            if (first_ac[p] != -1) {
                // This WA occurred after the first AC for problem p
                penalty[p]++;
            }
        }
    }

    // Calculate total penalties
    for (int i = 1; i <= N; ++i) {
        if (first_ac[i] != -1) {
            total_penalties += penalty[i];
        }
    }

    cout << correct_answers << " " << total_penalties << endl;

    return 0;
}
