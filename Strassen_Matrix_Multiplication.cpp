
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Matrix {
private:
    int n;
    vector<vector<long long>> data;

public:
    // Constructor
    Matrix(int size = 0) {
        n = size;
        data.assign(n, vector<long long>(n, 0));
    }

    // Get matrix size
    int getSize() const {
        return n;
    }

    // Set and get elements
    void setElement(int i, int j, long long value) {
        data[i][j] = value;
    }

    long long getElement(int i, int j) const {
        return data[i][j];
    }

    // Matrix addition
    Matrix add(const Matrix& B) const {
        Matrix C(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                C.data[i][j] = data[i][j] + B.data[i][j];
        return C;
    }

    // Matrix subtraction
    Matrix subtract(const Matrix& B) const {
        Matrix C(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                C.data[i][j] = data[i][j] - B.data[i][j];
        return C;
    }

    // Extract a quadrant
    Matrix getQuadrant(int row, int col) const {
        int k = n / 2;
        Matrix Q(k);

        for (int i = 0; i < k; i++)
            for (int j = 0; j < k; j++)
                Q.data[i][j] = data[i + row * k][j + col * k];

        return Q;
    }

    // Combine four quadrants
    static Matrix combine(const Matrix& C11,
                          const Matrix& C12,
                          const Matrix& C21,
                          const Matrix& C22) {
        int k = C11.n;
        Matrix C(2 * k);

        for (int i = 0; i < k; i++) {
            for (int j = 0; j < k; j++) {
                C.data[i][j] = C11.data[i][j];
                C.data[i][j + k] = C12.data[i][j];
                C.data[i + k][j] = C21.data[i][j];
                C.data[i + k][j + k] = C22.data[i][j];
            }
        }
        return C;
    }

    // Strassen's recursive multiplication
    Matrix multiplyStrassen(const Matrix& B) const {
        if (n == 1) {
            Matrix C(1);
            C.data[0][0] = data[0][0] * B.data[0][0];
            return C;
        }

        Matrix A11 = getQuadrant(0, 0);
        Matrix A12 = getQuadrant(0, 1);
        Matrix A21 = getQuadrant(1, 0);
        Matrix A22 = getQuadrant(1, 1);

        Matrix B11 = B.getQuadrant(0, 0);
        Matrix B12 = B.getQuadrant(0, 1);
        Matrix B21 = B.getQuadrant(1, 0);
        Matrix B22 = B.getQuadrant(1, 1);

        Matrix M1 = A11.add(A22).multiplyStrassen(B11.add(B22));
        Matrix M2 = A21.add(A22).multiplyStrassen(B11);
        Matrix M3 = A11.multiplyStrassen(B12.subtract(B22));
        Matrix M4 = A22.multiplyStrassen(B21.subtract(B11));
        Matrix M5 = A11.add(A12).multiplyStrassen(B22);
        Matrix M6 = A21.subtract(A11).multiplyStrassen(B11.add(B12));
        Matrix M7 = A12.subtract(A22).multiplyStrassen(B21.add(B22));

        Matrix C11 = M1.add(M4).subtract(M5).add(M7);
        Matrix C12 = M3.add(M5);
        Matrix C21 = M2.add(M4);
        Matrix C22 = M1.add(M3).subtract(M2).add(M6);

        return combine(C11, C12, C21, C22);
    }

    // Display matrix
    void display(int rows, int cols) const {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++)
                cout << data[i][j] << " ";
            cout << endl;
        }
    }
};

// Find next power of two
int nextPowerOfTwo(int n) {
    int p = 1;
    while (p < n)
        p *= 2;
    return p;
}

int main() {
    int r1, c1, r2, c2;

    cout << "Enter rows and columns of first matrix: ";
    cin >> r1 >> c1;

    Matrix A(r1);
    cout << "Enter first matrix elements:\n";

    // Read first matrix
    vector<vector<long long>> inputA(r1, vector<long long>(c1));
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            cin >> inputA[i][j];

    cout << "Enter rows and columns of second matrix: ";
    cin >> r2 >> c2;

    if (c1 != r2) {
        cout << "Error: incompatible matrix dimensions.\n";
        return 0;
    }

    cout << "Enter second matrix elements:\n";
    vector<vector<long long>> inputB(r2, vector<long long>(c2));

    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            cin >> inputB[i][j];

    int n = nextPowerOfTwo(max({r1, c1, c2}));

    Matrix X(n), Y(n);

    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            X.setElement(i, j, inputA[i][j]);

    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            Y.setElement(i, j, inputB[i][j]);

    Matrix Z = X.multiplyStrassen(Y);

    cout << "Product matrix:\n";
    Z.display(r1, c2);

    return 0;
}
