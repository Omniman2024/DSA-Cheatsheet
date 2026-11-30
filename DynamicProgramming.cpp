#include <iostream>
#include <vector>

using namespace std;

// ============================================================================
// APPROACH 1: Normal Recursion (Brute Force)
// Time Complexity: O(2^n) - Exponential due to redundant overlapping subproblems
// Space Complexity: O(n) - Maximum depth of the recursion tree (call stack space)
// ============================================================================
int fibonacciRecursion(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacciRecursion(n - 1) + fibonacciRecursion(n - 2);
}
// ============================================================================
// APPROACH 2: Top-Down Dynamic Programming (Recursion + Memoization)
// Time Complexity: O(n) - Every state from 0 to n is computed exactly once
// Space Complexity: O(n) - O(n) for the DP array + O(n) for recursion stack
// ============================================================================
int fibonacciMemoization(int n, vector<int>& dp) {
    if (n <= 1) {
        return n;
    }
    if (dp[n] != -1) {
        return dp[n];
    }
    dp[n] = fibonacciMemoization(n - 1, dp) + fibonacciMemoization(n - 2, dp);
    return dp[n];
}
// ============================================================================
// APPROACH 3: Bottom-Up Dynamic Programming (Tabulation)
// Time Complexity: O(n) - Single loop running from index 2 to n
// Space Complexity: O(n) - O(n) space explicitly taken up by the DP array
// ============================================================================
int fibonacciTabulation(int n) {
    if (n <= 1) return n;
    vector<int> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}
