
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

bool cmp(Edge a, Edge b) {
    return a.w < b.w;
}

int find(int x, vector<int>& parent) {
    if (parent[x] == x)
        return x;
    return parent[x] = find(parent[x], parent);
}

int main() {
    int n, m;
    cout << "Enter vertices and edges: ";
    cin >> n >> m;

    vector<Edge> edges(m);

    cout << "Enter u, v and weight:\n";
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end(), cmp);

    vector<int> parent(n);
    for (int i = 0; i < n; i++)
        parent[i] = i;

    int total = 0, count = 0;

    cout << "\nMST Edges:\n";

    for (int i = 0; i < m; i++) {
        int u = find(edges[i].u, parent);
        int v = find(edges[i].v, parent);

        if (u != v) {
            cout << edges[i].u << " - " << edges[i].v
                 << " : " << edges[i].w << endl;

            parent[u] = v;
            total += edges[i].w;
            count++;
        }

        if (count == n - 1)
            break;
    }

    if (count != n - 1) {
        cout << "Graph is disconnected!\n";
    }
    else {
        cout << "Total cost: " << total << endl;
    }

    return 0;
}


