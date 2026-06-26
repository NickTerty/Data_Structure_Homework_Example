#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

class MatrixTerm {
    friend class SparseMatrix;
private:
    int row, col, value; // 3-Tuple
};

class SparseMatrix {
private:
    int rows, cols, terms, capacity;
    MatrixTerm *smArray;
public:
    SparseMatrix(int r, int c, int t) : rows(r), cols(c), terms(0) {
        capacity = (t > 0) ? t : 1;
        smArray = new MatrixTerm[capacity];
    }

    SparseMatrix(const SparseMatrix& other) {
        rows = other.rows; cols = other.cols; 
        capacity = other.capacity; terms = other.terms;
        smArray = new MatrixTerm[capacity];
        for(int i = 0; i < terms; i++) {
            smArray[i] = other.smArray[i];
        }
    }

    ~SparseMatrix() {
        delete[] smArray;
    }

    SparseMatrix& operator=(const SparseMatrix& other) {
        if(this != &other) {
            delete[] smArray;
            rows = other.rows; cols = other.cols; 
            capacity = other.capacity; terms = other.terms;
            smArray = new MatrixTerm[capacity];
            for(int i = 0; i < terms; i++) {
                smArray[i] = other.smArray[i];
            }
        }
        return *this;
    }

    void showSmArray() {
        cout << "Row\tCol\tValue\n";
        for (int i = 0; i < terms; i++) {
            cout << smArray[i].row << "\t" << smArray[i].col << "\t" << smArray[i].value << "\n";
        }
    }

    void printDense() {
        int **temp = new int*[rows];
        for (int i = 0; i < rows; i++) {
            temp[i] = new int[cols];
            for (int j = 0; j < cols; j++) temp[i][j] = 0;
        }

        for (int i = 0; i < terms; i++) {
            temp[smArray[i].row][smArray[i].col] = smArray[i].value;
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << temp[i][j] << "\t";
            }
            cout << "\n";
        }

        for (int i = 0; i < rows; i++) delete[] temp[i];
        delete[] temp;
    }

    SparseMatrix transpose();
    SparseMatrix fastTranspose();
    void storeSum(const int sum, const int r, const int c);
    void changeSize1D(const int newSize);
    SparseMatrix multiply(SparseMatrix b);
    
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    int getTerms() const { return terms; }
    MatrixTerm getTerm(int index) const { return smArray[index]; }

    int getRow(int index) const { return smArray[index].row; }
    int getCol(int index) const { return smArray[index].col; }
    int getValue(int index) const { return smArray[index].value; }
};

SparseMatrix SparseMatrix::transpose() {
    SparseMatrix b(cols, rows, terms);
    if (terms > 0) {
        int currB = 0;
        for (int c = 0; c < cols; c++) {
            for (int i = 0; i < terms; i++) {
                if (smArray[i].col == c) {
                    b.smArray[currB].row = c;
                    b.smArray[currB].col = smArray[i].row;
                    b.smArray[currB++].value = smArray[i].value;
                }
            }
        }
        b.terms = terms;
    }
    return b;
}

SparseMatrix SparseMatrix::fastTranspose() {
    SparseMatrix b(cols, rows, capacity);
    b.terms = terms;
    if (terms > 0) {
        int *rowSize = new int[cols];
        int *rowStart = new int[cols];

        fill(rowSize, rowSize + cols, 0);
        for (int i = 0; i < terms; i++) {
            rowSize[smArray[i].col]++;
        }

        rowStart[0] = 0;
        for (int i = 1; i < cols; i++) {
            rowStart[i] = rowStart[i - 1] + rowSize[i - 1];
        }

        for (int i = 0; i < terms; i++) {
            int j = rowStart[smArray[i].col];
            b.smArray[j].row = smArray[i].col;
            b.smArray[j].col = smArray[i].row;
            b.smArray[j].value = smArray[i].value;
            rowStart[smArray[i].col]++;
        }
        delete[] rowSize;
        delete[] rowStart;
    }
    return b;
}

void SparseMatrix::storeSum(const int sum, const int r, const int c) {
    if (sum != 0) {
        if (terms == capacity) {
            changeSize1D(2 * capacity);
        }
        smArray[terms].row = r;
        smArray[terms].col = c;
        smArray[terms++].value = sum;
    }
}

void SparseMatrix::changeSize1D(const int newSize) {
    if (newSize < terms) {
        throw "New size must be greater than or equal number of terms";
    }
    MatrixTerm *temp = new MatrixTerm[newSize];
    copy(smArray, smArray + terms, temp);
    delete[] smArray;
    smArray = temp;
    capacity = newSize;
}

