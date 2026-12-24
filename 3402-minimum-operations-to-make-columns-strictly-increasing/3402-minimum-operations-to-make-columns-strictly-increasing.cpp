class Solution {
public:
    int minimumOperations(vector<vector<int>>& grid) {
        int count = 0;

        for(int j = 0; j < grid[0].size(); j++)
        {
            for(int i = 1; i < grid.size(); i++)
            {
                while(grid[i][j] <= grid[i-1][j])
                {
                    grid[i][j]++;
                    count++;
                }
            }
        }

        return count;
    }
};