//goal: return the number of islands 
//an island is defined as a 1 surrounded by water which are 0s
//
//implementation: we can use a dfs search here, everytime we see 
//a 1 we can call a recursive dfs function that checks all 4 directions
//and then deletes that island value so that we don't go over it again, 
//once the dfs finishes then we can increment the island counter and 
//continue iterating over the grid till we find another island.
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
       int total_rows = grid.size();
       int total_cols = grid[0].size();
       int result = 0;

       //loop through the grid
       for(int i = 0; i < total_rows; i++){
           for(int j = 0; j < total_cols; j++){
               //check if we are on an island
               if(grid[i][j] == '1'){
                   //increment the counter and call the dfs function
                   result++;
                   dfs(i, j, total_rows, total_cols, grid);
               }
           }
       }
       return result;
    }

private:
    void dfs(int row, int col, int total_rows, int total_cols, std::vector<std::vector<char>>& grid){
        //check if we are in bounds and the value is not a 1
        if (row < 0 || row >= total_rows || col < 0 || col >= total_cols || grid[row][col] != '1'){
            return;
        }
        //set the current position to 0 and call dfs on the 4 directions
        else {
            grid[row][col] = '0';
            dfs(row - 1, col, total_rows, total_cols, grid);
            dfs(row + 1, col, total_rows, total_cols, grid);
            dfs(row, col - 1, total_rows, total_cols, grid);
            dfs(row, col + 1, total_rows, total_cols, grid);
        }
    }
};