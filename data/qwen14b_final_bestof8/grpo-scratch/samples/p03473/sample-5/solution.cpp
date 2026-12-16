#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    
    // Calculate the number of hours until New Year at M o'clock on 30th December
    int hours_until_new_year = 24 - M;
    
    cout << hours_until_new_year << endl;
    
    return 0;
}
