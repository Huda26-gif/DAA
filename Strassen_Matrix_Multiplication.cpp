#include <bits/stdc++.h>
using namespace std;

using Matrix = vector<vector<long long>>;

Matrix addMatrix(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C(n, vector<long long>(n));
    for (int i=0;i<n;i++)
        for (int j=0;j<n;j++) C[i][j] = A[i][j] + B[i][j];
    return C;
}
Matrix subMatrix(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C(n, vector<long long>(n));
    for (int i=0;i<n;i++)
        for (int j=0;j<n;j++) C[i][j] = A[i][j] - B[i][j];
    return C;
}
Matrix strassen(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    if (n == 1) return {{A[0][0] * B[0][0]}};
    int k = n/2;
    Matrix A11(k,vector<long long>(k)), A12=A11, A21=A11, A22=A11;
    Matrix B11=A11, B12=A11, B21=A11, B22=A11;
    for(int i=0;i<k;i++) for(int j=0;j<k;j++) {
        A11[i][j]=A[i][j]; A12[i][j]=A[i][j+k];
        A21[i][j]=A[i+k][j]; A22[i][j]=A[i+k][j+k];
        B11[i][j]=B[i][j]; B12[i][j]=B[i][j+k];
        B21[i][j]=B[i+k][j]; B22[i][j]=B[i+k][j+k];
    }
    Matrix M1=strassen(addMatrix(A11,A22),addMatrix(B11,B22));
    Matrix M2=strassen(addMatrix(A21,A22),B11);
    Matrix M3=strassen(A11,subMatrix(B12,B22));
    Matrix M4=strassen(A22,subMatrix(B21,B11));
    Matrix M5=strassen(addMatrix(A11,A12),B22);
    Matrix M6=strassen(subMatrix(A21,A11),addMatrix(B11,B12));
    Matrix M7=strassen(subMatrix(A12,A22),addMatrix(B21,B22));
    Matrix C11=addMatrix(subMatrix(addMatrix(M1,M4),M5),M7);
    Matrix C12=addMatrix(M3,M5);
    Matrix C21=addMatrix(M2,M4);
    Matrix C22=addMatrix(subMatrix(addMatrix(M1,M3),M2),M6);
    Matrix C(n,vector<long long>(n));
    for(int i=0;i<k;i++) for(int j=0;j<k;j++) {
        C[i][j]=C11[i][j]; C[i][j+k]=C12[i][j];
        C[i+k][j]=C21[i][j]; C[i+k][j+k]=C22[i][j];
    }
    return C;
}
int nextPowerOfTwo(int n) { int p=1; while(p<n) p*=2; return p; }

int main() {
    int r1,c1,r2,c2;
    cout << "Enter rows and columns of first matrix: ";
    if(!(cin>>r1>>c1)) return 0;
    Matrix A(r1,vector<long long>(c1));
    cout << "Enter first matrix elements:\n";
    for(auto& row:A) for(auto& x:row) cin>>x;
    cout << "Enter rows and columns of second matrix: ";
    cin>>r2>>c2;
    if(c1!=r2) { cout<<"Error: incompatible matrix dimensions.\n"; return 0; }
    Matrix B(r2,vector<long long>(c2));
    cout << "Enter second matrix elements:\n";
    for(auto& row:B) for(auto& x:row) cin>>x;
    int n=nextPowerOfTwo(max({r1,c1,c2}));
    Matrix X(n,vector<long long>(n)),Y(n,vector<long long>(n));
    for(int i=0;i<r1;i++) for(int j=0;j<c1;j++) X[i][j]=A[i][j];
    for(int i=0;i<r2;i++) for(int j=0;j<c2;j++) Y[i][j]=B[i][j];
    Matrix Z=strassen(X,Y);
    cout<<"Product matrix:\n";
    for(int i=0;i<r1;i++) {
        for(int j=0;j<c2;j++) cout<<Z[i][j]<<" ";
        cout<<"\n";
    }
    return 0;
}
