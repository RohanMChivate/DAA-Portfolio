/**
 * Topic 02: Strassen's Matrix Multiplication vs Standard Cubic Multiplication
 * Student: Rohan Chivate | Roll No: 239 | USN: 01fe25BCS149
 * Course: Design and Analysis of Algorithms (26ECSC202)
 */

#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cstdlib>

using namespace std;

typedef vector<vector<long long> > Matrix;

Matrix makeMatrix(int n) {
    return Matrix(n, vector<long long>(n, 0));
}

void printMatrix(const Matrix& mat, const string& label) {
    cout << label << " (" << mat.size() << "x" << mat.size() << "):\n";
    for (size_t i = 0; i < mat.size(); i++) {
        cout << "  ";
        for (size_t j = 0; j < mat[i].size(); j++) {
            cout << setw(6) << mat[i][j] << " ";
        }
        cout << "\n";
    }
}

Matrix addMat(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix R = makeMatrix(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            R[i][j] = A[i][j] + B[i][j];
    return R;
}

Matrix subMat(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix R = makeMatrix(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            R[i][j] = A[i][j] - B[i][j];
    return R;
}

// Standard O(n^3) matrix multiplication
Matrix standardMultiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C = makeMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            long long aik = A[i][k];
            for (int j = 0; j < n; j++) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    return C;
}

// Strassen recursive multiplication (supports power-of-2 sizes; pads if needed)
Matrix strassenCore(const Matrix& A, const Matrix& B) {
    int n = A.size();
    if (n <= 32) {
        // Base threshold for practical speed; set to 1 for pure recursion
        if (n == 1) {
            Matrix C = makeMatrix(1);
            C[0][0] = A[0][0] * B[0][0];
            return C;
        }
    }
    if (n == 2) {
        long long a11 = A[0][0], a12 = A[0][1], a21 = A[1][0], a22 = A[1][1];
        long long b11 = B[0][0], b12 = B[0][1], b21 = B[1][0], b22 = B[1][1];

        long long P1 = (a11 + a22) * (b11 + b22);
        long long P2 = (a21 + a22) * b11;
        long long P3 = a11 * (b12 - b22);
        long long P4 = a22 * (b21 - b11);
        long long P5 = (a11 + a12) * b22;
        long long P6 = (a21 - a11) * (b11 + b12);
        long long P7 = (a12 - a22) * (b21 + b22);

        Matrix C = makeMatrix(2);
        C[0][0] = P1 + P4 - P5 + P7;
        C[0][1] = P3 + P5;
        C[1][0] = P2 + P4;
        C[1][1] = P1 - P2 + P3 + P6;
        return C;
    }

    int half = n / 2;
    Matrix A11 = makeMatrix(half), A12 = makeMatrix(half);
    Matrix A21 = makeMatrix(half), A22 = makeMatrix(half);
    Matrix B11 = makeMatrix(half), B12 = makeMatrix(half);
    Matrix B21 = makeMatrix(half), B22 = makeMatrix(half);

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + half];
            A21[i][j] = A[i + half][j];
            A22[i][j] = A[i + half][j + half];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + half];
            B21[i][j] = B[i + half][j];
            B22[i][j] = B[i + half][j + half];
        }
    }

    // 7 Strassen products P1..P7
    Matrix P1 = strassenCore(addMat(A11, A22), addMat(B11, B22));
    Matrix P2 = strassenCore(addMat(A21, A22), B11);
    Matrix P3 = strassenCore(A11, subMat(B12, B22));
    Matrix P4 = strassenCore(A22, subMat(B21, B11));
    Matrix P5 = strassenCore(addMat(A11, A12), B22);
    Matrix P6 = strassenCore(subMat(A21, A11), addMat(B11, B12));
    Matrix P7 = strassenCore(subMat(A12, A22), addMat(B21, B22));

    Matrix C11 = addMat(subMat(addMat(P1, P4), P5), P7);
    Matrix C12 = addMat(P3, P5);
    Matrix C21 = addMat(P2, P4);
    Matrix C22 = addMat(subMat(addMat(P1, P3), P2), P6);

    Matrix C = makeMatrix(n);
    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            C[i][j] = C11[i][j];
            C[i][j + half] = C12[i][j];
            C[i + half][j] = C21[i][j];
            C[i + half][j + half] = C22[i][j];
        }
    }
    return C;
}

