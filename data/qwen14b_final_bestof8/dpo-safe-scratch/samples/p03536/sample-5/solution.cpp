#include <bits/stdc++.h>
using namespace std;

struct Participant {
    long long height;
    long long power;
};

bool compare(Participant a, Participant b) {
    return a.power > b.power;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<Participant> participants(n);
    for(int i=0;i<n;i++){
        cin >> participants[i].height >> participants[i].power;
    }
    sort(participants.begin(), participants.end(), compare);
    long long sum = 0;
    int count = 0;
    for(int i=0;i<n;i++){
        if(sum <= participants[i].height){
            sum += participants[i].power;
            count++;
        }
    }
    cout << count;
}
