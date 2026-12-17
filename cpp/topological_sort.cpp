/**
 * Topic 04: Topological Sorting (DFS Finish-Order vs Kahn's In-Degree BFS)
 * Student: Rohan Chivate | Roll No: 239 | USN: 01fe25BCS149
 * Course: Design and Analysis of Algorithms (26ECSC202)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <chrono>
#include <iomanip>
#include <cstdlib>

using namespace std;

// DFS helper with 3-color cycle detection (0=unvisited, 1=visiting, 2=visited)
bool dfsVisit(int u, const vector<vector<int> >& adj, vector<int>& state, stack<int>& order) {
    state[u] = 1;
    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i];
        if (state[v] == 1) return false; // Cycle detected
        if (state[v] == 0) {
            if (!dfsVisit(v, adj, state, order)) return false;
        }
    }
    state[u] = 2;
    order.push(u);
    return true;
}

vector<int> topoSortDFS(int n, const vector<vector<int> >& adj, bool& isDAG) {
    vector<int> state(n, 0);
    stack<int> order;
    isDAG = true;
    for (int i = 0; i < n; i++) {
        if (state[i] == 0) {
            if (!dfsVisit(i, adj, state, order)) {
                isDAG = false;
                return vector<int>();
            }
        }
    }
    vector<int> result;
    while (!order.empty()) {
        result.push_back(order.top());
        order.pop();
    }
    return result;
}

vector<int> topoSortKahn(int n, const vector<vector<int> >& adj, bool& isDAG) {
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) {
        for (size_t i = 0; i < adj[u].size(); i++) {
            indeg[adj[u][i]]++;
        }
    }
    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    vector<int> result;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (--indeg[v] == 0) q.push(v);
        }
    }
    isDAG = ((int)result.size() == n);
    return result;
}

void printOrder(const vector<int>& order, const char* labels[]) {
    for (size_t i = 0; i < order.size(); i++) {
        cout << labels[order[i]] << (i + 1 < order.size() ? " -> " : "");
    }
    cout << "\n";
}

int main() {
    cout << "=== Topological Sorting (Rohan Chivate, USN: 01fe25BCS149) ===\n\n";

    // Test 1: Software Build Pipeline DAG (A..F = 0..5)
    // Edges: A->C, A->D, B->D, C->E, D->E, D->F, E->F
    const char* buildLabels[] = {"A(Lexer)", "B(Config)", "C(Parser)", "D(TypeChk)", "E(CodeGen)", "F(Linker)"};
    vector<vector<int> > g1(6);
    g1[0].push_back(2); g1[0].push_back(3);
    g1[1].push_back(3);
    g1[2].push_back(4);
    g1[3].push_back(4); g1[3].push_back(5);
    g1[4].push_back(5);

    bool ok1 = false, ok2 = false;
    vector<int> dfs1 = topoSortDFS(6, g1, ok1);
    vector<int> kahn1 = topoSortKahn(6, g1, ok2);
    cout << "[Test 1] 6-Node Build Pipeline DAG\n";
    cout << "  DFS Order  : "; printOrder(dfs1, buildLabels);
    cout << "  Kahn Order : "; printOrder(kahn1, buildLabels);
    cout << "\n";

    // Test 2: Cyclic Graph (0->1, 1->2, 2->0)
    vector<vector<int> > g2(3);
    g2[0].push_back(1); g2[1].push_back(2); g2[2].push_back(0);
    bool okCycle = false;
    topoSortDFS(3, g2, okCycle);
    cout << "[Test 2] 3-Node Cyclic Dependency Check\n";
    cout << "  Valid DAG? : " << (okCycle ? "YES" : "NO (Cycle detected)") << "\n\n";

    // Test 3: Disconnected Multi-Component DAG (0->1, 2->3, 3->4)
    const char* taskLabels[] = {"T0", "T1", "T2", "T3", "T4"};
    vector<vector<int> > g3(5);
    g3[0].push_back(1);
    g3[2].push_back(3);
    g3[3].push_back(4);
    bool ok3 = false;
    vector<int> dfs3 = topoSortDFS(5, g3, ok3);
    cout << "[Test 3] Disconnected 5-Task DAG\n";
    cout << "  DFS Order  : "; printOrder(dfs3, taskLabels);
    cout << "\n";

    // Benchmark on random sparse DAGs (E ~ 4*V)
    cout << "[Benchmark] DFS vs Kahn's Topological Sort on Random DAGs\n";
    cout << left << setw(10) << "Vertices" << setw(12) << "Edges" << setw(16) << "DFS (ms)" << "Kahn (ms)\n";
    cout << string(52, '-') << "\n";

    int vSizes[] = {1000, 5000, 10000, 25000, 50000};
    srand(99);
    for (int idx = 0; idx < 5; idx++) {
        int V = vSizes[idx];
        vector<vector<int> > dag(V);
        int E = 0;
        for (int u = 0; u < V - 1; u++) {
            for (int k = 0; k < 4; k++) {
                int v = u + 1 + (rand() % min(50, V - u - 1));
                dag[u].push_back(v);
                E++;
            }
        }

        bool dOk = false, kOk = false;
        auto t1 = chrono::high_resolution_clock::now();
        topoSortDFS(V, dag, dOk);
        auto t2 = chrono::high_resolution_clock::now();
        double dfsMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        topoSortKahn(V, dag, kOk);
        auto t4 = chrono::high_resolution_clock::now();
        double kahnMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << V << setw(12) << E
             << setw(16) << fixed << setprecision(3) << dfsMs
             << fixed << setprecision(3) << kahnMs << "\n";
    }

    return 0;
}
