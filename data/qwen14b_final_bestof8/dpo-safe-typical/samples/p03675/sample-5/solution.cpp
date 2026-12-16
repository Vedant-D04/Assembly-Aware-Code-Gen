#include <cstdio>
#include <vector>
using namespace std;

int main(){
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for(int i = 0; i < n; ++i){
        scanf("%d", &a[i]);
    }
    
    if(n % 2 == 1){
        // If n is odd, reverse the entire array
        for(int i = 0; i < n/2; ++i){
            swap(a[i], a[n-i-1]);
        }
    } else {
        // If n is even, split the array into two halves and reverse them separately
        for(int i = 0; i < n/2; ++i){
            swap(a[i], a[n-i-1]);
        }
        for(int i = n/2; i < n; ++i){
            swap(a[i], a[n-i-1]);
        }
    }
    
    for(int i = 0; i < n; ++i){
        printf("%d ", a[i]);
    }
    return 0;
}
