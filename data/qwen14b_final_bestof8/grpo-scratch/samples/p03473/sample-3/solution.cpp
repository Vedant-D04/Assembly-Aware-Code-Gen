#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    int hours_until_new_year = (24 - M) + 30 * 24;
    cout << hours_until_new_year << endl;
    return 0;
}
