/**
 * Topic 06: Boyer-Moore String Matching vs Brute Force
 * Student: Rohan Chivate | Roll No: 239 | USN: 01fe25BCS149
 * Course: Design and Analysis of Algorithms (26ECSC202)
 */

#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

using namespace std;

// Build Bad-Character last-occurrence table for ASCII
vector<int> buildBadChar(const string& pat) {
    vector<int> badChar(256, -1);
    for (int i = 0; i < (int)pat.size(); i++) {
        badChar[(unsigned char)pat[i]] = i;
    }
    return badChar;
}

// Build Good-Suffix shift table
vector<int> buildGoodSuffix(const string& pat) {
    int m = pat.size();
    vector<int> shift(m + 1, m);
    vector<int> border(m + 1, 0);

    int i = m, j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && pat[i - 1] != pat[j - 1]) {
            if (shift[j] == m) shift[j] = j - i;
            j = border[j];
        }
        i--; j--;
        border[i] = j;
    }
    j = border[0];
    for (i = 0; i <= m; i++) {
        if (shift[i] == m) shift[i] = j;
        if (i == j) j = border[j];
    }
    return shift;
}

vector<int> boyerMooreSearch(const string& text, const string& pat) {
    vector<int> matches;
    int n = text.size(), m = pat.size();
    if (m == 0 || m > n) return matches;

    vector<int> badChar = buildBadChar(pat);
    vector<int> goodSuffix = buildGoodSuffix(pat);

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == text[s + j]) {
            j--;
        }
        if (j < 0) {
            matches.push_back(s);
            s += goodSuffix[0];
        } else {
            int bcShift = j - badChar[(unsigned char)text[s + j]];
            int gsShift = goodSuffix[j + 1];
            s += max(1, max(bcShift, gsShift));
        }
    }
    return matches;
}

vector<int> bruteForceSearch(const string& text, const string& pat) {
    vector<int> matches;
    int n = text.size(), m = pat.size();
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) j++;
        if (j == m) matches.push_back(i);
    }
    return matches;
}

void printMatches(const string& label, const string& text, const string& pat) {
    vector<int> pos = boyerMooreSearch(text, pat);
    cout << label << "\n  Text   : " << text << "\n  Pattern: " << pat << "\n  Indices: ";
    if (pos.empty()) cout << "None";
    for (size_t i = 0; i < pos.size(); i++) cout << pos[i] << (i + 1 < pos.size() ? ", " : "");
    cout << "\n\n";
}

int main() {
    cout << "=== Boyer-Moore String Matching (Rohan Chivate, USN: 01fe25BCS149) ===\n\n";

    printMatches("[Test 1] DNA Motif Search", "ATCGCTAGCTTAGCTAGCGCTAGC", "GCTAGC");
    printMatches("[Test 2] Keyword Search", "DESIGN_AND_ANALYSIS_OF_ALGORITHMS", "ALGORITHM");
    printMatches("[Test 3] Missing Pattern", "KLE_TECHNOLOGICAL_UNIVERSITY", "SYSTEMS");

    // Benchmark Boyer-Moore vs Brute Force on large random DNA/alpha texts
    cout << "[Benchmark] Boyer-Moore vs Brute Force (Pattern length m = 12)\n";
    cout << left << setw(12) << "Text Len" << setw(18) << "Boyer-Moore (ms)" << "Brute Force (ms)\n";
    cout << string(48, '-') << "\n";

    int lengths[] = {50000, 100000, 250000, 500000, 1000000};
    srand(149);
    const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int idx = 0; idx < 5; idx++) {
        int n = lengths[idx];
        string txt(n, 'A');
        for (int i = 0; i < n; i++) txt[i] = alphabet[rand() % 26];
        string pat = "QUANTUMSHIFT";

        auto t1 = chrono::high_resolution_clock::now();
        vector<int> bm = boyerMooreSearch(txt, pat);
        auto t2 = chrono::high_resolution_clock::now();
        double bmMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        vector<int> bf = bruteForceSearch(txt, pat);
        auto t4 = chrono::high_resolution_clock::now();
        double bfMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(12) << n
             << setw(18) << fixed << setprecision(3) << bmMs
             << fixed << setprecision(3) << bfMs << "\n";
    }

    return 0;
}
