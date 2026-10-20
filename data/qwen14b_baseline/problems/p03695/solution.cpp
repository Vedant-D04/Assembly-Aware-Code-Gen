#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> ratings(N);
    for (int &rating : ratings) {
        cin >> rating;
    }

    // Define the rating ranges for each color
    vector<pair<int, int>> colorRanges = {
        {1, 399}, {400, 799}, {800, 1199}, {1200, 1599},
        {1600, 1999}, {2000, 2399}, {2400, 2799}, {2800, 3199}
    };

    // Count the number of users in each color range
    vector<int> colorCounts(8, 0);
    for (int rating : ratings) {
        if (rating >= 3200) {
            // Users with rating 3200 or higher can choose any color
            continue;
        }
        for (int i = 0; i < 8; ++i) {
            if (rating >= colorRanges[i].first && rating <= colorRanges[i].second) {
                colorCounts[i]++;
                break;
            }
        }
    }

    // Calculate the minimum number of different colors
    int minColors = 0;
    for (int count : colorCounts) {
        if (count > 0) {
            minColors++;
        }
    }

    // Calculate the maximum number of different colors
    int maxColors = minColors;
    for (int rating : ratings) {
        if (rating >= 3200) {
            maxColors++;
        }
    }

    cout << minColors << " " << maxColors << endl;

    return 0;
}
