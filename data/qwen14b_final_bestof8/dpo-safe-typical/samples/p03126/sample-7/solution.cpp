#include <iostream>
#include <bitset>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    
    bitset<30> liked_by_all(0);
    bitset<30> current_person(0);
    
    for(int i = 0; i < n; ++i) {
        current_person.reset();
        int k;
        cin >> k;
        for(int j = 0; j < k; ++j) {
            int food;
            cin >> food;
            current_person.set(food - 1);
        }
        if(i == 0) {
            liked_by_all = current_person;
        } else {
            liked_by_all &= current_person;
        }
    }
    
    cout << liked_by_all.count() << '\n';
    
    return 0;
}
