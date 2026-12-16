#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    // Calculate the hours remaining until New Year's Day at M o'clock on December 30th
    int hours_until_new_year = 24 - M + 24; // 24 hours from M to midnight, plus 24 hours to New Year's Day
    cout << hours_until_new_year << endl;
    return 0;
}
