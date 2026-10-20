#include <numeric>
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

void processTable(int n) {
    vector<vector<int>> table(n, vector<int>(n));
    vector<int> rowSums(n, 0);
    vector<int> colSums(n, 0);

    // Read the table
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> table[i][j];
            rowSums[i] += table[i][j];
            colSums[j] += table[i][j];
        }
    }

    // Print the table with row sums
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(5) << table[i][j];
        }
        cout << setw(5) << rowSums[i] << endl;
    }

    // Print the column sums
    for (int j = 0; j < n; ++j) {
        cout << setw(5) << colSums[j];
    }
    cout << setw(5) << accumulate(colSums.begin(), colSums.end(), 0) << endl;
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        processTable(n);
    }
    return 0;
}
