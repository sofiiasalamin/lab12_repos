#include <iostream>
#include <fstream>

using namespace std;

void CreateBIN(const char* fname);                      // формування файлу
void PrintBIN(const char* fname);                       // виведення файлу на екран
bool IsNotSinValue(const double x);                     // перевірка числа
void CopyNotSinValuesBIN(const char* fname, const char* gname);  // переписування чисел, що не є значеннями sin x

int main()
{
    char fname[100]; // ім'я першого файлу
    cout << "enter file name 1: "; cin >> fname;
    CreateBIN(fname);
    PrintBIN(fname);

    char gname[100]; // ім'я результуючого файлу (має відрізнятися від fname)
    cout << "enter file name 2: "; cin >> gname;
    CopyNotSinValuesBIN(fname, gname);
    PrintBIN(gname);

    return 0;
}

// формування бінарного файлу дійсних чисел, введених з клавіатури
void CreateBIN(const char* fname)
{
    ofstream f(fname, ios::binary);
    double x; // чергове число
    char ch;  // відповідь: чи продовжувати введення
    do
    {
        cout << "enter number: "; cin >> x;
        f.write((char*)&x, sizeof(x));
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}

// виведення вмісту бінарного файлу на екран
void PrintBIN(const char* fname)
{
    cout << endl << "file \"" << fname << "\":" << endl;
    ifstream f(fname, ios::binary);
    double x;
    while (f.read((char*)&x, sizeof(x)))
        cout << x << endl;
    cout << endl;
}

// true, якщо x не може бути значенням sin x, тобто не належить відрізку [-1; 1]
bool IsNotSinValue(const double x)
{
    return x < -1 || x > 1;
}

// переписування у файл gname чисел, які не можуть бути значеннями sin x
void CopyNotSinValuesBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);
    ofstream g(gname, ios::binary);
    double x;
    while (f.read((char*)&x, sizeof(x)))
        if (IsNotSinValue(x))
            g.write((char*)&x, sizeof(x));
}