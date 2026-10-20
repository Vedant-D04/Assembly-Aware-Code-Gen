#include <iostream>
#include <vector>

using namespace std;

// Function to calculate the day of the week for a given date in 2004
string getDayOfWeek(int month, int day) {
    // Days of the week starting from Thursday
    vector<string> days = {"Thursday", "Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday"};
    
    // Number of days in each month in 2004 (leap year)
    vector<int> daysInMonth = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    int totalDays = 0;
    
    // Calculate the total number of days from January 1st to the given date
    for (int i = 0; i < month - 1; ++i) {
        totalDays += daysInMonth[i];
    }
    totalDays += day;
    
    // Find the day of the week
    return days[(totalDays - 1) % 7];
}

int main() {
    int month, day;
    
    while (true) {
        cin >> month >> day;
        
        // End of input
        if (month == 0 && day == 0) {
            break;
        }
        
        // Output the day of the week
        cout << getDayOfWeek(month, day) << endl;
    }
    
    return 0;
}
