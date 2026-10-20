#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<string, int>> songs(N);
    string X;
    
    // Read the songs and their durations
    for (int i = 0; i < N; ++i) {
        cin >> songs[i].first >> songs[i].second;
    }
    
    // Read the song title where Niwango fell asleep
    cin >> X;
    
    int total_duration = 0;
    bool found = false;
    
    // Calculate the total duration of songs played after the song titled X
    for (const auto& song : songs) {
        if (song.first == X) {
            found = true;
        } else if (found) {
            total_duration += song.second;
        }
    }
    
    cout << total_duration << endl;
    
    return 0;
}
