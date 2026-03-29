#include <iostream>
#include <fstream>

using namespace std;

const int SIZE = 4;

class Matrix {
private:
    int data[SIZE][SIZE];

public:
    void readFromFile(ifstream& file) {




        for (int i = 0; i < SIZE; ++i)
            for (int j = 0; j < SIZE; ++j)


                file >> data[i][j];
    }

    void display() const {
        for (int i = 0; i < SIZE; ++i) {


            for (int j = 0; j < SIZE; ++j) {
                cout << data[i][j];


                if (j < SIZE - 1) cout << "\t";
            }
            cout << "\n";
        }
        cout << "\n";
    }

    Matrix operator+(const Matrix& other) const {
        Matrix result;



        for (int i = 0; i < SIZE; ++i)

            for (int j = 0; j < SIZE; ++j)

                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    Matrix operator*(const Matrix& other) const {

        Matrix result;

        for (int i = 0; i < SIZE; ++i)

            for (int j = 0; j < SIZE; ++j) {

                result.data[i][j] = 0;

                for (int k = 0; k < SIZE; ++k)

                    result.data[i][j] += data[i][k] * other.data[k][j];
            }
        return result;
    }

    int sumOfDiagonals() const {
        int sum = 0;
        for (int i = 0; i < SIZE; ++i) {

            sum += data[i][i];
            sum += data[i][SIZE - 1 - i];

        }
        if (SIZE % 2 != 0)
            sum -= data[SIZE / 2][SIZE / 2];
        return sum;
    }

    void swapRows(int row1, int row2) {
        if (row1 < 0 || row1 >= SIZE || row2 < 0 || row2 >= SIZE) {
            cerr << "Error: invalid row index.\n";
            return;
        }
        for (int j = 0; j < SIZE; ++j)
            swap(data[row1][j], data[row2][j]);
    }
};

int main() {
    string filePath = "matrix-data.txt";
    ifstream file(filePath);

    if (!file.is_open()) {
        cerr << "Failed to open file: " << filePath << "\n";
        return 1;
    }

    Matrix mat1, mat2;

    mat1.readFromFile(file);
    mat2.readFromFile(file);

    file.close();

    cout << "Matrix 1:\n";
    mat1.display();

    cout << "Matrix 2:\n";
    mat2.display();

    Matrix sum = mat1 + mat2;
    cout << "Sum of Matrix 1 and Matrix 2:\n";

    sum.display();

    Matrix product = mat1 * mat2;
    cout << "Product of Matrix 1 and Matrix 2:\n";
    
    product.display();

    cout << "Sum of diagonals of Matrix 1: " << mat1.sumOfDiagonals() << "\n\n";

    mat1.swapRows(0, 2);

    cout << "Matrix 1 after swapping rows 0 and 2:\n";
    mat1.display();

    return 0;
}