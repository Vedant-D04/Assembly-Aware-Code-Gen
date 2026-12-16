#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M;
    cin >> M;

    int hours_until_new_year = 24 - M + (30 * 24);
    cout << hours_until_new_year << '\n';

    return 0;
}
