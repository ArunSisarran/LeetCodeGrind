class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int total_rows = heights.size();
        int total_cols = heights[0].size();
        vector<vector<bool>> pacific_reachable(total_rows, vector<bool>(total_cols, false));
        vector<vector<bool>> atlantic_reachable(total_rows, vector<bool>(total_cols, false));

        for (int row = 0; row < total_rows; ++row) {
            dfs(row, 0, heights, pacific_reachable);                 // left edge
            dfs(row, total_cols - 1, heights, atlantic_reachable);   // right edge
        }
        for (int col = 0; col < total_cols; ++col) {
            dfs(0, col, heights, pacific_reachable);                 // top edge
            dfs(total_rows - 1, col, heights, atlantic_reachable);   // bottom edge
        }

        vector<vector<int>> result;
        for (int row = 0; row < total_rows; ++row) {
            for (int col = 0; col < total_cols; ++col) {
                if (pacific_reachable[row][col] && atlantic_reachable[row][col]) {
                    result.push_back({row, col});
                }
            }
        }
        return result;
    }

private:
    void dfs(int row, int col, const vector<vector<int>>& heights,
             vector<vector<bool>>& reachable) {
        if (reachable[row][col]) return;
        reachable[row][col] = true;

        const int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (const auto& direction : directions) {
            int next_row = row + direction[0];
            int next_col = col + direction[1];

            bool in_bounds = next_row >= 0 && next_row < heights.size() &&
                             next_col >= 0 && next_col < heights[0].size();

            if (in_bounds && heights[next_row][next_col] >= heights[row][col]) {
                dfs(next_row, next_col, heights, reachable);
            }
        }
    }
};