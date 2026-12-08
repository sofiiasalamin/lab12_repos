#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstring>
#include <windows.h>
using namespace std;

const int SURNAME_LEN = 32; // максимальна довжина прізвища (разом з кінцевим нулем)

// спеціальність – перелік
enum Specialty
{
    COMPUTER_SCIENCE,        // Комп'ютерні науки
    INFORMATICS,             // Інформатика
    MATH_AND_ECONOMICS,      // Математика та економіка
    PHYSICS_AND_INFORMATICS, // Фізика та інформатика
    LABOR_TRAINING           // Трудове навчання
};

const int SPECIALTY_COUNT = 5; // кількість спеціальностей

// третя оцінка – об'єднання (використовується лише одне поле залежно від спеціальності)
union ThirdGrade
{
    int programming;      // для «Комп'ютерні науки»
    int numericalMethods; // для «Інформатика»
    int pedagogy;         // для всіх інших спеціальностей
};

// компонента файлу – структура з об'єднанням
struct Student
{
    char       surname[SURNAME_LEN];
    int        course;      // курс – ціле число
    Specialty  specialty;
    int        physics;
    int        math;
    ThirdGrade third;
};

// ---------- прототипи функцій (опис кожної – біля її реалізації нижче) ----------
const char* GetSpecialtyName(const Specialty specialty);
int         GetThirdGrade(const Student& s);
void        SetThirdGrade(Student& s, const int grade);

int         ReadInt(const char* prompt, const int minValue, const int maxValue);
Specialty   ReadSpecialty();
Student     ReadStudent();

void        CreateFile(const char* fName, const int count);
int         CountChars(const char* s);
void        PrintCell(const char* text, const int width);
void        PrintTable(const char* fName);

bool        HasNoThrees(const Student& s);
int         CountStudents(const char* fName);
int         CountStudentsWithoutThrees(const char* fName);
double      CalcPercentWithoutThrees(const char* fName);

bool        HasPhysics5Or4(const Student& s);
void        PrintSurnamesWithPhysics5Or4(const char* fName);

void        PrintMenu();

// ---------- main ----------
// Головна функція: запитує ім'я файлу та в циклі виконує дії за вибором з меню
int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    char fName[100];
    cout << "Введіть ім'я файлу: ";
    cin.getline(fName, sizeof(fName));

    int choice;
    do
    {
        PrintMenu();
        choice = ReadInt("Ваш вибір", 0, 4);

        switch (choice)
        {
        case 1:
        {
            int n = ReadInt("Кількість студентів", 1, 1000);
            CreateFile(fName, n);
            break;
        }
        case 2:
            PrintTable(fName);
            break;
        case 3:
        {
            if (CountStudents(fName) == 0)
                cout << "Файл порожній або не існує." << endl;
            else
                cout << "Процент студентів без трійок: "
                << fixed << setprecision(2)
                << CalcPercentWithoutThrees(fName) << " %" << endl;
            break;
        }
        case 4:
            PrintSurnamesWithPhysics5Or4(fName);
            break;
        }
    } while (choice != 0);

    return 0;
}

// ---------- меню ----------
// Виводить на екран меню програми (лише виведення, нічого не повертає)
void PrintMenu()
{
    cout << endl
        << "========== МЕНЮ ==========" << endl
        << " 1 - сформувати файл" << endl
        << " 2 - вивести файл у вигляді таблиці" << endl
        << " 3 - процент студентів без трійок" << endl
        << " 4 - прізвища студентів з оцінкою з фізики 5 або 4" << endl
        << " 0 - вихід" << endl;
}

// ---------- робота зі спеціальністю та об'єднанням ----------
// Повертає назву спеціальності (рядок) за значенням переліку,
// потрібна для виведення спеціальності в таблиці
const char* GetSpecialtyName(const Specialty specialty)
{
    switch (specialty)
    {
    case COMPUTER_SCIENCE:        return "Комп'ютерні науки";
    case INFORMATICS:             return "Інформатика";
    case MATH_AND_ECONOMICS:      return "Математика та економіка";
    case PHYSICS_AND_INFORMATICS: return "Фізика та інформатика";
    case LABOR_TRAINING:          return "Трудове навчання";
    }
    return "";
}

// Повертає третю оцінку студента: читає те поле об'єднання,
// яке відповідає його спеціальності (програмування / чисельні методи / педагогіка)
int GetThirdGrade(const Student& s)
{
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: return s.third.programming;
    case INFORMATICS:      return s.third.numericalMethods;
    default:               return s.third.pedagogy;
    }
}

