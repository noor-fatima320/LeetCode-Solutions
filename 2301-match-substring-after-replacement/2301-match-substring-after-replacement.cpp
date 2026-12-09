
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        
        bool can[128][128] = {};

        // A character can always match itself
        for (int i = 0; i < 128; i++) {
            can[i][i] = true;
        }

        // Store allowed replacements
        for (auto &p : mappings) {
            can[(unsigned char)p[0]][(unsigned char)p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check every possible substring
        for (int i = 0; i + m <= n; i++) {

            bool match = true;

            for (int j = 0; j < m; j++) {

                if (!can[(unsigned char)sub[j]]
                        [(unsigned char)s[i + j]]) {
                    match = false;
                    break;
                }
            }

            if (match) {
                return true;
            }
        }

        return false;
    }
};
