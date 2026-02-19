#include "../include/matrix.h"
#include <iostream>
#include <fstream>

using namespace std;

void fileIO(string filename, int A[][AR_CAP], int& n1, int& m1, int B[][AR_CAP], int& n2, int& m2) {
    ifstream in(filename);
        if (!in) {
            n1 = m1 = n2 = m2 = 0;
            return;
        }
    
        in >> n1;
        in >> m1;
    
        for (int row = 0; row < n1; ++row) {
            for (int col = 0; col < m1; ++col) {
                int value;
                in >> value;
                A[row][col] = value;
            }
        }
    
        in >> n2;
        in >> m2;
    
        for (int row = 0; row < n2; ++row) {
            for (int col = 0; col < m2; ++col) {
                int value;
                in >> value;
                B[row][col] = value;
            }
        }
}

void matrixAddition(const int A[][AR_CAP], int n1, int m1, const int B[][AR_CAP], int n2, int m2, int res[][AR_CAP]) {
    if (n1 != n2) return;
    if (m1 != m2) return;

    for (int row = 0; row < n1; ++row) {
        for (int col = 0; col < m1; ++ col) {
            int matrix_a = A[row][col];
            int matrix_b = B[row][col];
            int sum = matrix_a + matrix_b;
            res[row][col] = sum;
        }
    }
}

void matrixSubtraction(int A[][AR_CAP], int n1, int m1, int B[][AR_CAP], int n2, int m2, int res[][AR_CAP]) {
    if (n1 != n2) return;
    if (m1 != m2) return;

    for (int row = 0; row < n1; ++row) {
        for (int col = 0; col < m1; ++ col) {
            int matrix_a = A[row][col];
            int matrix_b = B[row][col];
            int sum = matrix_a - matrix_b;
            res[row][col] = sum;
        }
    }
}

void matrixMultiplication(int A[][AR_CAP], int n1, int m1, int B[][AR_CAP], int n2, int m2, int res[][AR_CAP]) {
    if (m1 != n2) return;

    for (int i = 0; i < n1; i++) {
        for (int k = 0; k < m2; k++) {
            int sums = 0;
            for (int j = 0; j < m1; j++) {
                int matrix_a = A[i][j];
                int matrix_b = B[j][k];
                int product = matrix_a * matrix_b;
                sums += product;
            }
            res[i][k] = res[i][k] + sums;
        }
    }
}

void matrixTranspose(int M[][AR_CAP], int n, int m, int res[][AR_CAP]) {
    for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                res[j][i] = M[i][j];
            }
        }
}

double matrixDeterminant3D(int M[3][3]) {
    int a00 = M[0][0], a01 = M[0][1], a02 = M[0][2];
    int a10 = M[1][0], a11 = M[1][1], a12 = M[1][2];
    int a20 = M[2][0], a21 = M[2][1], a22 = M[2][2];

    int p1 = a00 * a11 * a22;
    int p2 = a01 * a12 * a20;
    int p3 = a02 * a10 * a21;

    int n1 = a02 * a11 * a20;
    int n2 = a00 * a12 * a21;
    int n3 = a01 * a10 * a22;

    int det = (p1 + p2 + p3) - (n1 + n2 + n3);
    return det;
}

void print2DMatrix(const int M[][AR_CAP], int n1, int m1) {
    for (int row = 0; row < n1; row++) {
        for (int col = 0; col < m1; col++) {
            cout << M[row][col];

            if (col < m1 - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
}
