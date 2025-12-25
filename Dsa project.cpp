#include <iostream>
using namespace std;
#define N 6
int graph[N][N] ={
    {0,1,0,0,0,0},
    {1,0,1,0,0,0},
    {0,1,0,1,1,0},
    {0,0,1,0,0,1},
    {0,0,1,0,0,1},
    {0,0,0,1,1,0}
};

string blocks[N] = {
    "Gate", "Admin", "Library", "Cafeteria", "Lab", "Hostel"
};

void DFS(int start, int visited[]) {
    visited[start] = 1;
    cout << blocks[start] << " ";

    for(int i = 0; i < N; i++) {
        if(graph[start][i] == 1 && visited[i] == 0) {
            DFS(i, visited);
        }
    }
}

void BFS(int start, int end) {
    int visited[N] = {0};
    int parent[N];
    int queue[20];
    int front = 0, rear = 0;

    for(int i = 0; i < N; i++)
        parent[i] = -1;

    queue[rear++] = start;
    visited[start] = 1;

    while(front < rear) {
        int current = queue[front++];

        for(int i = 0; i < N; i++) {
            if(graph[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if(!visited[end]) {
        cout << "No path found!\n";
        return;
    }

    int path[20], count = 0;
    int v = end;

    while(v != -1) {
        path[count++] = v;
        v = parent[v];
    }

    cout << "Shortest Path:\n";
    for(int i = count - 1; i >= 0; i--) {
        cout << blocks[path[i]];
        if(i != 0) cout << " -> ";
    }
    cout << endl;
}

int main() {
    int choice;

    while(true) {
        cout << "\n--- Campus Navigation System ---\n";
        cout << "0 Gate\n1 Admin\n2 Library\n3 Cafeteria\n4 Lab\n5 Hostel\n";
        cout << "1. Show all reachable locations (DFS)\n";
        cout << "2. Find shortest path (BFS)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if(!(cin >> choice)) {
            cout << "Invalid input! Try again.\n";
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }

        if(choice == 0) {
            cout << "Program terminated.\n";
            break;
        }

        else if(choice == 1) {
            int start, visited[N] = {0};
            cout << "Enter starting block number: ";

            if(!(cin >> start) || start < 0 || start >= N) {
                cout << "Invalid block number!\n";
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }

            cout << "Reachable locations:\n";
            DFS(start, visited);
            cout << endl;
        }

        else if(choice == 2) {
            int start, end;
            cout << "Enter start block number: ";

            if(!(cin >> start) || start < 0 || start >= N) {
                cout << "Invalid block number!\n";
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }

            cout << "Enter destination block number: ";

            if(!(cin >> end) || end < 0 || end >= N) {
                cout << "Invalid block number!\n";
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }

            BFS(start, end);
        }

        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}

