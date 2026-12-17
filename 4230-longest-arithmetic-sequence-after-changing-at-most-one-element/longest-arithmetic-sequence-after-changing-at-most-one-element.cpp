#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            long long d1 = static_cast<long long>(nums[i]) - nums[i - 1];
            long long d2 = static_cast<long long>(nums[i - 1]) - nums[i - 2];
            if (d1 == d2) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            long long d1 = static_cast<long long>(nums[i + 1]) - nums[i];
            long long d2 = static_cast<long long>(nums[i + 2]) - nums[i + 1];
            if (d1 == d2) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, left[i], right[i]});
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, right[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n) {
                long long diff = static_cast<long long>(nums[i + 1]) - nums[i - 1];
                if (diff % 2 == 0) {
                    long long targetD = diff / 2;
                    int lCount = 1;
                    int rCount = 1;

                    if (left[i - 1] >= 2) {
                        long long lDiff = static_cast<long long>(nums[i - 1]) - nums[i - 2];
                        if (lDiff == targetD) lCount = left[i - 1];
                    }
                    if (right[i + 1] >= 2) {
                        long long rDiff = static_cast<long long>(nums[i + 2]) - nums[i + 1];
                        if (rDiff == targetD) rCount = right[i + 1];
                    }

                    ans = max(ans, lCount + 1 + rCount);
                }
            }
        }

        return ans;
    }
};