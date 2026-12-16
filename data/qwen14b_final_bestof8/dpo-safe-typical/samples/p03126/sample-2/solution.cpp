#include <iostream>
#include <bitset>
using namespace std;

int main(){
    int n, m;
    cin >> n >> m;

    bitset<30> liked_by_all(true);
    bitset<30> temp;

    for(int i=0; i<n; i++){
        int k;
        cin >> k;
        temp.reset();
        for(int j=0; j<k; j++){
            int food;
            cin >> food;
            temp.set(food-1);
        }
        liked_by_all &= temp;
    }

    cout << liked_by_all.count() << '\n';
}
