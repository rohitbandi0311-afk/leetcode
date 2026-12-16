#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> pref(n, 1), suff(n, 1);
        int ans = 1;

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                pref[i] = pref[i - 1] + 1;
            }
            ans = max(ans, pref[i]);
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suff[i] = suff[i + 1] + 1;
            }
        }

        // Try replacing nums[i]
        for (int i = 0; i < n; ++i) {
            int leftLen = (i > 0) ? pref[i - 1] : 0;
            int rightLen = (i + 1 < n) ? suff[i + 1] : 0;

            // Extend either left or right run by 1
            ans = max(ans, leftLen + 1);
            ans = max(ans, rightLen + 1);

            // Bridge left and right runs if nums[i - 1] <= nums[i + 1]
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, leftLen + 1 + rightLen);
            }
        }

        return ans;
    }
};