#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    int total_paid = 800 * N;
    int rebate = (N / 15) * 200;

    cout << (total_paid - rebate) << endl;

    return 0;
}