// Записує третю оцінку студента в те поле об'єднання,
// яке відповідає його спеціальності
void SetThirdGrade(Student& s, const int grade)
{
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: s.third.programming = grade; break;
    case INFORMATICS:      s.third.numericalMethods = grade; break;
    default:               s.third.pedagogy = grade; break;
    }
}

// ---------- введення з контролем помилок ----------
// Зчитує з клавіатури ціле число в межах [minValue; maxValue];
// при помилці введення повторює запит і повертає коректне значення
int ReadInt(const char* prompt, const int minValue, const int maxValue)
{
    int x;
    while (true)
    {
        cout << prompt << " [" << minValue << ".." << maxValue << "]: ";
        if (cin >> x && x >= minValue && x <= maxValue)
        {
            cin.ignore(10000, '\n');
            return x;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка введення! Спробуйте ще раз." << endl;
    }
}

// Виводить список спеціальностей, зчитує вибір користувача
// і повертає обрану спеціальність як значення переліку
Specialty ReadSpecialty()
{
    for (int i = 0; i < SPECIALTY_COUNT; i++)
        cout << "  " << i + 1 << " - " << GetSpecialtyName((Specialty)i) << endl;

    int k = ReadInt("Спеціальність", 1, SPECIALTY_COUNT);
    return (Specialty)(k - 1);
}

// Зчитує з клавіатури дані одного студента (з перевіркою введення)
// і повертає заповнену структуру; запитує третю оцінку відповідно до спеціальності
Student ReadStudent()
{
    Student s;

    // прізвище зчитується прямо в символьний масив структури (як у посібнику: cin.getline)
    while (true)
    {
        cout << "Прізвище: ";
        cin.getline(s.surname, sizeof(s.surname));

        if (cin && s.surname[0] != '\0')    // зчитано, і рядок не порожній
            break;

        if (!cin)                           // прізвище задовге – потік у стані помилки
        {
            cin.clear();                    // скидаємо стан помилки
            cin.ignore(10000, '\n');        // відкидаємо решту рядка
        }
        cout << "Помилка введення! Прізвище не може бути порожнім або довшим за "
            << SURNAME_LEN - 1 << " символів." << endl;
    }

    s.course = ReadInt("Курс", 1, 6);
    s.specialty = ReadSpecialty();
    s.physics = ReadInt("Оцінка з фізики", 1, 5);
    s.math = ReadInt("Оцінка з математики", 1, 5);

    switch (s.specialty)
    {
    case COMPUTER_SCIENCE:
        SetThirdGrade(s, ReadInt("Оцінка з програмування", 1, 5));
        break;
    case INFORMATICS:
        SetThirdGrade(s, ReadInt("Оцінка з чисельних методів", 1, 5));
        break;
    default:
        SetThirdGrade(s, ReadInt("Оцінка з педагогіки", 1, 5));
        break;
    }
    return s;
}

// ---------- формування файлу ----------
// Формує бінарний файл: count разів зчитує студента з клавіатури
// і записує його у файл fName (старий вміст файлу очищується)
void CreateFile(const char* fName, const int count)
{
    ofstream f(fName, ios::binary);
    if (!f)
    {
        cout << "Файл не відкрито!" << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << endl << "Студент № " << i + 1 << endl;
        Student s = ReadStudent();
        f.write((char*)&s, sizeof(Student));
    }
}

// ---------- виведення файлу у вигляді таблиці ----------
// Повертає кількість символів (літер) у рядку, а не кількість байтів.
// Потрібна, бо setw() рахує байти, і таблиця з українським текстом "їде".
// Спочатку визначаємо, скільки байтів займає українська літера у цьому кодуванні:
// 1 байт (cp1251) – тоді символів стільки ж, скільки байтів;
// 2 байти (UTF-8) – тоді не рахуємо "байти-продовження" (вони мають вигляд 10xxxxxx)
int CountChars(const char* s)
{
    if (strlen("а") == 1)
        return (int)strlen(s);

    int k = 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (((unsigned char)s[i] & 0xC0) != 0x80)
            k++;
    return k;
}

// Виводить текст і доповнює його пробілами до ширини width (за кількістю символів)
void PrintCell(const char* text, const int width)
{
    cout << text;
    for (int k = CountChars(text); k < width; k++)
        cout << ' ';
}

// Виводить вміст файлу на екран у вигляді таблиці із заголовком і шапкою
// (9 клітинок; з трьох останніх заповнена лише одна – залежно від спеціальності)
void PrintTable(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f)
    {
        cout << "Файл не відкрито!" << endl;
        return;
    }

    // ширини клітинок (без пробілу після "|")
    const int W1 = 4, W2 = 20, W3 = 5, W4 = 25, W5 = 7,
        W6 = 11, W7 = 14, W8 = 14, W9 = 12;
    // повна ширина рядка: сума ширин + по 2 символи ("| ") на клітинку + завершальне "|"
    const int total = W1 + W2 + W3 + W4 + W5 + W6 + W7 + W8 + W9 + 2 * 9 + 1;
    const string line(total, '-');

    cout << endl;
    PrintCell("", (total - CountChars("СПИСОК СТУДЕНТІВ")) / 2);   // відступ для центрування
    cout << "СПИСОК СТУДЕНТІВ" << endl;
    cout << line << endl;

    // шапка таблиці
    cout << "| "; PrintCell("№", W1);
    cout << "| "; PrintCell("Прізвище", W2);
    cout << "| "; PrintCell("Курс", W3);
    cout << "| "; PrintCell("Спеціальність", W4);
    cout << "| "; PrintCell("Фізика", W5);
    cout << "| "; PrintCell("Математика", W6);
    cout << "| "; PrintCell("Програмування", W7);
    cout << "| "; PrintCell("Числ. методи", W8);
    cout << "| "; PrintCell("Педагогіка", W9);
    cout << "|" << endl;
    cout << line << endl;

    Student s;
    int i = 0;
    while (f.read((char*)&s, sizeof(Student)))
    {
        i++;
        cout << "| " << setw(W1) << left << i;
        cout << "| "; PrintCell(s.surname, W2);
        cout << "| " << setw(W3) << left << s.course;
        cout << "| "; PrintCell(GetSpecialtyName(s.specialty), W4);
        cout << "| " << setw(W5) << left << s.physics;
        cout << "| " << setw(W6) << left << s.math;

        // заповнена лише одна з трьох клітинок – залежно від спеціальності
        cout << "| ";
        if (s.specialty == COMPUTER_SCIENCE)
            cout << setw(W7) << left << s.third.programming;
        else
            PrintCell("", W7);

        cout << "| ";
        if (s.specialty == INFORMATICS)
            cout << setw(W8) << left << s.third.numericalMethods;
        else
            PrintCell("", W8);

        cout << "| ";
        if (s.specialty != COMPUTER_SCIENCE && s.specialty != INFORMATICS)
            cout << setw(W9) << left << s.third.pedagogy;
        else
            PrintCell("", W9);

        cout << "|" << endl;
    }
    cout << line << endl;
}

