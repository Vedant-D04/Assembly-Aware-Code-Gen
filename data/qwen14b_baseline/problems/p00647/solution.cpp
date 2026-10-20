#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

struct Check {
    int hour;
    int minute;
    int provideTime;
};

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        vector<Check> checks(n);
        for (int i = 0; i < n; ++i) {
            char colon;
            cin >> checks[i].hour >> colon >> checks[i].minute >> checks[i].provideTime;
        }

        int lunchOk = 0, lunchTotal = 0;
        int dinnerOk = 0, dinnerTotal = 0;
        int midnightOk = 0, midnightTotal = 0;

        for (const auto& check : checks) {
            int totalMinutes = check.hour * 60 + check.minute;
            int provideMinutes = check.provideTime;

            if (totalMinutes >= 11 * 60 && totalMinutes < 15 * 60) { // Lunch time
                lunchTotal++;
                if (provideMinutes <= 8) lunchOk++;
            } else if (totalMinutes >= 18 * 60 && totalMinutes < 21 * 60) { // Dinner time
                dinnerTotal++;
                if (provideMinutes <= 8) dinnerOk++;
            } else if ((totalMinutes >= 21 * 60 && totalMinutes < 24 * 60) || (totalMinutes >= 0 && totalMinutes < 2 * 60)) { // Midnight time
                midnightTotal++;
                if (provideMinutes <= 8) midnightOk++;
            }
        }

        cout << "lunch ";
        if (lunchTotal == 0) {
            cout << "no guest";
        } else {
            cout << fixed << setprecision(0) << (lunchOk * 100.0 / lunchTotal);
        }
        cout << endl;

        cout << "dinner ";
        if (dinnerTotal == 0) {
            cout << "no guest";
        } else {
            cout << fixed << setprecision(0) << (dinnerOk * 100.0 / dinnerTotal);
        }
        cout << endl;

        cout << "midnight ";
        if (midnightTotal == 0) {
            cout << "no guest";
        } else {
            cout << fixed << setprecision(0) << (midnightOk * 100.0 / midnightTotal);
        }
        cout << endl;
    }

    return 0;
}
