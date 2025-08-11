#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <string>
#include <fstream>

using namespace std;

class Solution {
public:
    int findKthNumber(int n, int k) {
        int digit = 0;
        int nn = n;
        while (nn > 0) {
            digit++;
            nn /= 10;
        }
        int count = 0;
        return dfs(0, n, k, true, count, digit);
    }

    int dfs(long long cur, int n, int k, bool first, int& count, int digit) {

        int start = first ? 1 : 0;

        for (int i = start; i <= 9; i++) {
            if (cur * 10 + i <= n) {

                int d = pow(10, digit - 1);
                if (!first && count + d < k) {
                    count += d;
                    continue;
                }

                int tmp = cur * 10 + i;
                count++;
                if (count == k) return tmp;
                int t = dfs(tmp, n, k, false, count, digit - 1);
                if (t != -1)    return t;
            }
            else {
                return -1;
            }
        }

        return -1;
    }
};

int main()
{
    Solution s = Solution();

    int n = 7747794;
    int k = 5857460;

    // 6271710

    int ans = s.findKthNumber(n, k);
    cout << ans << endl;

    return 0;
}
