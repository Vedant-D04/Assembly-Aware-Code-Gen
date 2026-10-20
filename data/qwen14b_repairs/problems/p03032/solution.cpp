#include <numeric>
#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> V(N);
    for (int i = 0; i < N; ++i) {
        cin >> V[i];
    }

    // Initialize the deque with the jewels
    deque<int> D(V.begin(), V.end());
    vector<int> hand;

    // Function to calculate the maximum sum of jewels in hand
    auto maxSum = [&]() {
        return accumulate(hand.begin(), hand.end(), 0);
    };

    // Try all possible sequences of operations
    int maxResult = 0;
    for (int opA = 0; opA <= K; ++opA) {
        for (int opB = 0; opB <= K - opA; ++opB) {
            for (int opC = 0; opC <= K - opA - opB; ++opC) {
                int opD = K - opA - opB - opC;
                deque<int> currentD = D;
                vector<int> currentHand;

                // Perform the operations
                for (int i = 0; i < opA; ++i) {
                    if (!currentD.empty()) {
                        currentHand.push_back(currentD.front());
                        currentD.pop_front();
                    }
                }
                for (int i = 0; i < opB; ++i) {
                    if (!currentD.empty()) {
                        currentHand.push_back(currentD.back());
                        currentD.pop_back();
                    }
                }
                for (int i = 0; i < opC; ++i) {
                    if (!currentHand.empty()) {
                        currentD.push_front(currentHand.back());
                        currentHand.pop_back();
                    }
                }
                for (int i = 0; i < opD; ++i) {
                    if (!currentHand.empty()) {
                        currentD.push_back(currentHand.back());
                        currentHand.pop_back();
                    }
                }

                // Calculate the result for this sequence of operations
                maxResult = max(maxResult, maxSum());
            }
        }
    }

    cout << maxResult << endl;
    return 0;
}
