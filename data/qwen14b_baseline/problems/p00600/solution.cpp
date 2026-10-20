#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int s, d;
    while (cin >> s >> d) {
        if (s == 0 && d == 0) break;

        vector<vector<int>> hot_spring_to_district(s, vector<int>(d));
        for (int i = 0; i < s; ++i) {
            for (int j = 0; j < d; ++j) {
                cin >> hot_spring_to_district[i][j];
            }
        }

        vector<vector<int>> district_to_district(d, vector<int>(d, INT_MAX));
        for (int i = 0; i < d - 1; ++i) {
            for (int j = 0; j < d - i - 1; ++j) {
                cin >> district_to_district[i][i + j + 1];
            }
        }

        // Initialize the minimum distance array
        vector<int> min_dist(d, INT_MAX);
        for (int i = 0; i < s; ++i) {
            for (int j = 0; j < d; ++j) {
                if (hot_spring_to_district[i][j] != 0) {
                    min_dist[j] = min(min_dist[j], hot_spring_to_district[i][j]);
                }
            }
        }

        // Use Floyd-Warshall algorithm to find the shortest path between districts
        for (int k = 0; k < d; ++k) {
            for (int i = 0; i < d; ++i) {
                for (int j = 0; j < d; ++j) {
                    if (district_to_district[i][k] != INT_MAX && district_to_district[k][j] != INT_MAX) {
                        district_to_district[i][j] = min(district_to_district[i][j], district_to_district[i][k] + district_to_district[k][j]);
                    }
                }
            }
        }

        // Calculate the minimum length of the pipeline
        int total_min_length = 0;
        for (int i = 0; i < d; ++i) {
            total_min_length += min_dist[i];
        }

        cout << total_min_length << endl;
    }
    return 0;
}
