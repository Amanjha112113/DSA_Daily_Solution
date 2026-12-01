class Solution {
    long long lcm(long long x, long long y) {
        long long g = std::gcd(x, y);
        if (x / g > 2000000000LL / y) return 2000000001LL;
        return (x / g) * y;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);

        long long low = 1, high = 2000000000LL;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long count = mid / a + mid / b + mid / c
                            - mid / ab - mid / bc - mid / ac
                            + mid / abc;
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        return (int)low;
    }
};