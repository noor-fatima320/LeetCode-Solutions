
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        vector<int> pref(n, -1);
        vector<int> suff(n, -1);

        int j = 0;
        bool complete = true;

        // Prefix matching
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) {
                complete = false;
                break;
            }

            pref[i] = j++;
        }

        if (complete) return true;

        // Suffix matching
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suff[i] = j--;
        }

        // Check one replacement
        for (int i = 0; i < n; i++) {
            if (i > 0 && pref[i - 1] == -1)
                continue;

            if (i < n - 1 && suff[i + 1] == -1)
                continue;

            int left = (i == 0) ? -1 : pref[i - 1];
            int right = (i == n - 1) ? m : suff[i + 1];

            if (right - left > 1)
                return true;
        }

        return false;
    }
};
