
class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        long long last[26];

        for (int i = 0; i < 26; i++)
            last[i] = -1;

        long long cur = 0;

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';

            cur += i - last[c];
            last[c] = i;

            ans += cur;
        }

        return ans;
    }
};
