#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    // Calculate the number of hours until New Year's Day at M o'clock on December 30th
    int hours_until_new_year = (24 - M) + 24; // Remaining hours in the current day plus 24 hours for December 31st
    cout << hours_until_new_year << endl;
    return 0;
}
