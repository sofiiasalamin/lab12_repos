#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

// Перелік спеціальностей
enum Specialty { COMP_SCIENCE, INFORMATICS, MATH_ECONOMICS, PHYS_INFORMATICS, LABOUR_TRAINING };

// Об'єднання: третя оцінка залежить від спеціальності
union ThirdMark
{
    int programming;            // «Комп'ютерні науки»
    int numericalMethods;       // «Інформатика»
    int pedagogy;               // решта спеціальностей
};

// Запис файлу: один студент
struct Student
{
    char       surname[64];
    int        course;
    Specialty  specialty;
    int        physics;
    int        math;
    ThirdMark  third;
};

// ---------------------------------------------------------------- прототипи
const char* SpecialtyName(const Specialty s);

int       InputInt(const char* prompt, const int min, const int max);
string    InputSurname(const char* prompt);
Specialty InputSpecialty();
Student   InputStudent();

void Copy(char* dest, const string& src);
int  CompareStrings(const char* a, const char* b);
Student MakeKey(const string& surname, const int course, const int math);

bool CreateEmptyFile(const char* fName);
bool AppendStudents(const char* fName);
int  CountRecords(const char* fName);

Student fRead(fstream& f, const int i);
void    fWrite(fstream& f, const int i, const Student& x);
void    fChange(fstream& f, const int i, const int j);

int  fReadIndex(fstream& f, const int i);
void fWriteIndex(fstream& f, const int i, const int x);
void fChangeIndex(fstream& f, const int i, const int j);

int  Compare(const Student& a, const Student& b, const bool surnameDescending);

bool SortFilePhysically(const char* fName);
bool CreateIndexFile(const char* fName, const char* idxName);
bool SortIndexFile(const char* fName, const char* idxName);

int  FindInSortedFile(const char* fName, const string& surname, const int course, const int math);
int  FindByIndexFile(const char* fName, const char* idxName, const string& surname, const int course, const int math);

void PrintTableHeader();
void PrintStudentRow(const Student& s, const int number);
bool PrintFile(const char* fName);
bool PrintFileByIndex(const char* fName, const char* idxName);

void PrintMenu();

// ---------------------------------------------------------------- main
int main()
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
    char fName[100];
    char idxName[100];

    cout << "Введіть назву файлу даних: ";  cin >> fName;
    cout << "Введіть назву індексного файлу: "; cin >> idxName;

    int choice;
    do
    {
        PrintMenu();
        choice = InputInt("Ваш вибір:", 0, 9);

        switch (choice)
        {
        case 1:
            if (CreateEmptyFile(fName) && AppendStudents(fName))
                cout << "Файл створено." << endl;
            else
                cout << "Помилка: не вдалося створити файл!" << endl;
            break;
        case 2:
            if (AppendStudents(fName))
                cout << "Записи додано." << endl;
            else
                cout << "Помилка: не вдалося відкрити файл!" << endl;
            break;
        case 3:
            if (!PrintFile(fName))
                cout << "Помилка: не вдалося відкрити файл!" << endl;
            break;
        case 4:
            if (SortFilePhysically(fName))
                cout << "Файл фізично відсортовано." << endl;
            else
                cout << "Помилка: не вдалося відкрити файл!" << endl;
            break;
        case 5:
            if (CreateIndexFile(fName, idxName) && SortIndexFile(fName, idxName))
                cout << "Індексний файл побудовано." << endl;
            else
                cout << "Помилка: не вдалося побудувати індексний файл!" << endl;
            break;
        case 6:
            if (!PrintFileByIndex(fName, idxName))
                cout << "Помилка: не вдалося відкрити файл даних або індексний файл!" << endl;
            break;
        case 7:
        case 8:
        {
            string surname = InputSurname("Surname");
            int course = InputInt("Course (1..6)", 1, 6);
            int math = InputInt("Math mark (1..5)", 1, 5);

            int pos;
            if (choice == 7)
                pos = FindInSortedFile(fName, surname, course, math);
            else
                pos = FindByIndexFile(fName, idxName, surname, course, math);

            if (pos >= 0)
                cout << "Так: студент навчається на цьому курсі з таким балом (запис #"
                << pos + 1 << ")." << endl;
            else
                cout << "Ні: такой студент не знайдений "
                << "(або файл / індексний файл не відсортовано або не відкрито)." << endl;
            break;
        }
        case 9:
            cout << "Введіть назву файлу даних: ";  cin >> fName;
            cout << "Введіть назву індексного файлу: "; cin >> idxName;
            break;
        }
    } while (choice != 0);

    return 0;
}

