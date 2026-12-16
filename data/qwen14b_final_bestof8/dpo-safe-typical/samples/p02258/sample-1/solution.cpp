#include <iostream>
#include <algorithm>
using namespace std;
static const int MAX = 200000;

int main(int argc, char const *argv[])
{
    int R[MAX], n;
    
    cin >> n;
    for (int i = 0; i < n; i++) { 
        cin >> R[i]; 
    }

    int max_profit = -2000000000;
    int current_min = R[0];
    
    for(int i = 1; i < n; i++)
    {
        int profit = R[i] - current_min;
        if (profit > max_profit) {
            max_profit = profit;
        }
        if (R[i] < current_min) {
            current_min = R[i];
        }
    }

    cout << max_profit << '\n';

    return 0;
}
