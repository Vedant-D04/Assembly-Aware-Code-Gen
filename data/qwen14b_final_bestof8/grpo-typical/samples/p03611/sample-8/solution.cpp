#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

int main() {
    int N;
    cin >> N;
    int counts[MAX_SIZE] = {0};
    int maxi = 0;

    // Read input and count occurrences
    for (int i = 0; i < N; ++i) {
        int num;
        cin >> num;
        if (num > maxi) maxi = num;
        counts[num]++;
    }

    // Find the maximum count of consecutive numbers
    int ans = max(counts[0], counts[1]);
    int current_sum = counts[0] + counts[1];
    for (int i = 1; i < maxi - 1; ++i) {
        current_sum += counts[i + 1] - counts[i - 1];
        ans = max(ans, current_sum);
    }

    cout << ans << '\n';
    return 0;
}
