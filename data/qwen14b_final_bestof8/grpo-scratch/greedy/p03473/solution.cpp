#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    int hours_until_new_year = (24 - M) + 24; // Calculate hours until midnight of 30th December plus 24 hours for New Year's Day
    cout << hours_until_new_year << endl;
    return 0;
}
