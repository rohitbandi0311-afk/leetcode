#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());

        vector<long long> prefNums(n, 0);
        prefNums[0] = nums[0];
        for (int i = 1; i < n; ++i) {
            prefNums[i] = prefNums[i - 1] + nums[i];
        }

        vector<long long> sufCost(n + 1, 0);
        for (int i = n - 1; i >= 0; --i) {
            sufCost[i] = sufCost[i + 1] + cost[i];
        }

        const long long INF = 4e18;
        // dp[i] = minimum cost to divide nums[0..i-1] into subarrays
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 0; i < n; ++i) {
            if (dp[i] == INF) continue;
            for (int j = i + 1; j <= n; ++j) {
                long long segCost = prefNums[j - 1] * (sufCost[i] - sufCost[j])
                                    + static_cast<long long>(k) * sufCost[i];
                dp[j] = min(dp[j], dp[i] + segCost);
            }
        }

        return dp[n];
    }
};