// ---------------------------------------------------------------- меню
// Виводить на екран пункти меню
void PrintMenu()
{
    cout << endl
        << "================ МЕНЮ ================" << endl
        << " 1 - створити файл (новий)" << endl
        << " 2 - додати записи до файлу" << endl
        << " 3 - вивести файл" << endl
        << " 4 - фізичне сортування файлу" << endl
        << " 5 - побудувати індексний файл" << endl
        << " 6 - вивести файл у порядку індексу" << endl
        << " 7 - бінарний пошук у фізично відсортованому файлі" << endl
        << " 8 - бінарний пошук за допомогою індексного файлу" << endl
        << " 9 - змінити назви файлів" << endl
        << " 0 - вихід" << endl
        << "======================================" << endl;
}

// ---------------------------------------------------------------- введення з контролем помилок
// Вводить ціле число з клавіатури; повторює запит, поки не буде введено
// коректне число з діапазону [min; max]. Повертає введене число.
int InputInt(const char* prompt, const int min, const int max)
{
    int x;
    while (true)
    {
        cout << prompt << ": ";
        if (cin >> x && x >= min && x <= max)
        {
            cin.ignore(10000, '\n');
            return x;
        }
        cin.clear();                    // скидаємо стан помилки потоку
        cin.ignore(10000, '\n');        // очищуємо буфер клавіатури
        cout << "Помилка! Введіть ціле число від " << min << " до " << max << "." << endl;
    }
}

// Вводить прізвище; повторює запит, поки рядок порожній або задовгий.
// Повертає введене прізвище.
string InputSurname(const char* prompt)
{
    string s;
    while (true)
    {
        cout << prompt << ": ";
        getline(cin, s);
        if (!s.empty() && s.length() < 64)
            return s;
        cout << "Помилка! Прізвище має бути непорожнім і коротшим за 64 символи." << endl;
    }
}

// Виводить список спеціальностей, вводить номер обраної і повертає її як значення переліку
Specialty InputSpecialty()
{
    cout << "Спеціальності:" << endl;
    for (int i = 0; i < 5; i++)
        cout << "  " << i + 1 << " - " << SpecialtyName((Specialty)i) << endl;

    return (Specialty)(InputInt("Номер спеціальності", 1, 5) - 1);
}

// Вводить з клавіатури дані одного студента (з контролем помилок)
// і повертає їх як структуру. Третя оцінка вводиться залежно від спеціальності.
Student InputStudent()
{
    Student s;

    string surname = InputSurname("Прізвище");
    Copy(s.surname, surname);

    s.course = InputInt("Курс (1..6)", 1, 6);
    s.specialty = InputSpecialty();
    s.physics = InputInt("Оцінка з фізики (1..5)", 1, 5);
    s.math = InputInt("Оцінка з математики (1..5)", 1, 5);

    switch (s.specialty)
    {
    case COMP_SCIENCE:
        s.third.programming = InputInt("Оцінка з програмування (1..5)", 1, 5);
        break;
    case INFORMATICS:
        s.third.numericalMethods = InputInt("Оцінка з чисельних методів (1..5)", 1, 5);
        break;
    default:
        s.third.pedagogy = InputInt("Оцінка з педагогіки (1..5)", 1, 5);
        break;
    }
    return s;
}

