#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int m, n;
vector<vector<int>> grid;
vector<vector<bool>> visited;

// Depth-First Search to find the total number of fish in a connected component of water cells
int dfs(int r, int c) {
    // Base case: out of bounds, land cell (0), or already visited
    if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == 0 || visited[r][c]) {
        return 0;
    }
    
    // Mark the current cell as visited
    visited[r][c] = true;
    
    // Catch the fish in the current cell
    int sum = grid[r][c];
    
    // Recursively visit all 4 adjacent cells and accumulate the fish
    sum += dfs(r + 1, c);
    sum += dfs(r - 1, c);
    sum += dfs(r, c + 1);
    sum += dfs(r, c - 1);
    
    return sum;
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Read the dimensions of the grid
    if (!(cin >> m >> n)) return 0;

    // Initialize the grid and visited matrix
    grid.assign(m, vector<int>(n));
    visited.assign(m, vector<bool>(n, false));

    // Read the grid values
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> grid[i][j];
        }
    }

    int max_fish = 0;
    
    // Iterate through each cell in the grid
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            // If we find an unvisited water cell, it's a new connected component
            if (grid[i][j] > 0 && !visited[i][j]) {
                // Find the total fish in this component and update the maximum
                max_fish = max(max_fish, dfs(i, j));
            }
        }
    }

    // Output the maximum number of fish that can be caught
    cout << max_fish << "\n";

    return 0;
}