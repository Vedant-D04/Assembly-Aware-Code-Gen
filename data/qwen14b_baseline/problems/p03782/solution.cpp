#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Calculate the total sum of all cards
    long long total_sum = accumulate(a.begin(), a.end(), 0LL);

    // If the total sum is less than K, all cards are unnecessary
    if (total_sum < K) {
        cout << N << endl;
        return 0;
    }

    // Sort the cards in descending order
    sort(a.rbegin(), a.rend());

    // Initialize the count of unnecessary cards
    int unnecessary_count = 0;

    // Iterate over each card
    for (int i = 0; i < N; ++i) {
        // Check if the current card is unnecessary
        bool is_unnecessary = true;
        long long remaining_sum = total_sum - a[i];

        // Check if there exists a good subset that includes the current card
        // and its removal still results in a good subset
        if (remaining_sum >= K) {
            is_unnecessary = false;
        } else {
            // Check if there exists a subset of the remaining cards that sums to at least K
            long long current_sum = 0;
            for (int j = 0; j < N; ++j) {
                if (j != i) {
                    current_sum += a[j];
                    if (current_sum >= K) {
                        is_unnecessary = false;
                        break;
                    }
                }
            }
        }

        // If the card is unnecessary, increment the count
        if (is_unnecessary) {
            unnecessary_count++;
        }
    }

    // Output the number of unnecessary cards
    cout << unnecessary_count << endl;

    return 0;
}