// Повертає назву спеціальності за значенням переліку
const char* SpecialtyName(const Specialty s)
{
    switch (s)
    {
    case COMP_SCIENCE:     return "Комп'ютерні науки";
    case INFORMATICS:      return "Інформатика";
    case MATH_ECONOMICS:   return "Математика та економіка";
    case PHYS_INFORMATICS: return "Фізика та інформатика";
    default:               return "Трудове навчання";
    }
}

// ---------------------------------------------------------------- робота з рядками (власні функції)
// Копіює рядок src у символьний масив dest (символ за символом) і ставить у кінці '\0'
void Copy(char* dest, const string& src)
{
    int i = 0;
    while (i < (int)src.length())
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Порівнює два рядки за кодами символів.
// Повертає: <0 якщо a < b, 0 якщо рівні, >0 якщо a > b
int CompareStrings(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i])
        i++;

    return (int)(unsigned char)a[i] - (int)(unsigned char)b[i];
}

// Формує «ключ пошуку» – студента, у якого заповнені лише поля,
// за якими виконується порівняння (прізвище, курс, оцінка з математики)
Student MakeKey(const string& surname, const int course, const int math)
{
    Student key;
    Copy(key.surname, surname);
    key.course = course;
    key.math = math;
    return key;
}

// ---------------------------------------------------------------- створення / доповнення файлу
// Створює порожній бінарний файл (якщо файл існував – його вміст знищується).
// Повертає true, якщо файл вдалося створити
bool CreateEmptyFile(const char* fName)
{
    ofstream f(fName, ios::binary | ios::trunc);
    return f.is_open();
}

// Вводить студентів з клавіатури і дописує їх у кінець файлу,
// поки користувач відповідає 'y'. Повертає true, якщо файл вдалося відкрити
bool AppendStudents(const char* fName)
{
    ofstream f(fName, ios::binary | ios::app);
    if (!f.is_open())
        return false;

    char ch;
    do
    {
        Student s = InputStudent();
        f.write((char*)&s, sizeof(Student));

        cout << "Продовжити? (y/n): ";
        cin >> ch;
        cin.ignore(10000, '\n');
    } while (ch == 'y' || ch == 'Y');

    return true;
}

// Повертає кількість записів у файлі (або -1, якщо файл не відкрито)
int CountRecords(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f.is_open())
        return -1;

    f.seekg(0, ios::end);
    return (int)(f.tellg() / (long)sizeof(Student));
}

// ---------------------------------------------------------------- доступ до компонент файлу
// Зчитує з файлу i-ту компоненту (запис про студента) і повертає її
Student fRead(fstream& f, const int i)
{
    Student x;
    f.clear();
    f.seekg(i * (long)sizeof(Student));
    f.read((char*)&x, sizeof(Student));
    return x;
}

// Записує x у i-ту компоненту файлу
void fWrite(fstream& f, const int i, const Student& x)
{
    f.clear();
    f.seekp(i * (long)sizeof(Student));
    f.write((char*)&x, sizeof(Student));
}

// Міняє місцями i-ту та j-ту компоненти файлу
void fChange(fstream& f, const int i, const int j)
{
    Student x = fRead(f, i);
    Student y = fRead(f, j);
    fWrite(f, i, y);
    fWrite(f, j, x);
}

// Зчитує з індексного файлу i-те число (номер запису основного файлу) і повертає його
int fReadIndex(fstream& f, const int i)
{
    int x;
    f.clear();
    f.seekg(i * (long)sizeof(int));
    f.read((char*)&x, sizeof(int));
    return x;
}

// Записує число x у i-ту компоненту індексного файлу
void fWriteIndex(fstream& f, const int i, const int x)
{
    f.clear();
    f.seekp(i * (long)sizeof(int));
    f.write((char*)&x, sizeof(int));
}

// Міняє місцями i-ту та j-ту компоненти індексного файлу
void fChangeIndex(fstream& f, const int i, const int j)
{
    int x = fReadIndex(f, i);
    int y = fReadIndex(f, j);
    fWriteIndex(f, i, y);
    fWriteIndex(f, j, x);
}

