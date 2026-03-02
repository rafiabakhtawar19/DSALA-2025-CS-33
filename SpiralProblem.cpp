#include <iostream>
using namespace std;

int main()
{
    int rows, cols;
    cout << "Enter rows: ";
    cin >> rows ;
    cout << "Enter columns: ";
    cin >> cols;

    int matrix[100][100];

    int top = 0, bottom = rows - 1;
    int left = 0, right = cols - 1;
    int num = 1;

    while (top <= bottom && left <= right)
    {
        // Left to Right
        for (int i = left; i <= right; i++)
            matrix[top][i] = num++;
        top++;

        // Top to Bottom
        for (int i = top; i <= bottom; i++)
            matrix[i][right] = num++;
        right--;

        // Right to Left
        if (top <= bottom)
        {
            for (int i = right; i >= left; i--)
                matrix[bottom][i] = num++;
            bottom--;
        }

        // Bottom to Top
        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
                matrix[i][left] = num++;
            left++;
        }
    }

    // Print Matrix
    cout << "\nSpiral Matrix:\n";
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << matrix[i][j] << "\t";
        cout << endl;
    }

    return 0;
}