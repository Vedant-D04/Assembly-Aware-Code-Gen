#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Restaurant {
    int id;
    string city;
    int score;
};

bool compare(const Restaurant &a, const Restaurant &b) {
    if (a.city == b.city) {
        return a.score > b.score; // Descending order of score
    }
    return a.city < b.city; // Lexicographical order of city
}

int main() {
    int N;
    cin >> N;
    
    vector<Restaurant> restaurants(N);
    for (int i = 0; i < N; ++i) {
        restaurants[i].id = i + 1;
        cin >> restaurants[i].city >> restaurants[i].score;
    }
    
    sort(restaurants.begin(), restaurants.end(), compare);
    
    for (const auto &restaurant : restaurants) {
        cout << restaurant.id << endl;
    }
    
    return 0;
}
