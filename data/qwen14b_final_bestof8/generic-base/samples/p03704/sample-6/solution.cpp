#include <iostream>
#include <string>

using namespace std;

bool check(int N, int D) {
    string s = to_string(N);
    reverse(s.begin(), s.end());
    long long revN = stoll(s);
    return revN == N + D;
}

int main() {
    int D;
    cin >> D;
    int count = 0;
    for (int N = 1; N <= 1000000000; ++N) {
        if (check(N, D)) {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