SparseMatrix SparseMatrix::multiply(SparseMatrix b) {
    if (cols != b.rows) {
        throw "Incompatible matrices";
    }
    SparseMatrix bXpose = b.fastTranspose();
    SparseMatrix d(rows, b.cols, capacity);
    int currRowIndex = 0, currRowBegin = 0, currRowA = smArray[0].row;
    
    if (terms == capacity) changeSize1D(terms + 1);
    bXpose.changeSize1D(bXpose.terms + 1);
    
    smArray[terms].row = rows;
    bXpose.smArray[b.terms].row = b.cols;
    bXpose.smArray[b.terms].col = -1;
    
    int sum = 0;
    while (currRowIndex < terms) {
        int currColB = bXpose.smArray[0].row;
        int currColIndex = 0;
        while (currColIndex <= b.terms) {
            if (smArray[currRowIndex].row != currRowA) {
                d.storeSum(sum, currRowA, currColB);
                sum = 0;
                currRowIndex = currRowBegin;
                while (bXpose.smArray[currColIndex].row == currColB) {
                    currColIndex++;
                }
                currColB = bXpose.smArray[currColIndex].row;
            }
            else if (bXpose.smArray[currColIndex].row != currColB) {
                d.storeSum(sum, currRowA, currColB);
                sum = 0;
                currRowIndex = currRowBegin;
                currColB = bXpose.smArray[currColIndex].row;
            }
            else if (smArray[currRowIndex].col < bXpose.smArray[currColIndex].col) {
                currRowIndex++;
            }
            else if (smArray[currRowIndex].col == bXpose.smArray[currColIndex].col) {
                sum += smArray[currRowIndex].value * bXpose.smArray[currColIndex].value;
                currRowIndex++;
                currColIndex++;
            }
            else {
                currColIndex++;
            }
        }
        while (smArray[currRowIndex].row == currRowA) {
            currRowIndex++;
        }
        currRowBegin = currRowIndex;
        currRowA = smArray[currRowIndex].row;
    }
    return d;
}

SparseMatrix generateRandomSparseMatrix(int r, int c) {
    SparseMatrix mat(r, c, r * c);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (rand() % 100 < 20) {
                int val = (rand() % 9) + 1;
                mat.storeSum(val, i, j);
            }
        }
    }
    return mat;
}

int getValidInput(string prompt) {
    string input;
    int value = -1;
    while (true) {
        cout << prompt;
        cin >> input;
        bool isValid = true;
        for (char c : input) {
            if (!isdigit(c)) {
                isValid = false;
                break;
            }
        }
        if (isValid) {
            value = stoi(input);
            if (value > 0) return value;
        }
        cout << "[錯誤] 請輸入大於 0 的有效正整數！\n";
    }
}

int main() {
    srand(time(NULL));

    cout << "=== 稀疏矩陣運算系統 ===\n";
    int m = getValidInput("請輸入矩陣 A 的列數 (m): ");
    int n = getValidInput("請輸入矩陣 A 的行數 (n) [同時也是 B 的列數]: ");
    int p = getValidInput("請輸入矩陣 B 的行數 (p): ");

    SparseMatrix A = generateRandomSparseMatrix(m, n);
    SparseMatrix B = generateRandomSparseMatrix(n, p);

    int **C = new int*[m];
    for (int i = 0; i < m; i++) {
        C[i] = new int[n];
        for (int j = 0; j < n; j++) {
            C[i][j] = (rand() % 9) + 1;
        }
    }

    cout << "\n--- 原始矩陣 A (" << m << "x" << n << ", 稀疏) ---\n";
    A.printDense();

    cout << "\n--- 原始矩陣 B (" << n << "x" << p << ", 稀疏) ---\n";
    B.printDense();

    cout << "\n--- 原始矩陣 C (" << m << "x" << n << ", 非稀疏) ---\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << C[i][j] << "\t";
        }
        cout << "\n";
    }

    while (true) {
        cout << "\n=========================================\n";
        cout << "請選擇要執行的操作:\n";
        cout << "1. 印出 A 和 B 矩陣的 3-tuple\n";
        cout << "2. 印出 B 矩陣轉置結果 (原始矩陣格式)\n";
        cout << "3. 印出 D = A + C 矩陣運算結果 (原始矩陣格式)\n";
        cout << "4. 印出 E = A * B 兩稀疏矩陣相乘結果 (原始矩陣格式)\n";
        cout << "5. 結束程式\n";
        cout << "=========================================\n";
        
        int choice = getValidInput("請輸入選項 (1-5): ");

        if (choice == 1) {
            cout << "\n[矩陣 A 的 3-tuple]\n";
            A.showSmArray();
            cout << "\n[矩陣 B 的 3-tuple]\n";
            B.showSmArray();
        } 
        else if (choice == 2) {
            cout << "\n[矩陣 B 的轉置結果]\n";
            SparseMatrix Bt = B.fastTranspose();
            Bt.printDense();
        } 
        else if (choice == 3) {
            cout << "\n[矩陣 D = A + C 運算結果]\n";
            int **D = new int*[m];
            for (int i = 0; i < m; i++) {
                D[i] = new int[n];
                for (int j = 0; j < n; j++) D[i][j] = C[i][j];
            }
            
            for (int i = 0; i < A.getTerms(); i++) {
                D[A.getRow(i)][A.getCol(i)] += A.getValue(i);
            }
            
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) cout << D[i][j] << "\t";
                cout << "\n";
            }
            for (int i = 0; i < m; i++) delete[] D[i];
            delete[] D;
        } 
        else if (choice == 4) {
            cout << "\n[矩陣 E = A * B 運算結果]\n";
            try {
                SparseMatrix E = A.multiply(B);
                E.printDense();
            } catch (const char* msg) {
                cout << "錯誤: " << msg << endl;
            }
        } 
        else if (choice == 5) {
            cout << "程式結束。\n";
            break;
        } 
        else {
            cout << "無效的選項，請重新輸入！\n";
        }
    }

    for (int i = 0; i < m; i++) delete[] C[i];
    delete[] C;

    return 0;
}