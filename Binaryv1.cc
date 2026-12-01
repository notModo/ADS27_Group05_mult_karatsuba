
#include <iostream>
using namespace std;

long long karatsubSplit(long long x, long long y) {

    // BASE CASE
    if (x < 2 || y < 2) {
        return x * y;
    }

    // STEP 1: Find the number with the most bits
    long long greatest = (x > y) ? x : y;

    int numBits = 0;

    while (greatest > 0) {
        numBits++;
        greatest >>= 1;
    }

    // STEP 2: Calculate the split position
    int split = numBits / 2;

    // Power of 2 used for splitting
    long long divisor = 1LL << split;

    // Mask for extracting the lower bits
    long long mask = divisor - 1;

    // STEP 3: Split x and y
    long long a = x >> split;
    long long b = x & mask;

    long long c = y >> split;
    long long d = y & mask;

    // STEP 4: RECURSIVE MULTIPLICATIONS
    long long z0 = karatsubSplit(b, d);

    long long z1 = karatsubSplit(a + b, c + d);

    long long z2 = karatsubSplit(a, c);

    // STEP 5: Combine the results
    long long middleterms = z1 - z0 - z2;

    return (z2 << (2 * split))
         + (middleterms << split)
         + z0;
}

int main() {

    cout << karatsubSplit(1234, 5678) << endl;
    cout << karatsubSplit(123456, 789) << endl;
    cout << karatsubSplit(12345, 67891) << endl;
    cout << karatsubSplit(999, 9999) << endl;

}
