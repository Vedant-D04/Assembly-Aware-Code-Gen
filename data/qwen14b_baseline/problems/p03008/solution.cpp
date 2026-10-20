#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    int gA, sA, bA;
    cin >> gA >> sA >> bA;
    
    int gB, sB, bB;
    cin >> gB >> sB >> bB;
    
    // The maximum number of acorns Chokudai can bring to the nest
    int maxAcorns = N;
    
    // Try trading at Exchange A first
    int acornsAfterA = N / gA * gA;
    int goldAfterA = N / gA;
    
    // Trade gold at Exchange B
    int acornsAfterB = acornsAfterA + goldAfterA * gB;
    
    // Update the maximum acorns
    maxAcorns = max(maxAcorns, acornsAfterB);
    
    // Try trading at Exchange B first
    int acornsAfterBFirst = N / gB * gB;
    int goldAfterBFirst = N / gB;
    
    // Trade gold at Exchange A
    int acornsAfterASecond = acornsAfterBFirst + goldAfterBFirst * gA;
    
    // Update the maximum acorns
    maxAcorns = max(maxAcorns, acornsAfterASecond);
    
    cout << maxAcorns << endl;
    
    return 0;
}
