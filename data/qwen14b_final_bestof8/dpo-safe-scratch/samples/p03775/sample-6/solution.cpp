#include <iostream>
#include <cmath>

int main(){
    long long int N;
    std::cin >> N;

    // The minimum value of F(A,B) is the minimum number of digits between factors of N.
    // We need to find the factor pair (A, B) where A*B=N and max(number_of_digits_in_A, number_of_digits_in_B) is minimized.
    // This happens when A and B are as close to sqrt(N) as possible.
    long long int sqrtN = static_cast<long long int>(std::sqrt(N));

    // Find the largest factor of N less than or equal to sqrt(N)
    while(N % sqrtN != 0){
        --sqrtN;
    }

    // Now sqrtN is the closest factor to the square root of N
    long long int otherFactor = N / sqrtN;

    // Calculate the number of digits in both factors
    int digitsInSqrtN = static_cast<int>(std::log10(sqrtN)) + 1;
    int digitsInOtherFactor = static_cast<int>(std::log10(otherFactor)) + 1;

    // The result is the maximum of the number of digits in both factors
    std::cout << std::max(digitsInSqrtN, digitsInOtherFactor);
}
