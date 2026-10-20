#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<vector<int>> table(10, vector<int>(10));
    
    // Read the operation table
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> table[i][j];
        }
    }
    
    int bad_count = 0;
    
    // Iterate over all possible basic ID numbers
    for (int a = 0; a <= 9; ++a) {
        for (int b = 0; b <= 9; ++b) {
            for (int c = 0; c <= 9; ++c) {
                for (int d = 0; d <= 9; ++d) {
                    // Compute the check digit for the original SSN
                    int e = table[table[table[table[0][a]][b]][c]][d];
                    
                    // Check for single digit alteration
                    bool detect_single_error = false;
                    for (int i = 0; i < 5; ++i) {
                        int altered_ssn = 0;
                        if (i == 0) altered_ssn = a;
                        else if (i == 1) altered_ssn = b;
                        else if (i == 2) altered_ssn = c;
                        else if (i == 3) altered_ssn = d;
                        else altered_ssn = e;
                        
                        int altered_e = table[table[table[table[0][altered_ssn]][b]][c]][d];
                        if (altered_e != 0) {
                            detect_single_error = true;
                            break;
                        }
                    }
                    
                    // Check for adjacent digit transposition
                    bool detect_transpose_error = false;
                    for (int i = 0; i < 4; ++i) {
                        int altered_ssn = 0;
                        if (i == 0) altered_ssn = b * 1000 + a * 100 + c * 10 + d;
                        else if (i == 1) altered_ssn = a * 1000 + c * 100 + b * 10 + d;
                        else if (i == 2) altered_ssn = a * 1000 + b * 100 + d * 10 + c;
                        else altered_ssn = a * 1000 + b * 100 + c * 10 + d;
                        
                        int altered_e = table[table[table[table[0][altered_ssn / 1000]][(altered_ssn / 100) % 10]][(altered_ssn / 10) % 10]][altered_ssn % 10];
                        if (altered_e != 0) {
                            detect_transpose_error = true;
                            break;
                        }
                    }
                    
                    // If either error type is not detected, increment the bad count
                    if (!detect_single_error || !detect_transpose_error) {
                        ++bad_count;
                    }
                }
            }
        }
    }
    
    cout << bad_count << endl;
    
    return 0;
}
