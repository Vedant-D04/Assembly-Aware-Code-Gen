#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    int even_count = 0;
    int odd_count = 0;

    for (int num : a) {
        if (num % 2 == 0) {
            even_count++;
        } else {
            odd_count++;
        }
    }

    // If there are at least two even numbers, we can always pair them to satisfy the condition
    if (even_count >= 2) {
        cout << "Yes" << endl;
    } else if (even_count == 1 && odd_count >= 2) {
        // If there is exactly one even number and at least two odd numbers, we can pair the even number with any two odd numbers
        cout << "Yes" << endl;
    } else {
        // Otherwise, it's not possible to satisfy the condition
        cout << "No" << endl;
    }

    return 0;
}