// ---------------------------------------------------------------- порівняння записів
// Порівнює два записи за ключами: курс (зростання), оцінка з математики (зростання),
// прізвище (за спаданням, якщо surnameDescending == true, інакше – за зростанням).
// Повертає: <0 якщо a має стояти перед b, 0 якщо ключі рівні, >0 якщо a – після b
int Compare(const Student& a, const Student& b, const bool surnameDescending)
{
    if (a.course != b.course)
        return a.course < b.course ? -1 : 1;

    if (a.math != b.math)
        return a.math < b.math ? -1 : 1;

    int c = CompareStrings(a.surname, b.surname);
    return surnameDescending ? -c : c;
}

// ---------------------------------------------------------------- фізичне впорядкування
// Фізично впорядковує файл (методом «бульбашки», міняючи записи місцями прямо у файлі):
// курс ↑, оцінка з математики ↑, прізвище ↓. Повертає true, якщо файл вдалося відкрити
bool SortFilePhysically(const char* fName)
{
    fstream f(fName, ios::binary | ios::in | ios::out);
    if (!f.is_open())
        return false;

    f.seekg(0, ios::end);
    int size = (int)(f.tellg() / (long)sizeof(Student));

    for (int i0 = 1; i0 < size; i0++)
        for (int i1 = 0; i1 < size - i0; i1++)
        {
            Student a = fRead(f, i1);
            Student b = fRead(f, i1 + 1);
            if (Compare(a, b, true) > 0)        // прізвища – за спаданням
                fChange(f, i1, i1 + 1);
        }

    return true;
}

// ---------------------------------------------------------------- індексне впорядкування
// Створює індексний файл: записує в нього числа 0, 1, 2, ... (номери записів
// основного файлу в природному порядку). Повертає true у разі успіху
bool CreateIndexFile(const char* fName, const char* idxName)
{
    int n = CountRecords(fName);
    if (n < 0)
        return false;

    ofstream g(idxName, ios::binary | ios::trunc);
    if (!g.is_open())
        return false;

    for (int i = 0; i < n; i++)
        g.write((char*)&i, sizeof(int));

    return true;
}

// Впорядковує індексний файл: міняє місцями лише номери записів (основний файл
// не змінюється) так, щоб читання за індексами давало порядок:
// курс ↑, оцінка з математики ↑, прізвище ↑. Повертає true у разі успіху
bool SortIndexFile(const char* fName, const char* idxName)
{
    fstream f(fName, ios::binary | ios::in);
    fstream g(idxName, ios::binary | ios::in | ios::out);
    if (!f.is_open() || !g.is_open())
        return false;

    g.seekg(0, ios::end);
    int size = (int)(g.tellg() / (long)sizeof(int));

    for (int i0 = 1; i0 < size; i0++)
        for (int i1 = 0; i1 < size - i0; i1++)
        {
            Student a = fRead(f, fReadIndex(g, i1));
            Student b = fRead(f, fReadIndex(g, i1 + 1));
            if (Compare(a, b, false) > 0)       // прізвища – за зростанням
                fChangeIndex(g, i1, i1 + 1);
        }

    return true;
}

// ---------------------------------------------------------------- бінарний пошук
// Бінарний пошук студента (за прізвищем, курсом і оцінкою з математики)
// у ФІЗИЧНО впорядкованому файлі. Повертає номер запису або -1, якщо не знайдено
int FindInSortedFile(const char* fName, const string& surname, const int course, const int math)
{
    fstream f(fName, ios::binary | ios::in);
    if (!f.is_open())
        return -1;

    Student key = MakeKey(surname, course, math);

    f.seekg(0, ios::end);
    int L = 0, R = (int)(f.tellg() / (long)sizeof(Student)) - 1;

    while (L <= R)
    {
        int m = (L + R) / 2;
        int c = Compare(fRead(f, m), key, true);    // файл впорядковано за спаданням прізвищ

        if (c == 0) return m;
        if (c < 0)  L = m + 1;
        else        R = m - 1;
    }
    return -1;
}

