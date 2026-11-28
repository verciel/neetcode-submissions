#include <bits/stdc++.h>
class Solution {
public:
    int n, k;
    int dp[20000][4];

    int rec(vector<int>& prefsum, int index, int count)
    {
        if(count == 0) return 0;

        if(index + k > n) return INT_MIN;

        if(dp[index][count] != -1)
            return dp[index][count];

        int curr = prefsum[index+k] - prefsum[index];

        int take = curr + rec(prefsum, index+k, count-1);
        int skip = rec(prefsum, index+1, count);

        return dp[index][count] = max(take, skip);
    }

    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int x) 
    {
        k = x;
        n = nums.size();

        vector<int> prefsum(n+1, 0);

        for(int i=0; i<n; i++)
            prefsum[i+1] = prefsum[i] + nums[i];

        memset(dp, -1, sizeof(dp));

        // Pass 1: Calculate maximum sum
        rec(prefsum, 0, 3);

        // Pass 2: Reconstruct indices
        vector<int> ans;
        int index = 0, count = 3;

        while(count > 0)
        {
            int curr = prefsum[index+k] - prefsum[index];

            int take = curr + rec(prefsum, index+k, count-1);
            int skip = rec(prefsum, index+1, count);

            if(take >= skip)
            {
                ans.push_back(index);
                index += k;
                count--;
            }
            else
            {
                index++;
            }
        }

        return ans;
    }
};