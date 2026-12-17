/**
 * Topic 07: Travelling Salesperson Problem (Branch & Bound vs Brute Force)
 * Student: Rohan Chivate | Roll No: 239 | USN: 01fe25BCS149
 * Course: Design and Analysis of Algorithms (26ECSC202)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <climits>
#include <cstdlib>

using namespace std;

const int INF = 1000000000;

struct TSPNode {
    vector<vector<int> > reduced;
    vector<int> path;
    int cost;
    int vertex;
    int level;

    bool operator>(const TSPNode& other) const {
        return cost > other.cost;
    }
};

int reduceMatrix(vector<vector<int> >& mat, int n) {
    int reduction = 0;
    // Row reduction
    for (int i = 0; i < n; i++) {
        int rMin = INF;
        for (int j = 0; j < n; j++) rMin = min(rMin, mat[i][j]);
        if (rMin != INF && rMin > 0) {
            reduction += rMin;
            for (int j = 0; j < n; j++) {
                if (mat[i][j] != INF) mat[i][j] -= rMin;
            }
        }
    }
    // Column reduction
    for (int j = 0; j < n; j++) {
        int cMin = INF;
        for (int i = 0; i < n; i++) cMin = min(cMin, mat[i][j]);
        if (cMin != INF && cMin > 0) {
            reduction += cMin;
            for (int i = 0; i < n; i++) {
                if (mat[i][j] != INF) mat[i][j] -= cMin;
            }
        }
    }
    return reduction;
}

pair<int, vector<int> > tspBranchAndBound(const vector<vector<int> >& costMat) {
    int n = costMat.size();
    priority_queue<TSPNode, vector<TSPNode>, greater<TSPNode> > pq;

    TSPNode root;
    root.reduced = costMat;
    root.cost = reduceMatrix(root.reduced, n);
    root.vertex = 0;
    root.level = 0;
    root.path.push_back(0);
    pq.push(root);

    int bestCost = INF;
    vector<int> bestPath;

    while (!pq.empty()) {
        TSPNode cur = pq.top();
        pq.pop();

        if (cur.cost >= bestCost) continue;

        if (cur.level == n - 1) {
            if (costMat[cur.vertex][0] != INF && cur.cost < bestCost) {
                bestCost = cur.cost;
                bestPath = cur.path;
                bestPath.push_back(0);
            }
            continue;
        }

        for (int nxt = 0; nxt < n; nxt++) {
            if (cur.reduced[cur.vertex][nxt] == INF) continue;

            TSPNode child;
            child.reduced = cur.reduced;
            for (int k = 0; k < n; k++) {
                child.reduced[cur.vertex][k] = INF;
                child.reduced[k][nxt] = INF;
            }
            child.reduced[nxt][0] = INF;

            int edgeCost = cur.reduced[cur.vertex][nxt];
            child.cost = cur.cost + edgeCost + reduceMatrix(child.reduced, n);
            child.vertex = nxt;
            child.level = cur.level + 1;
            child.path = cur.path;
            child.path.push_back(nxt);

            if (child.cost < bestCost) pq.push(child);
        }
    }
    return make_pair(bestCost, bestPath);
}

int tspBruteForce(const vector<vector<int> >& costMat) {
    int n = costMat.size();
    vector<int> perm;
    for (int i = 1; i < n; i++) perm.push_back(i);

    int best = INF;
    do {
        int curCost = 0;
        int u = 0;
        bool valid = true;
        for (size_t i = 0; i < perm.size(); i++) {
            if (costMat[u][perm[i]] == INF) { valid = false; break; }
            curCost += costMat[u][perm[i]];
            u = perm[i];
        }
        if (valid && costMat[u][0] != INF) {
            best = min(best, curCost + costMat[u][0]);
        }
    } while (next_permutation(perm.begin(), perm.end()));
    return best;
}

void printTour(const string& label, const pair<int, vector<int> >& res, const char* names[]) {
    cout << label << "\n  Optimal Cost: " << res.first << "\n  Tour        : ";
    for (size_t i = 0; i < res.second.size(); i++) {
        cout << names[res.second[i]] << (i + 1 < res.second.size() ? " -> " : "");
    }
    cout << "\n\n";
}

int main() {
    cout << "=== Travelling Salesperson Problem: Branch & Bound (Rohan Chivate, USN: 01fe25BCS149) ===\n\n";

    const char* cities[] = {"P", "Q", "R", "S", "T", "U"};

    // Test 1: 4-City Cost Matrix (P, Q, R, S)
    vector<vector<int> > m4 = {
        {INF, 12, 18, 22},
        {12, INF, 15, 9},
        {18, 15, INF, 14},
        {22, 9, 14, INF}
    };
    printTour("[Test 1] 4-City Symmetric TSP (P, Q, R, S)", tspBranchAndBound(m4), cities);

    // Test 2: 5-City Asymmetric Cost Matrix (P, Q, R, S, T)
    vector<vector<int> > m5 = {
        {INF, 20, 30, 10, 11},
        {15, INF, 16, 4, 2},
        {3, 5, INF, 2, 4},
        {19, 6, 18, INF, 3},
        {16, 4, 7, 16, INF}
    };
    printTour("[Test 2] 5-City Asymmetric TSP (P..T)", tspBranchAndBound(m5), cities);

    // Test 3: 6-City Cost Matrix (P..U)
    vector<vector<int> > m6 = {
        {INF, 8, 14, 21, 17, 12},
        {8, INF, 9, 16, 20, 11},
        {14, 9, INF, 7, 13, 19},
        {21, 16, 7, INF, 6, 15},
        {17, 20, 13, 6, INF, 10},
        {12, 11, 19, 15, 10, INF}
    };
    printTour("[Test 3] 6-City TSP (P..U)", tspBranchAndBound(m6), cities);

    // Benchmark Branch & Bound vs Brute Force for n = 5..10
    cout << "[Benchmark] Branch & Bound vs Brute Force TSP\n";
    cout << left << setw(10) << "Cities" << setw(20) << "Branch&Bound (ms)" << "Brute Force (ms)\n";
    cout << string(48, '-') << "\n";

    srand(202);
    for (int n = 5; n <= 10; n++) {
        vector<vector<int> > mat(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j) mat[i][j] = 5 + (rand() % 45);
            }
        }

        auto t1 = chrono::high_resolution_clock::now();
        pair<int, vector<int> > bnb = tspBranchAndBound(mat);
        auto t2 = chrono::high_resolution_clock::now();
        double bnbMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        int bf = tspBruteForce(mat);
        auto t4 = chrono::high_resolution_clock::now();
        double bfMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << setw(20) << fixed << setprecision(3) << bnbMs
             << fixed << setprecision(3) << bfMs
             << (bnb.first == bf ? "" : " (MISMATCH!)") << "\n";
    }

    return 0;
}
