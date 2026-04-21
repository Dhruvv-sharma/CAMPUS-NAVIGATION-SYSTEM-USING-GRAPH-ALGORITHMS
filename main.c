#include <stdio.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#define V 6   // Number of buildings

// Building names
char *names[V] = {
    "Main Gate",
    "Library",
    "Canteen",
    "Hostel",
    "Admin Block",
    "Computer Lab"
};

// Log file pointer
FILE *logFile;

// ================= GRAPH UTILS ================== //

// Function to find the vertex with the minimum distance
int minDistance(int dist[], bool visited[]) {
    int min = INT_MAX, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Print shortest path (recursive) and log it
void printPath(int parent[], int j) {
    if (parent[j] == -1) {
        printf("\033[1;33m%s\033[0m", names[j]);
        fprintf(logFile, "%s", names[j]);
        return;
    }
    printPath(parent, parent[j]);
    printf(" -> \033[1;33m%s\033[0m", names[j]);
    fprintf(logFile, " -> %s", names[j]);
}

// ================= DIJKSTRA ================== //
void dijkstra(int graph[V][V], int src, int dest) {
    int dist[V];
    bool visited[V];
    int parent[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited);
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n\033[1;34mShortest Path from %s to %s:\033[0m\n", names[src], names[dest]);
    fprintf(logFile, "Navigation from %s to %s:\n", names[src], names[dest]);

    printPath(parent, dest);

    printf("\n\033[1;32mTotal Distance = %d units\033[0m\n", dist[dest]);
    fprintf(logFile, "\nTotal Distance = %d units\n\n", dist[dest]);
}

// ================= BFS ================== //
void bfs(int graph[V][V], int start) {
    bool visited[V] = {false};
    int queue[V], front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    printf("\n\033[1;34mBFS Traversal starting from %s:\033[0m\n", names[start]);
    while (front < rear) {
        int u = queue[front++];
        printf("\033[1;33m%s\033[0m ", names[u]);

        for (int v = 0; v < V; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
    printf("\n");
}

// ================= DFS ================== //
void dfsUtil(int graph[V][V], int u, bool visited[]) {
    visited[u] = true;
    printf("\033[1;33m%s\033[0m ", names[u]);

    for (int v = 0; v < V; v++) {
        if (graph[u][v] && !visited[v]) {
            dfsUtil(graph, v, visited);
        }
    }
}

void dfs(int graph[V][V], int start) {
    bool visited[V] = {false};
    printf("\n\033[1;34mDFS Traversal starting from %s:\033[0m\n", names[start]);
    dfsUtil(graph, start, visited);
    printf("\n");
}

// ================= ASCII DISPLAYS ================== //

// Show colorful campus ASCII map
void showCampusMap() {
    printf("\n\033[1;35m==== CAMPUS MAP ====\033[0m\n\n");

    printf("  [\033[1;33m0\033[0m] \033[1;36mMain Gate\033[0m ");
    printf("----\033[1;32m2\033[0m---- ");
    printf("[\033[1;33m1\033[0m] \033[1;36mLibrary\033[0m\n");

    printf("        |                     |\n");
    printf("       \033[1;32m4\033[0m                     \033[1;32m1\033[0m\n");
    printf("        |                     |\n");

    printf("  [\033[1;33m2\033[0m] \033[1;36mCanteen\033[0m ");
    printf("----\033[1;32m3\033[0m---- ");
    printf("[\033[1;33m4\033[0m] \033[1;36mAdmin Block\033[0m\n");

    printf("                \\\033[1;32m7\033[0m\n");
    printf("                 \\\n");
    printf("                [\033[1;33m3\033[0m] \033[1;36mHostel\033[0m\n");

    printf("\n  [\033[1;33m5\033[0m] \033[1;36mComputer Lab\033[0m connected to Library (\033[1;32m2\033[0m)\n\n");
}

// Big MESS MENU displayed at program start
void messMenu() {
    system("clear"); // or "cls" for Windows
    printf("\033[1;35m================= CAMPUS MESS MENU =================\033[0m\n\n");
    printf(" MONDAY    : Rice, Dal, Paneer Curry, Salad\n");
    printf(" TUESDAY   : Chapati, Chicken Curry, Curd\n");
    printf(" WEDNESDAY : Veg Biryani, Raita, Fryums\n");
    printf(" THURSDAY  : Dosa, Sambhar, Coconut Chutney\n");
    printf(" FRIDAY    : Fried Rice, Manchurian, Ice Cream\n");
    printf(" SATURDAY  : Pasta, Garlic Bread, Soup\n");
    printf(" SUNDAY    : Special Thali (Mutton/Paneer)\n");
    printf("\n\033[1;35m====================================================\033[0m\n\n");
}

// ASCII Brochure displayed on exit
void campusBrochure() {
    printf("\033[1;34m================= CAMPUS BROCHURE =================\033[0m\n");
    printf(" Welcome to XYZ Institute of Technology\n");
    printf(" Green Campus |  Central Library |  Advanced Labs\n");
    printf(" Hostel Facilities |  Multi-Cuisine Canteen |  Sports Complex\n");
    printf("\033[1;34m===================================================\033[0m\n\n");
}

// ASCII Course List displayed on exit
void courseList() {
    printf("\033[1;32m================= AVAILABLE COURSES =================\033[0m\n");
    printf(" Computer Science & Engineering\n");
    printf(" Mechanical Engineering\n");
    printf(" Electrical Engineering\n");
    printf(" Electronics & Communication\n");
    printf(" Civil Engineering\n");
    printf(" Management Studies\n");
    printf(" Design & Arts\n");
    printf("\033[1;32m====================================================\033[0m\n\n");
}

// ================= MAIN PROGRAM ================== //
int main() {
    // Graph representation (adjacency matrix)
    int graph[V][V] = {
        {0, 2, 4, 0, 0, 0}, // Main Gate
        {2, 0, 0, 0, 1, 2}, // Library
        {4, 0, 0, 7, 3, 0}, // Canteen
        {0, 0, 7, 0, 0, 0}, // Hostel
        {0, 1, 3, 0, 0, 0}, // Admin Block
        {0, 2, 0, 0, 0, 0}  // Computer Lab
    };

    int choice, src, dest;

    // Open log file
    logFile = fopen("navigation_log.txt", "a");
    if (logFile == NULL) {
        printf("\033[1;31mError opening log file!\033[0m\n");
        return 1;
    }

    // Show Mess Menu at the start
    messMenu();

    do {
        printf("\n\033[1;36m==== Campus Navigation System ====\033[0m\n");
        printf("1. Show Campus Map\n");
        printf("2. Find Shortest Path (Dijkstra)\n");
        printf("3. BFS Traversal\n");
        printf("4. DFS Traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                showCampusMap();
                break;
            case 2:
                printf("\nAvailable Buildings:\n");
                for (int i = 0; i < V; i++) {
                    printf("%d. %s\n", i, names[i]);
                }
                printf("Enter Source Building Number: ");
                scanf("%d", &src);
                printf("Enter Destination Building Number: ");
                scanf("%d", &dest);

                if (src >= 0 && src < V && dest >= 0 && dest < V) {
                    dijkstra(graph, src, dest);
                } else {
                    printf("\033[1;31mInvalid building number!\033[0m\n");
                }
                break;
            case 3:
                printf("Enter starting node for BFS: ");
                scanf("%d", &src);
                if (src >= 0 && src < V) bfs(graph, src);
                else printf("\033[1;31mInvalid node!\033[0m\n");
                break;
            case 4:
                printf("Enter starting node for DFS: ");
                scanf("%d", &src);
                if (src >= 0 && src < V) dfs(graph, src);
                else printf("\033[1;31mInvalid node!\033[0m\n");
                break;
            case 5:
                campusBrochure();
                courseList();
                printf("\033[1;33mExiting... Thank you!\033[0m\n");
                break;
            default:
                printf("\033[1;31mInvalid Choice! Try again.\033[0m\n");
        }
    } while (choice != 5);

    fclose(logFile);
    return 0;
}