// ---------- завдання 1: процент студентів без трійок ----------
// Перевіряє одного студента: повертає true, якщо всі його оцінки
// (фізика, математика, третя) – «4» або «5», тобто трійок немає
bool HasNoThrees(const Student& s)
{
    return s.physics >= 4 && s.math >= 4 && GetThirdGrade(s) >= 4;
}

// Повертає загальну кількість студентів (компонент) у файлі;
// якщо файл не відкрито – повертає 0
int CountStudents(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f)
        return 0;

    Student s;
    int k = 0;
    while (f.read((char*)&s, sizeof(Student)))
        k++;
    return k;
}

// Послідовно переглядає файл і повертає кількість студентів,
// які вчаться без трійок
int CountStudentsWithoutThrees(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f)
        return 0;

    Student s;
    int k = 0;
    while (f.read((char*)&s, sizeof(Student)))
        if (HasNoThrees(s))
            k++;
    return k;
}

// Обчислює і повертає процент студентів без трійок від усіх студентів файлу
// (завдання 1); для порожнього файлу повертає 0
double CalcPercentWithoutThrees(const char* fName)
{
    int total = CountStudents(fName);
    if (total == 0)
        return 0;
    return 100.0 * CountStudentsWithoutThrees(fName) / total;
}

// ---------- завдання 2: прізвища студентів з фізики «5» або «4» ----------
// Перевіряє одного студента: повертає true, якщо оцінка з фізики – «5» або «4»
bool HasPhysics5Or4(const Student& s)
{
    return s.physics == 5 || s.physics == 4;
}

// Послідовно переглядає файл і виводить прізвища студентів, які отримали
// з фізики «5» або «4» (завдання 2); якщо таких немає – виводить повідомлення
void PrintSurnamesWithPhysics5Or4(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f)
    {
        cout << "Файл не відкрито!" << endl;
        return;
    }

    cout << endl << "Студенти, які отримали з фізики оцінки \"5\" або \"4\":" << endl;

    Student s;
    bool found = false;
    while (f.read((char*)&s, sizeof(Student)))
        if (HasPhysics5Or4(s))
        {
            cout << "  " << s.surname << endl;
            found = true;
        }

    if (!found)
        cout << "  Таких студентів немає." << endl;
}