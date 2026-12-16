#include <iostream>
#include <string>

using namespace std;

int main() {
    long long D;
    cin >> D;

    int count = 0;
    for (long long N = 1; N <= 1000000000 - D; ++N) {
        string strN = to_string(N);
        string strRevN = strN;
        reverse(strRevN.begin(), strRevN.end());
        long long revN = stoll(strRevN);

        if (revN == N + D) {
            ++count;
        }
    }

    cout << count << endl;
    return 0;
}
