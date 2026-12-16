#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    // Calculate the hours remaining until New Year's Day at M o'clock on December 30th
    int hours_until_new_year = 24 - M + 24; // 24 hours for the current day + 24 hours for December 30th
    cout << hours_until_new_year << endl;
    return 0;
}
