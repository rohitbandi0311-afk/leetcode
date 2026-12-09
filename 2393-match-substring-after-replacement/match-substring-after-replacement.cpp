class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMap[128][128] = {false};
        for (const auto& m : mappings) {
            canMap[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());

        for (int i = 0; i <= n - m; ++i) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                char target = s[i + j];
                char src = sub[j];
                if (target != src && !canMap[static_cast<unsigned char>(src)][static_cast<unsigned char>(target)]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                return true;
            }
        }

        return false;
    }
};