#include <iostream>
#include <set>
#include <vector>
using namespace std;

int grid[10][10];
int dr[] = {-1, 0, 1, 0}; // up, right, down, left
int dc[] = {0, 1, 0, -1};

// Right-hand rule: for each direction, the priority order
int rightHandPriority[4][4] = {
    {1, 0, 3, 2}, // UP: right, straight, left, back
    {2, 1, 0, 3}, // RIGHT: down, straight, up, back
    {3, 2, 1, 0}, // DOWN: left, straight, right, back
    {0, 3, 2, 1}  // LEFT: up, straight, down, back
};

int main() {
    int startR = -1, startC = -1;
    
    // Read the grid
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 4) {
                startR = i;
                startC = j;
                grid[i][j] = 1; // Treat starting position as empty
            }
        }
    }
    
    int r = startR, c = startC;
    int dir = 0; // Start moving UP
    int score = 0;
    set<tuple<int, int, int>> visited; // (row, col, direction)
    
    while (true) {
        // Check for loop
        if (visited.count({r, c, dir})) {
            cout << "Silly Pacman" << endl;
            return 0;
        }
        visited.insert({r, c, dir});
        
        // Try to find next valid move using right-hand rule
        int nextDir = -1;
        int nextR = -1, nextC = -1;
        
        for (int i = 0; i < 4; i++) {
            int tryDir = rightHandPriority[dir][i];
            int nr = r + dr[tryDir];
            int nc = c + dc[tryDir];
            
            // Check if the next position is valid (not wall and within bounds)
            if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && grid[nr][nc] != 0) {
                nextDir = tryDir;
                nextR = nr;
                nextC = nc;
                break;
            }
        }
        
        // If no valid move found, we're stuck (shouldn't happen with valid input)
        if (nextDir == -1) {
            break;
        }
        
        // Move to next position
        r = nextR;
        c = nextC;
        dir = nextDir;
        
        // Check what's at this position
        if (grid[r][c] == 3) {
            // Hit a ghost
            score -= 500;
            break;
        } else if (grid[r][c] == 2) {
            // Eat a bean
            score += 2;
            grid[r][c] = 1; // Bean is consumed
        }
    }
    
    cout << score << endl;
    return 0;
}
