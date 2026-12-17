/**
 * Topic 05: Skip List vs Binary Search Tree (Insert & Search Benchmark)
 * Student: Rohan Chivate | Roll No: 239 | USN: 01fe25BCS149
 * Course: Design and Analysis of Algorithms (26ECSC202)
 */

#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cstdlib>
#include <climits>

using namespace std;

struct SkipNode {
    int key;
    vector<SkipNode*> forward;
    SkipNode(int k, int level) : key(k), forward(level + 1, NULL) {}
};

class SkipList {
    int maxLevel;
    double prob;
    int currentLevel;
    SkipNode* header;

    int randomLevel() {
        int lvl = 0;
        while (((double)rand() / RAND_MAX) < prob && lvl < maxLevel) {
            lvl++;
        }
        return lvl;
    }

public:
    SkipList(int maxL = 16, double p = 0.5) : maxLevel(maxL), prob(p), currentLevel(0) {
        header = new SkipNode(INT_MIN, maxLevel);
    }

    ~SkipList() {
        SkipNode* cur = header;
        while (cur) {
            SkipNode* nxt = cur->forward[0];
            delete cur;
            cur = nxt;
        }
    }

    void insert(int key) {
        vector<SkipNode*> update(maxLevel + 1, NULL);
        SkipNode* cur = header;

        for (int i = currentLevel; i >= 0; i--) {
            while (cur->forward[i] != NULL && cur->forward[i]->key < key) {
                cur = cur->forward[i];
            }
            update[i] = cur;
        }
        cur = cur->forward[0];

        if (cur == NULL || cur->key != key) {
            int rLevel = randomLevel();
            if (rLevel > currentLevel) {
                for (int i = currentLevel + 1; i <= rLevel; i++) {
                    update[i] = header;
                }
                currentLevel = rLevel;
            }
            SkipNode* newNode = new SkipNode(key, rLevel);
            for (int i = 0; i <= rLevel; i++) {
                newNode->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = newNode;
            }
        }
    }

    bool search(int key) const {
        SkipNode* cur = header;
        for (int i = currentLevel; i >= 0; i--) {
            while (cur->forward[i] != NULL && cur->forward[i]->key < key) {
                cur = cur->forward[i];
            }
        }
        cur = cur->forward[0];
        return (cur != NULL && cur->key == key);
    }

    bool remove(int key) {
        vector<SkipNode*> update(maxLevel + 1, NULL);
        SkipNode* cur = header;
        for (int i = currentLevel; i >= 0; i--) {
            while (cur->forward[i] != NULL && cur->forward[i]->key < key) {
                cur = cur->forward[i];
            }
            update[i] = cur;
        }
        cur = cur->forward[0];
        if (cur == NULL || cur->key != key) return false;

        for (int i = 0; i <= currentLevel; i++) {
            if (update[i]->forward[i] != cur) break;
            update[i]->forward[i] = cur->forward[i];
        }
        delete cur;
        while (currentLevel > 0 && header->forward[currentLevel] == NULL) {
            currentLevel--;
        }
        return true;
    }

    void printLevels() const {
        for (int i = currentLevel; i >= 0; i--) {
            cout << "  Level " << i << ": ";
            SkipNode* node = header->forward[i];
            while (node != NULL) {
                cout << node->key << (node->forward[i] ? " -> " : "");
                node = node->forward[i];
            }
            cout << "\n";
        }
    }
};

// Simple iterative BST for comparison
struct BSTNode {
    int key;
    BSTNode *left, *right;
    BSTNode(int k) : key(k), left(NULL), right(NULL) {}
};

void bstInsert(BSTNode*& root, int key) {
    if (!root) { root = new BSTNode(key); return; }
    BSTNode* cur = root;
    while (true) {
        if (key < cur->key) {
            if (!cur->left) { cur->left = new BSTNode(key); return; }
            cur = cur->left;
        } else if (key > cur->key) {
            if (!cur->right) { cur->right = new BSTNode(key); return; }
            cur = cur->right;
        } else return;
    }
}

bool bstSearch(BSTNode* root, int key) {
    while (root) {
        if (key == root->key) return true;
        root = (key < root->key) ? root->left : root->right;
    }
    return false;
}

int main() {
    cout << "=== Skip List Operations (Rohan Chivate, USN: 01fe25BCS149) ===\n\n";
    srand(239);

    SkipList sl(16, 0.5);
    int keys[] = {5, 12, 19, 27, 34, 48, 56, 63};
    for (int i = 0; i < 8; i++) sl.insert(keys[i]);

    cout << "[Test 1] Multi-level Skip List after inserting {5, 12, 19, 27, 34, 48, 56, 63}:\n";
    sl.printLevels();
    cout << "\n";

    cout << "[Test 2] Search queries:\n";
    cout << "  Search 27: " << (sl.search(27) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "  Search 40: " << (sl.search(40) ? "FOUND" : "NOT FOUND") << "\n\n";

    cout << "[Test 3] Delete key 27 and re-search:\n";
    cout << "  Removed 27? " << (sl.remove(27) ? "YES" : "NO") << "\n";
    cout << "  Search 27 : " << (sl.search(27) ? "FOUND" : "NOT FOUND") << "\n\n";

    // Benchmark Skip List vs BST on random keys
    cout << "[Benchmark] Skip List vs BST (Insert + Search n random keys)\n";
    cout << left << setw(10) << "n" << setw(20) << "SkipList (ms)" << "BST (ms)\n";
    cout << string(44, '-') << "\n";

    int sizes[] = {1000, 5000, 10000, 25000, 50000};
    for (int idx = 0; idx < 5; idx++) {
        int n = sizes[idx];
        vector<int> data(n);
        for (int i = 0; i < n; i++) data[i] = rand() % (n * 10);

        SkipList benchSL(18, 0.5);
        auto t1 = chrono::high_resolution_clock::now();
        for (int i = 0; i < n; i++) benchSL.insert(data[i]);
        for (int i = 0; i < n; i++) benchSL.search(data[i]);
        auto t2 = chrono::high_resolution_clock::now();
        double slMs = chrono::duration<double, milli>(t2 - t1).count();

        BSTNode* root = NULL;
        auto t3 = chrono::high_resolution_clock::now();
        for (int i = 0; i < n; i++) bstInsert(root, data[i]);
        for (int i = 0; i < n; i++) bstSearch(root, data[i]);
        auto t4 = chrono::high_resolution_clock::now();
        double bstMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << setw(20) << fixed << setprecision(3) << slMs
             << fixed << setprecision(3) << bstMs << "\n";
    }

    return 0;
}
