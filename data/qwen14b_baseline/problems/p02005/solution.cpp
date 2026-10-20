#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Liquid {
    string color;
    int density;
};

bool canServeDrink(const vector<Liquid>& liquids, const vector<string>& request) {
    unordered_map<string, vector<int>> colorToDensities;
    
    // Group densities by color
    for (const auto& liquid : liquids) {
        colorToDensities[liquid.color].push_back(liquid.density);
    }
    
    // Sort densities for each color
    for (auto& [color, densities] : colorToDensities) {
        sort(densities.begin(), densities.end());
    }
    
    int index = 0;
    for (const auto& color : request) {
        if (!colorToDensities.count(color)) {
            return false; // Color not available
        }
        
        const auto& densities = colorToDensities[color];
        while (index < densities.size() && densities[index] <= (index > 0 ? request[index - 1] : 0)) {
            ++index;
        }
        
        if (index == densities.size()) {
            return false; // No suitable density found for this color
        }
    }
    
    return true;
}

int main() {
    int N;
    cin >> N;
    vector<Liquid> liquids(N);
    for (int i = 0; i < N; ++i) {
        cin >> liquids[i].color >> liquids[i].density;
    }
    
    int M;
    cin >> M;
    vector<string> request(M);
    for (int i = 0; i < M; ++i) {
        cin >> request[i];
    }
    
    if (canServeDrink(liquids, request)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
