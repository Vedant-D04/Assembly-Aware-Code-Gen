#include <iostream>
using namespace std;

int main() {
    int M1, D1, M2, D2;
    cin >> M1 >> D1 >> M2 >> D2;

    // Days in each month for the year 2019
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Check if the date M1-D1 is the last day of the month
    if (D1 == days_in_month[M1 - 1]) {
        cout << 1 << endl;
    } else {
        cout << 0 << endl;
    }

    return 0;
}
