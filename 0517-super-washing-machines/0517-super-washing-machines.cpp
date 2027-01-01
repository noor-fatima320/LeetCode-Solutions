
class Solution {
public:
    int findMinMoves(vector<int>& machines) {

        int n = machines.size();

        long long total = 0;

        for (int x : machines) {
            total += x;
        }

        if (total % n != 0) {
            return -1;
        }

        long long avg = total / n;
        long long balance = 0;
        long long ans = 0;

        for (int x : machines) {

            long long diff = x - avg;

            balance += diff;

            ans = max(ans, max(abs(balance), diff));
        }

        return ans;
    }
};