// ============================================================================
// APPROACH 4: Space Optimization
// Time Complexity: O(n) - Single loop tracking variables linearly
// Space Complexity: O(1) - Constant auxiliary space (No array, no recursion)
// ============================================================================
int fibonacciSpaceOptimized(int n) {
    if (n <= 1) return n;
    int prev2 = 0;
    int prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int curr = prev1 + prev2; 
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Question : Maximum number of pieces a rod of length n can be cut into pieces of length x, y and z.
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

// ============================================================================
// APPROACH 1: Normal Recursion (Brute Force)
// Time Complexity: O(3^n) - Exponential due to exploring 3 branches at every step
// Space Complexity: O(n) - Maximum depth of the recursion call stack
// ============================================================================
int solveRecursion(int n, int x, int y, int z) {
    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        return INT_MIN;
    }
    int cutX = solveRecursion(n - x, x, y, z);
    int cutY = solveRecursion(n - y, x, y, z);
    int cutZ = solveRecursion(n - z, x, y, z);
    int maxSegments = max({cutX, cutY, cutZ});
    if (maxSegments != INT_MIN) {
        return maxSegments + 1;
    }
    
    return INT_MIN;
}
// ============================================================================
// APPROACH 2: Top-Down Dynamic Programming (Recursion + Memoization)
// Time Complexity: O(n) - Every unique state from 0 to n is computed exactly once
// Space Complexity: O(n) - DP array space + recursion stack space
// ============================================================================
int solveMemoization(int n, int x, int y, int z, vector<int>& dp) {
    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        return INT_MIN;
    }
    if (dp[n] != -1) {
        return dp[n];
    }
    int cutX = solveMemoization(n - x, x, y, z, dp);
    int cutY = solveMemoization(n - y, x, y, z, dp);
    int cutZ = solveMemoization(n - z, x, y, z, dp);
    int maxSegments = max({cutX, cutY, cutZ});
    if (maxSegments != INT_MIN) {
        dp[n] = maxSegments + 1;
    } 
    else {
        dp[n] = INT_MIN;
    }
    return dp[n];
}
// ============================================================================
// APPROACH 3: Bottom-Up Dynamic Programming (Tabulation)
// Time Complexity: O(n) - Single loop iterating from length 1 to n
// Space Complexity: O(n) - Explicit table space taken by the DP array
// ============================================================================
int solveTabulation(int n, int x, int y, int z) {
    vector<int> dp(n + 1, INT_MIN);
    dp[0] = 0; 
    for (int i = 1; i <= n; i++) {
        if (i - x >= 0 && dp[i - x] != INT_MIN) {
            dp[i] = max(dp[i], dp[i - x] + 1);
        }
        if (i - y >= 0 && dp[i - y] != INT_MIN) {
            dp[i] = max(dp[i], dp[i - y] + 1);
        }
        if (i - z >= 0 && dp[i - z] != INT_MIN) {
            dp[i] = max(dp[i], dp[i - z] + 1);
        }
    }
    return dp[n];
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Question : 0/1 Knapsack Problem

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// ============================================================================
// APPROACH 1: Normal Recursion (Brute Force)
// Time Complexity: O(2^n) - For each item, we have 2 choices (include or exclude)
// Space Complexity: O(n) - Maximum depth of the recursion stack frame
// ============================================================================
int solveRecursion(vector<int>& weight, vector<int>& value, int index, int capacity) {
    if (index == 0) {
        if (weight[0] <= capacity) {
            return value[0]; 
        } 
        else {
            return 0; 
        }
    }
    int exclude = 0 + solveRecursion(weight, value, index - 1, capacity);
    int include = 0;
    if (weight[index] <= capacity) {
        include = value[index] + solveRecursion(weight, value, index - 1, capacity - weight[index]);
    }
    return max(include, exclude);
}
// ============================================================================
// APPROACH 2: Top-Down Dynamic Programming (Recursion + 2D Memoization)
// Time Complexity: O(n * capacity) - Each state (index, capacity) computed once
// Space Complexity: O(n * capacity) + O(n) auxiliary recursion stack space
// ============================================================================
int solveMemoization(vector<int>& weight, vector<int>& value, int index, int capacity, vector<vector<int>>& dp) {
    if (index == 0) {
        if (weight[0] <= capacity) {
            return value[0];
        }
        return 0;
    }
    if (dp[index][capacity] != -1) {
        return dp[index][capacity];
    }
    int exclude = 0 + solveMemoization(weight, value, index - 1, capacity, dp);
    int include = 0;
    if (weight[index] <= capacity) {
        include = value[index] + solveMemoization(weight, value, index - 1, capacity - weight[index], dp);
    }
    dp[index][capacity] = max(include, exclude);
    return dp[index][capacity];
}
// ============================================================================
// APPROACH 3: Bottom-Up Dynamic Programming (2D Tabulation)
// Time Complexity: O(n * capacity) - Evaluated explicitly via iterative loops
// Space Complexity: O(n * capacity) - Entire matrix array retained in memory
// ============================================================================
int solveTabulation(vector<int>& weight, vector<int>& value, int n, int maxCapacity) {
    vector<vector<int>> dp(n, vector<int>(maxCapacity + 1, 0));
    for (int w = weight[0]; w <= maxCapacity; w++) {
        dp[0][w] = value[0];
    }
    for (int index = 1; index < n; index++) {
        for (int capacity = 0; capacity <= maxCapacity; capacity++) {
            int exclude = 0 + dp[index - 1][capacity];
            int include = 0;
            if (weight[index] <= capacity) {
                include = value[index] + dp[index - 1][capacity - weight[index]];
            }
            dp[index][capacity] = max(include, exclude);
        }
    }
    return dp[n - 1][maxCapacity];// when in doubt what to put the indices here, check the function call of the memoization function
}
// ============================================================================
// APPROACH 4: Ultimate Space Optimization (Single Array Vector)
// Time Complexity: O(n * capacity) - Iterative evaluation process
// Space Complexity: O(capacity) - Optimized down from 2 rows to 1 single row
// Note: We traverse row calculations from right to left to prevent overwriting values
// ============================================================================
int knapsackSpaceOptimized(vector<int>& weight, vector<int>& value, int n, int maxCapacity) {
    vector<int> currRow(maxCapacity + 1, 0);
    for (int w = weight[0]; w <= maxCapacity; w++) {
        currRow[w] = value[0];
    }
    for (int index = 1; index < n; index++) {
        for (int capacity = maxCapacity; capacity >= 0; capacity--) {
            int exclude = 0 + currRow[capacity];
            int include = 0;
            if (weight[index] <= capacity) {
                include = value[index] + currRow[capacity - weight[index]];
            }
            currRow[capacity] = max(include, exclude);
        }
    }
    return currRow[maxCapacity];
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Question : Longest Increasing Subsequence
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class LongestIncreasingSubsequence {
public:
    // ==========================================
    // 1. PURE RECURSIVE APPROACH
    // ==========================================
    int solveRecursion(int n, vector<int>& nums, int curr, int prev) {
        // Base case
        if (curr == n) {
            return 0;
        }

        // Include current element (only if it's the first element or strictly greater than previous)
        int take = 0;
        if (prev == -1 || nums[curr] > nums[prev]) {
            take = 1 + solveRecursion(n, nums, curr + 1, curr);
        }

        // Exclude current element
        int noTake = 0 + solveRecursion(n, nums, curr + 1, prev);

        return max(take, noTake);
    }

    // ==========================================
    // 2. MEMOIZATION APPROACH (TOP-DOWN DP)
    // ==========================================
    int solveMemo(int n, vector<int>& nums, int curr, int prev, vector<vector<int>>& dp) {
        // Base case
        if (curr == n) {
            return 0;
        }
        // Coordinate shifting: prev index starts from -1, so we map it to prev + 1 in the DP table
        if (dp[curr][prev + 1] != -1) {
            return dp[curr][prev + 1];
        }
        int take = 0;
        if (prev == -1 || nums[curr] > nums[prev]) {
            take = 1 + solveMemo(n, nums, curr + 1, curr, dp);
        }
        int noTake = 0 + solveMemo(n, nums, curr + 1, prev, dp);
        return dp[curr][prev + 1] = max(take, noTake);
    }

    // ==========================================
    // 3. TABULATION APPROACH (BOTTOM-UP DP)
    // ==========================================
    int solveTabulation(int n, vector<int>& nums) {
        // Size is (n+1) x (n+1) to handle out-of-bounds safety limits safely
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int curr = n - 1; curr >= 0; curr--) {
            for (int prev = curr - 1; prev >= -1; prev--) {
                int take = 0;
                if (prev == -1 || nums[curr] > nums[prev]) {
                    take = 1 + dp[curr + 1][curr + 1]; // Shifting: prev index stored at curr + 1
                }
                int noTake = 0 + dp[curr + 1][prev + 1]; // Shifting: prev index stored at prev + 1
                dp[curr][prev + 1] = max(take, noTake);
            }
        }
        return dp[0][0];// when in doubt what to put the indices here, check the function call of the memoization function
    }

    // ==========================================
    // 4. SPACE OPTIMIZATION APPROACH (O(N) Space)
    // ==========================================
    int solveSpaceOptimized(int n, vector<int>& nums) {
        vector<int> nextRow(n + 1, 0);
        vector<int> currRow(n + 1, 0);

        for (int curr = n - 1; curr >= 0; curr--) {
            for (int prev = curr - 1; prev >= -1; prev--) {
                int take = 0;
                if (prev == -1 || nums[curr] > nums[prev]) {
                    take = 1 + nextRow[curr + 1];
                }

                int noTake = 0 + nextRow[prev + 1];

                currRow[prev + 1] = max(take, noTake);
            }
            nextRow = currRow;
        }
        return nextRow[0];
    }

    // ==========================================
    // 5. OPTIMAL APPROACH (DP + BINARY SEARCH)
    // Time: O(N log N) | Space: O(N)
    // ==========================================
    int solveOptimal(int n, vector<int>& nums) {
        if (n == 0) return 0;
        vector<int> ans;
        ans.push_back(nums[0]);
        for (int i = 1; i < n; i++) {
            if (nums[i] > ans.back()) {
                ans.push_back(nums[i]);
            } 
            else {
                // Find the index of the element just greater than or equal to nums[i]
                int index = lower_bound(ans.begin(), ans.end(), nums[i]) - ans.begin();
                ans[index] = nums[i]; // Replace it
            }
        }
        return ans.size();
    }
};


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Question ; Longest Common Subsequence (DP on strings)

class LongestIncreasingSubsequence {
public:
    // ==========================================
    // 1. PURE RECURSIVE APPROACH
    // ==========================================
    int solve(string&a, string& b, int i, int j){
        if(i==a.length()){
            return 0;
        }
        if(j==b.length()){
            return 0;
        }
        int ans  = 0;
        if(a[i]==b[j]){
            ans = 1 + solve(a, b, i+1, j+1);
        }
        else{
            ans = max(solve(a, b, i+1, j), solve(a, b, i, j+1));
        }
        return ans;
    }
    int longestCommonSubsequence(string text1, string text2) {
        return solve(text1, text2, 0, 0);
    }

    // ==========================================
    // 2. MEMOIZATION APPROACH (TOP-DOWN DP)
    // ==========================================
    int solveMem(string&a, string& b, int i, int j, vector<vector<int>>& dp){
        if(i = =a.length()){
            return 0;
        }
        if(j == b.length()){
            return 0;
        }
        if(dp[i][j] != -1){
            return dp[i][j];
        }
        int ans = 0;
        if(a[i] == b[j]){
            ans = 1 + solveMem(a, b, i+1, j+1, dp);
        }
        else{
            ans = max(solveMem(a, b, i+1, j, dp), solveMem(a, b, i, j+1, dp));
        }
        return dp[i][j] = ans;
    }
    int longestCommonSubsequence(string text1, string text2) {
        vector<vector<int>> dp(text1.length(), vector<int>(text2.length(), -1));
        return solveMem(text1, text2, 0, 0, dp);
    }

    // ==========================================
    // 3. TABULATION APPROACH (BOTTOM-UP DP)
    // ==========================================
    int solveTab(string a, string b){
        vector<vector<int>> dp(a.length()+1, vector<int>(b.length()+1, 0));
        for(int i = a.length() - 1; i >= 0 ; i--){
            for(int j = b.length() - 1; j >= 0; j--){
                int ans  = 0;
                if(a[i] == b[j]){
                    ans = 1 + dp[i+1][j+1];
                }
                else{
                    ans = max(dp[i+1][j], dp[i][j+1]);
                }
                dp[i][j] = ans;
            }
        }
        return dp[0][0];// when in doubt what to put the indices here, check the function call of the memoization function
    }
    int longestCommonSubsequence(string text1, string text2) {
        return solveTab(text1, text2);
    }

    // ==========================================
    // 4. SPACE OPTIMIZATION APPROACH (O(N) Space)
    // ==========================================
    int solveOptimal(string a, string b){
        vector<int> curr(b.length()+1, 0);
        vector<int> next(b.length()+1, 0);
        for(int i = a.length() - 1; i >= 0 ; i--){
            for(int j = b.length() - 1; j >= 0; j--){
                int ans  = 0;
                if(a[i] == b[j]){
                    ans = 1 + next[j+1];
                }
                else{
                    ans = max(next[j], curr[j+1]);
                }
                curr[j] = ans;
            }
            next = curr;
        }
        return next[0];
    }
    int longestCommonSubsequence(string text1, string text2) {
        return solveOptimal(text1, text2);
    }
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Partition DP (MCM - Matrix Chain Multiplication)
    // ==========================================
    // 1. PURE RECURSIVE APPROACH
    // ==========================================
    class Solution {
    private:
        int solveRecursive(int i, int j, vector<int>& arr) {
            if (i == j) return 0;
            int minOperations = INT_MAX;
            for (int k = i; k < j; k++) {
                int operations = solveRecursive(i, k, arr) + solveRecursive(k + 1, j, arr) + (arr[i - 1] * arr[k] * arr[j]);   
                minOperations = min(minOperations, operations);
            }            
            return minOperations;
        }
    public:
        int matrixChainOrder(vector<int>& arr) {
            int n = arr.size();
            return solveRecursive(1, n - 1, arr);
        }
    };
    // ==========================================
    // 2. MEMOIZATION APPROACH (TOP-DOWN DP)
    // ==========================================
    class Solution {
    private:
        int solveMemo(int i, int j, vector<int>& arr, vector<vector<int>>& dp) {
            if (i == j) return 0;
            if (dp[i][j] != -1) return dp[i][j];
            int minOperations = INT_MAX;
            for (int k = i; k < j; k++) {
                int operations = solveMemo(i, k, arr, dp) + solveMemo(k + 1, j, arr, dp) + (arr[i - 1] * arr[k] * arr[j]);
                minOperations = min(minOperations, operations);
            }            
            return dp[i][j] = minOperations;
        }
    public:
        int matrixChainOrder(vector<int>& arr) {
            int n = arr.size();
            vector<vector<int>> dp(n, vector<int>(n, -1));
            return solveMemo(1, n - 1, arr, dp);
        }
    };
    // ==========================================
    // 3. TABULATION APPROACH (BOTTOM-UP DP)
    // ==========================================
    class Solution {
public:
    int matrixChainOrder(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 1; i--) {
            for (int j = i + 1; j < n; j++) {
                int minOperations = INT_MAX;
                for (int k = i; k < j; k++) {
                    int operations = dp[i][k] + dp[k + 1][j] + (arr[i - 1] * arr[k] * arr[j]);       
                    minOperations = min(minOperations, operations);
                }
                dp[i][j] = minOperations;
            }
        }        
        return dp[1][n - 1]; // when in doubt what to put the indices here, check the function call of the memoization function
    }
};

