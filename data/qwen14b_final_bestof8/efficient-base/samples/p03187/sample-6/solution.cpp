#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, N;
    cin >> L >> N;
    vector<ll> X(N);
    for(auto &x : X) cin >> x;
    
    // Sort the positions of the trees
    sort(X.begin(), X.end());

    // Initialize distances
    ll max_distance = 0;
    ll current_position = 0;

    // Iterate over each direction and calculate the maximum distance
    for(int direction = 0; direction < 2; ++direction){
        ll total_distance = 0;
        ll prev_position = current_position;
        
        for(ll x : X){
            ll distance;
            if(direction == 0){ // Counter-clockwise
                distance = (x - prev_position + L) % L;
            } else { // Clockwise
                distance = (prev_position - x + L) % L;
            }
            total_distance += distance;
            prev_position = x;
        }

        // Add the final return distance to the residence
        ll final_distance;
        if(direction == 0){
            final_distance = (current_position - prev_position + L) % L;
        } else {
            final_distance = (prev_position - current_position + L) % L;
        }
        total_distance += final_distance;

        max_distance = max(max_distance, total_distance);
    }

    cout << max_distance << '\n';
}