Matrix strassenMultiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    int m = 1;
    while (m < n) m *= 2;
    if (m == n) return strassenCore(A, B);

    Matrix padA = makeMatrix(m), padB = makeMatrix(m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            padA[i][j] = A[i][j];
            padB[i][j] = B[i][j];
        }
    }
    Matrix padC = strassenCore(padA, padB);
    Matrix C = makeMatrix(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = padC[i][j];
    return C;
}

bool matricesEqual(const Matrix& X, const Matrix& Y) {
    for (size_t i = 0; i < X.size(); i++)
        for (size_t j = 0; j < X[i].size(); j++)
            if (X[i][j] != Y[i][j]) return false;
    return true;
}

int main() {
    cout << "=== Strassen's Matrix Multiplication (Rohan Chivate, USN: 01fe25BCS149) ===\n\n";

    // Sample Test 1: 2x2 matrices
    Matrix A2 = {{3, 5}, {2, 7}};
    Matrix B2 = {{4, 1}, {6, 2}};
    Matrix C2 = strassenMultiply(A2, B2);
    cout << "[Test 1] 2x2 Multiplication\n";
    printMatrix(C2, "Result A2 x B2");
    cout << "Matches Standard: " << (matricesEqual(C2, standardMultiply(A2, B2)) ? "YES" : "NO") << "\n\n";

    // Sample Test 2: 3x3 matrices (tests power-of-2 padding)
    Matrix A3 = {{1, 2, 0}, {3, -1, 4}, {2, 5, 1}};
    Matrix B3 = {{2, 0, 1}, {1, 3, -2}, {4, 1, 2}};
    Matrix C3 = strassenMultiply(A3, B3);
    cout << "[Test 2] 3x3 Multiplication (with zero-padding to 4x4)\n";
    printMatrix(C3, "Result A3 x B3");
    cout << "Matches Standard: " << (matricesEqual(C3, standardMultiply(A3, B3)) ? "YES" : "NO") << "\n\n";

    // Sample Test 3: 4x4 matrices
    Matrix A4 = {{2, 1, 3, 0}, {4, 2, 1, 5}, {0, 3, 2, 1}, {1, 4, 0, 2}};
    Matrix B4 = {{1, 0, 2, 3}, {3, 1, 0, 2}, {2, 4, 1, 0}, {0, 2, 3, 1}};
    Matrix C4 = strassenMultiply(A4, B4);
    cout << "[Test 3] 4x4 Multiplication\n";
    printMatrix(C4, "Result A4 x B4");
    cout << "Matches Standard: " << (matricesEqual(C4, standardMultiply(A4, B4)) ? "YES" : "NO") << "\n\n";

    // Benchmark across matrix sizes
    cout << "[Benchmark] Standard O(n^3) vs Pure Strassen O(n^2.807)\n";
    cout << left << setw(10) << "Size (n)" << setw(18) << "Standard (ms)" << setw(18) << "Strassen (ms)" << "Verified\n";
    cout << string(56, '-') << "\n";

    int sizes[] = {16, 32, 64, 128, 256};
    srand(42);
    for (int idx = 0; idx < 5; idx++) {
        int n = sizes[idx];
        Matrix X = makeMatrix(n), Y = makeMatrix(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                X[i][j] = (rand() % 19) - 9;
                Y[i][j] = (rand() % 19) - 9;
            }
        }

        auto t1 = chrono::high_resolution_clock::now();
        Matrix R1 = standardMultiply(X, Y);
        auto t2 = chrono::high_resolution_clock::now();
        double stdMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        Matrix R2 = strassenMultiply(X, Y);
        auto t4 = chrono::high_resolution_clock::now();
        double strMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << setw(18) << fixed << setprecision(3) << stdMs
             << setw(18) << fixed << setprecision(3) << strMs
             << (matricesEqual(R1, R2) ? "YES" : "NO") << "\n";
    }

    return 0;
}
