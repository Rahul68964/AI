#include <iostream>
#include <vector>
using namespace std;

class MapColoring {
private:
    int vertices;
    vector<vector<int>> graph;
    vector<int> color;
    
    // Check if assigning color c to vertex v is safe
    bool isSafe(int v, int c) {
        for (int i = 0; i < vertices; i++) {
            // If there's an edge and neighbor has same color
            if (graph[v][i] && c == color[i])
                return false;
        }
        return true;
    }
    
    // Recursive utility function to solve m-coloring
    bool solve(int v, int m) {
        // Base case: all vertices are colored
        if (v == vertices)
            return true;
        
        // Try different colors for current vertex
        for (int c = 1; c <= m; c++) {
            if (isSafe(v, c)) {
                color[v] = c;
                
                // Recursively assign colors to remaining vertices
                if (solve(v + 1, m))
                    return true;
                
                // Backtrack if assignment doesn't lead to solution
                color[v] = 0;
            }
        }
        
        return false;
    }
    
public:
    MapColoring(int v) {
        vertices = v;
        graph.resize(v, vector<int>(v, 0));
        color.resize(v, 0);
    }
    
    // Add edge between two vertices
    void addEdge(int u, int v) {
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
    
    // Main function to solve the coloring problem
    bool graphColoring(int m) {
        // Initialize all colors as 0 (no color)
        for (int i = 0; i < vertices; i++)
            color[i] = 0;
        
        if (!solve(0, m)) {
            cout << "Solution does not exist with " << m << " colors" << endl;
            return false;
        }
        
        printSolution();
        return true;
    }
    
    // Print the solution
    void printSolution() {
        cout << "Solution exists! Assigned colors are:" << endl;
        for (int i = 0; i < vertices; i++)
            cout << "Vertex " << i << " --> Color " << color[i] << endl;
    }
};

int main() {
    // Create a graph with 4 vertices
    /*
        Graph structure:
        (3)---(2)
         |   / |
         |  /  |
         | /   |
        (0)---(1)
    */
    
    MapColoring graph(4);
    
    // Add edges
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(0, 3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    
    int m = 3;  // Number of colors
    cout << "Trying to color graph with " << m << " colors..." << endl;
    graph.graphColoring(m);
    
    return 0;
}
