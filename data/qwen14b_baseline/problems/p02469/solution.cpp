#include <iostream>
#include <vector>
#include <numeric> // For std::gcd

using namespace std;

// Function to calculate LCM of two numbers
long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b;
}

// Function to calculate LCM of a vector of numbers
long long lcm_of_vector(const vector<int>& numbers) {
    long long result = numbers[0];
    for (size_t i = 1; i < numbers.size(); ++i) {
        result = lcm(result, numbers[i]);
    }
    return result;
}

int main() {
    int n;
    cin >> n;
    vector<int> numbers(n);
    for (int i = 0; i < n; ++i) {
        cin >> numbers[i];
    }
    
    long long result = lcm_of_vector(numbers);
    cout << result << endl;
    
    return 0;
}
