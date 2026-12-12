#include <algorithm>
#include <cstdlib>
#include <vector>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long firstMax = 0;
        long long secondMax = 0;

        for (int num : nums) {
            long long val = llabs(static_cast<long long>(num));
            if (val >= firstMax) {
                secondMax = firstMax;
                firstMax = val;
            } else if (val > secondMax) {
                secondMax = val;
            }
        }

        return firstMax * secondMax * 100000LL;
    }
};