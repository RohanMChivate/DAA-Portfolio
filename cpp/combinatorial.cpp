/**
 * Topic 03: Combinatorial Generation (Power Set, k-Combinations, Permutations)
 * Student: Rohan Chivate | Roll No: 239 | USN: 01fe25BCS149
 * Course: Design and Analysis of Algorithms (26ECSC202)
 */

#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <algorithm>

using namespace std;

// 1. Power Set via Bitmasking (iterative, 0 to 2^n - 1)
void generatePowerSetBitmask(const vector<string>& items, bool printOut) {
    int n = items.size();
    long long total = 1LL << n;
    for (long long mask = 0; mask < total; mask++) {
        if (printOut) {
            cout << "  { ";
            for (int bit = 0; bit < n; bit++) {
                if (mask & (1LL << bit)) {
                    cout << items[bit] << " ";
                }
            }
            cout << "}\n";
        }
    }
}

// 2. k-Combinations via Backtracking
void combineHelper(const vector<string>& items, int start, int k, vector<string>& chosen, long long& count, bool printOut) {
    if ((int)chosen.size() == k) {
        count++;
        if (printOut) {
            cout << "  ( ";
            for (size_t i = 0; i < chosen.size(); i++) cout << chosen[i] << " ";
            cout << ")\n";
        }
        return;
    }
    for (int i = start; i <= (int)items.size() - (k - (int)chosen.size()); i++) {
        chosen.push_back(items[i]);
        combineHelper(items, i + 1, k, chosen, count, printOut);
        chosen.pop_back();
    }
}

// 3. Permutations via Swap Recursion
void permuteSwap(vector<string>& items, int idx, long long& count, bool printOut) {
    if (idx == (int)items.size()) {
        count++;
        if (printOut) {
            cout << "  [ ";
            for (size_t i = 0; i < items.size(); i++) cout << items[i] << " ";
            cout << "]\n";
        }
        return;
    }
    for (int i = idx; i < (int)items.size(); i++) {
        swap(items[idx], items[i]);
        permuteSwap(items, idx + 1, count, printOut);
        swap(items[idx], items[i]);
    }
}

int main() {
    cout << "=== Combinatorial Generation (Rohan Chivate, USN: 01fe25BCS149) ===\n\n";

    // Sample 1: Power Set of {P, Q, R}
    vector<string> set1 = {"P", "Q", "R"};
    cout << "[Test 1] Power Set of {P, Q, R} (8 subsets):\n";
    generatePowerSetBitmask(set1, true);
    cout << "\n";

    // Sample 2: 2-Combinations of {10, 20, 30, 40}
    vector<string> set2 = {"10", "20", "30", "40"};
    vector<string> chosen;
    long long combCount = 0;
    cout << "[Test 2] 2-Combinations of {10, 20, 30, 40} (C(4,2) = 6):\n";
    combineHelper(set2, 0, 2, chosen, combCount, true);
    cout << "\n";

    // Sample 3: Permutations of {w, x, y}
    vector<string> set3 = {"w", "x", "y"};
    long long permCount = 0;
    cout << "[Test 3] Permutations of {w, x, y} (3! = 6):\n";
    permuteSwap(set3, 0, permCount, true);
    cout << "\n";

    // Benchmark across n
    cout << "[Benchmark] Growth of Power Set (2^n), Combinations C(n, n/2), Permutations (n!)\n";
    cout << left << setw(8) << "n" << setw(18) << "PowerSet (ms)" << setw(20) << "C(n,n/2) (ms)" << "Permutations (ms)\n";
    cout << string(64, '-') << "\n";

    int benchN[] = {6, 8, 9, 10, 11};
    for (int idx = 0; idx < 5; idx++) {
        int n = benchN[idx];
        vector<string> pool(n);
        for (int i = 0; i < n; i++) pool[i] = "E" + to_string(i);

        auto t1 = chrono::high_resolution_clock::now();
        generatePowerSetBitmask(pool, false);
        auto t2 = chrono::high_resolution_clock::now();
        double psMs = chrono::duration<double, milli>(t2 - t1).count();

        chosen.clear();
        long long cCnt = 0;
        auto t3 = chrono::high_resolution_clock::now();
        combineHelper(pool, 0, n / 2, chosen, cCnt, false);
        auto t4 = chrono::high_resolution_clock::now();
        double combMs = chrono::duration<double, milli>(t4 - t3).count();

        long long pCnt = 0;
        auto t5 = chrono::high_resolution_clock::now();
        permuteSwap(pool, 0, pCnt, false);
        auto t6 = chrono::high_resolution_clock::now();
        double permMs = chrono::duration<double, milli>(t6 - t5).count();

        cout << left << setw(8) << n
             << setw(18) << fixed << setprecision(4) << psMs
             << setw(20) << fixed << setprecision(4) << combMs
             << fixed << setprecision(4) << permMs << "\n";
    }

    return 0;
}
