#include <iostream>

using namespace std;

const int V = 6;

bool isSafe(int v, int adj[V][V], int color[V], int c) {
    for (int i = 0; i < V; i++) {
        if (adj[v][i] > 0 && color[i] == c)
            return false;
    }
    return true;
}

bool graphColoring(int adj[V][V], int numColors, int color[V], int v) {
    if (v == V)
        return true;

    for (int c = 1; c <= numColors; c++) {
        if (isSafe(v, adj, color, c)) {
            color[v] = c;
            if (graphColoring(adj, numColors, color, v + 1))
                return true;
            color[v] = 0;
        }
    }
    return false;
}

int main() {
    int adj[V][V] = {
        {0, 1, 0, 0, 0, 0},
        {1, 0, 1, 1, 2, 0},
        {0, 1, 0, 0, 0, 1},
        {0, 1, 0, 0, 1, 0},
        {0, 2, 0, 1, 0, 1},
        {0, 0, 1, 0, 1, 0}
    };

    int n;
    cout << "Введіть кількість кольорів n: ";
    cin >> n;

    int color[V] = {0};

    if (graphColoring(adj, n, color, 0)) {
        cout << "Граф успішно розфарбовано у " << n << " кольорів:\n";
        for (int i = 0; i < V; i++) {
            cout << "Вершина " << (i + 1) << " -> колір " << color[i] << endl;
        }
    } else {
        cout << "Розфарбувати граф у " << n << " кольорів неможливо.\n";
    }

    return 0;
}