#include <algorithm>
#include <sstream>
#include <iostream>
#include <vector>
#include <map>
#include <iomanip>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> cities(M);
    for (int i = 0; i < M; ++i) {
        cin >> cities[i].first >> cities[i].second;
    }

    // Sort cities by establishment year
    sort(cities.begin(), cities.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second < b.second;
    });

    // Map to store the count of cities for each prefecture
    map<int, int> prefecture_count;

    // Vector to store the result
    vector<string> result(M);

    // Generate the ID numbers
    for (int i = 0; i < M; ++i) {
        int prefecture = cities[i].first;
        int city_index = prefecture_count[prefecture] + 1;
        prefecture_count[prefecture]++;

        // Create the ID number
        stringstream ss;
        ss << setw(6) << setfill('0') << prefecture;
        ss << setw(6) << setfill('0') << city_index;
        result[i] = ss.str();
    }

    // Print the results
    for (const string& id : result) {
        cout << id << endl;
    }

    return 0;
}
