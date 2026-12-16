#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    // Calculate the number of hours until New Year's Day at M o'clock on December 30th
    int hours_until_new_year = (24 - M) + 24; // Hours from M to midnight on December 30th plus hours from midnight to midnight on December 31st
    cout << hours_until_new_year << endl;
    return 0;
}
