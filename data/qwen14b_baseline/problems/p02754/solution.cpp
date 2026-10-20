#include <iostream>
using namespace std;

int main() {
    long long N, A, B;
    cin >> N >> A >> B;

    // Calculate the total number of balls placed in one full cycle (A blue + B red)
    long long cycle_length = A + B;

    // Calculate the number of complete cycles that fit into N balls
    long long complete_cycles = N / cycle_length;

    // Calculate the number of blue balls in the complete cycles
    long long blue_in_complete_cycles = complete_cycles * A;

    // Calculate the remaining balls after the complete cycles
    long long remaining_balls = N % cycle_length;

    // Calculate the number of blue balls in the remaining part
    long long blue_in_remaining = min(remaining_balls, A);

    // Total number of blue balls in the first N balls
    long long total_blue_balls = blue_in_complete_cycles + blue_in_remaining;

    cout << total_blue_balls << endl;

    return 0;
}
