#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        // Earliest index in t matching s[0..i]
        vector<int> pref(n, -1);
        int tp = 0;
        for (int i = 0; i < n; ++i) {
            while (tp < m && t[tp] != s[i]) {
                ++tp;
            }
            if (tp == m) break;
            pref[i] = tp;
            ++tp;
        }

        // Already a subsequence without any replacement
        if (pref[n - 1] != -1) return true;

        // Latest index in t matching s[i..n-1]
        vector<int> suff(n, m);
        int ts = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (ts >= 0 && t[ts] != s[i]) {
                --ts;
            }
            if (ts < 0) break;
            suff[i] = ts;
            --ts;
        }

        // Try replacing s[i] with any character
        for (int i = 0; i < n; ++i) {
            int leftEnd = (i == 0) ? -1 : pref[i - 1];
            int rightStart = (i == n - 1) ? m : suff[i + 1];

            // If prefix and suffix are both valid and leave >= 1 gap in t
            if ((i == 0 || leftEnd != -1) && (i == n - 1 || rightStart != m)) {
                if (rightStart - leftEnd >= 2) {
                    return true;
                }
            }
        }

        return false;
    }
};