// Бінарний пошук студента через ІНДЕКСНИЙ файл (основний файл не впорядкований).
// Повертає номер запису в основному файлі або -1, якщо не знайдено
int FindByIndexFile(const char* fName, const char* idxName,
    const string& surname, const int course, const int math)
{
    fstream f(fName, ios::binary | ios::in);
    fstream g(idxName, ios::binary | ios::in);
    if (!f.is_open() || !g.is_open())
        return -1;

    Student key = MakeKey(surname, course, math);

    g.seekg(0, ios::end);
    int L = 0, R = (int)(g.tellg() / (long)sizeof(int)) - 1;

    while (L <= R)
    {
        int m = (L + R) / 2;
        int pos = fReadIndex(g, m);
        int c = Compare(fRead(f, pos), key, false); // індекс: прізвища за зростанням

        if (c == 0) return pos;
        if (c < 0)  L = m + 1;
        else        R = m - 1;
    }
    return -1;
}

// ---------------------------------------------------------------- виведення таблицею
// Виводить заголовок і шапку таблиці
void PrintTableHeader()
{
    cout << endl << "                         СПИСОК СТУДЕНТІВ" << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    cout << "| " << setw(3) << right << "No"
        << " | " << setw(15) << left << "Прізвище"
        << " | " << setw(5) << left << "Курс"
        << " | " << setw(25) << left << "Спеціальність"
        << " | " << setw(7) << left << "Фізика"
        << " | " << setw(4) << left << "Математика"
        << " | " << setw(11) << left << "Програмування"
        << " | " << setw(7) << left << "Числ. методи"
        << " | " << setw(8) << left << "Педагогіка" << " |" << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
}

// Виводить один рядок таблиці (9 клітинок): заповнена лише та клітинка
// третьої оцінки, яка відповідає спеціальності студента
void PrintStudentRow(const Student& s, const int number)
{
    cout << "| " << setw(3) << right << number
        << " | " << setw(15) << left << s.surname
        << " | " << setw(5) << left << s.course
        << " | " << setw(25) << left << SpecialtyName(s.specialty)
        << " | " << setw(7) << left << s.physics
        << " | " << setw(4) << left << s.math
        << " | ";

    switch (s.specialty)
    {
    case COMP_SCIENCE:
        cout << setw(11) << left << s.third.programming
            << " | " << setw(7) << " " << " | " << setw(8) << " ";
        break;
    case INFORMATICS:
        cout << setw(11) << " "
            << " | " << setw(7) << left << s.third.numericalMethods
            << " | " << setw(8) << " ";
        break;
    default:
        cout << setw(11) << " "
            << " | " << setw(7) << " "
            << " | " << setw(8) << left << s.third.pedagogy;
        break;
    }
    cout << " |" << endl;
}

// Виводить увесь файл таблицею (у порядку розміщення записів у файлі).
// Повертає true, якщо файл вдалося відкрити
bool PrintFile(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f.is_open())
        return false;

    PrintTableHeader();

    Student s;
    int i = 0;
    while (f.read((char*)&s, sizeof(Student)))
        PrintStudentRow(s, ++i);

    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    return true;
}

// Виводить файл таблицею у порядку, який задає індексний файл.
// Повертає true, якщо обидва файли вдалося відкрити
bool PrintFileByIndex(const char* fName, const char* idxName)
{
    fstream f(fName, ios::binary | ios::in);
    fstream g(idxName, ios::binary | ios::in);
    if (!f.is_open() || !g.is_open())
        return false;

    PrintTableHeader();

    int pos, i = 0;
    while (g.read((char*)&pos, sizeof(int)))
        PrintStudentRow(fRead(f, pos), ++i);

    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    return true;
}