#include <iostream>
using namespace std;

template <typename T>
class Matrix
{
    T** arr;
    int rows, cols;
public:
    Matrix()
    {
        rows = 5;
        cols = 5;
        arr = new T * [rows];
        for (int i = 0; i < rows; i++)
        {
            arr[i] = new T[cols];
        }
    }
    Matrix(int r, int c)
    {
        rows = r;
        cols = c;
        arr = new T * [rows];
        for (int i = 0; i < rows; i++)
        {
            arr[i] = new T[cols];
        }
    }
    ~Matrix()
    {
        for (int i = 0; i < rows; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
    }

    void Input()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << "\nenter [" << i << "][" << j << "]: ";
                cin >> arr[i][j];
            }
        }
        cout << endl;
    }
    void Random()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                arr[i][j] = rand() % 10;
            }
        }
    }
    void Print()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << arr[i][j] << "\t";
            }
            cout << endl << endl << endl;
        }
        cout << endl;
    }

    Matrix operator+(Matrix& b)
    {
        if (rows == b.rows && cols == b.cols)
        {
            Matrix res(rows, cols);
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < cols; j++)
                {
                    res.arr[i][j] = arr[i][j] + b.arr[i][j];
                }
            }
            return res;
        }
    }
    Matrix operator-(Matrix& b)
    {
        if (rows == b.rows && cols == b.cols)
        {
            Matrix res(rows, cols);
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < cols; j++)
                {
                    res.arr[i][j] = arr[i][j] - b.arr[i][j];
                }
            }
            return res;
        }
    }
    Matrix operator*(Matrix& b)
    {
        if (cols == b.rows)
        {
            Matrix res(rows, b.cols);
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < b.cols; j++)
                {
                    //res.arr[i][j] = (arr[i][j] * b.arr[i][j]) + (arr[i][j + 1] * b.arr[i + 1][j]);
                    res.arr[i][j] = arr[i][j] * b.arr[i][j];
                    T temp = arr[i][j + 1] * b.arr[i + 1][j];
                    res.arr[i][j] = res.arr[i][j] + temp;
                }
            }
            return res;
        }
    }

    T Max()
    {
        T max = arr[0][0];
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (arr[i][j] > max)
                {
                    max = arr[i][j];
                }
            }
        }
        return max;
    }
    T Min()
    {
        T min = arr[0][0];
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (arr[i][j] < min)
                {
                    min = arr[i][j];
                }
            }
        }
        return min;
    }
};

class Point
{
    int x;
    int y;
public:
    Point() {}
    Point(int _x, int _y)
    {
        x = _x;
        y = _y;
    }
    ~Point()
    {
        x = 0;
        y = 0;
    }

    int GetX()
    {
        return x;
    }
    int GetY()
    {
        return y;
    }
    void SetX(int _x)
    {
        x = _x;
    }
    void SetY(int _y)
    {
        y = _y;
    }

    Point operator+(Point& b)
    {
        Point res(x + b.x, y + b.y);
        return res;
    }
    Point operator+(int b)
    {
        Point res(x + b, y + b);
        return res;
    }
    Point operator-(Point& b) {
        Point res(x - b.x, y - b.y);
        return res;
    }
    Point operator-(int b) {
        Point res(x - b, y - b);
        return res;
    }
    Point operator*(Point& b) {
        Point res(x * b.x, y * b.y);
        return res;
    }
    Point operator*(int b) {
        Point res(x * b, y * b);
        return res;
    }
    Point operator/(Point& b) {
        Point res(x / b.x, y / b.y);
        return res;
    }
    Point operator/(int b) {
        Point res(x / b, y / b);
        return res;
    }

    Point& operator=(Point b) {
        if (x == b.x && y == b.y)
        {
            return *this;
        }
        x = b.x;
        y = b.y;
        return *this;
    }
    Point& operator=(int b) {
        x = b;
        y = b;
        return *this;
    }
};

ostream& operator<<(ostream& os, Point& obj)
{
    os << "(" << obj.GetX() << "; " << obj.GetX() << ")";
    return os;
}

istream& operator>>(istream& is, Point& obj)
{
    int _x, _y;
    cout << "\nEnter X: ";
    is >> _x;
    obj.SetX(_x);
    cout << "\nEnter Y: ";
    is >> _y;
    obj.SetY(_y);
    return is;
}


int main()
{
    Matrix<Point> obj;
    //obj.Input();
    //obj.Print();
    obj.Random();
    obj.Print();

    Matrix<Point> obj2(5, 4);
    obj2.Random();
    obj2.Print();
    Matrix<Point> obj3 = obj + obj2;
    obj3.Print();
    Matrix<Point> obj4 = obj - obj2;
    obj4.Print();
    Matrix<Point> obj5 = obj * obj2;
    obj5.Print();
}