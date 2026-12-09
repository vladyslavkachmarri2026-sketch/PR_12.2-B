#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <windows.h>
using namespace std;

enum Specialty { KN, INF, ME, FI, TN }; // спеціальності

string specialtyStr[] = { "Комп. науки", "Інформатика",
                          "Мат. та екон.", "Фіз. та інф.",
                          "Труд. навчання" };

union Third // третя оцінка залежить від спеціальності
{
    int programming; // КН – програмування
    int numerical;   // Інформатика – чисельні методи
    int pedagogy;    // решта – педагогіка
};

struct Student
{
    char surname[64]; // прізвище
    int course;       // курс
    Specialty spec;   // спеціальність
    int physics;      // оцінка з фізики
    int math;         // оцінка з математики
    Third third;      // третя оцінка
};

int  InputMark(const char* subject);              // введення оцінки 1..5 з контролем
void CreateBIN(char* fname);                      // формування файлу
void PrintBIN(char* fname);                       // виведення таблиці
void CountPhysicsMarks(char* fname, int& k5, int& k4, int& k3);
int  CountPhysMath45(char* fname);

int main()
{
    SetConsoleCP(1251);       // кодування введення
    SetConsoleOutputCP(1251); // кодування виведення

    char fname[100]; // ім'я файлу
    cout << "enter file name: "; cin >> fname;

    CreateBIN(fname); // ввели дані з клавіатури
    PrintBIN(fname);  // вивели таблицю на екран

    int k5, k4, k3;
    CountPhysicsMarks(fname, k5, k4, k3);
    cout << "Physics: k(5) = " << k5
        << ", k(4) = " << k4
        << ", k(3) = " << k3 << endl;

    cout << "Physics and math both 4 or 5: "
        << CountPhysMath45(fname) << " students" << endl;

    return 0;
}

int InputMark(const char* subject)
{
    int m;
    do
    {
        cout << "  " << subject << " (1-5): "; cin >> m;
    } while (m < 1 || m > 5);
    return m;
}

void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary); // відкрили файл для запису
    Student s;
    char ch;  // відповідь користувача – чи продовжувати введення
    int spec; // номер спеціальності
    do
    {
        cout << "surname: "; cin >> s.surname;

        do
        {
            cout << "course (1-6): "; cin >> s.course;
        } while (s.course < 1 || s.course > 6);

        do
        {
            cout << "specialty (0 - Computer science, 1 - Informatics, "
                "2 - Math & economics, 3 - Physics & informatics, "
                "4 - Labor training): ";
            cin >> spec;
        } while (spec < 0 || spec > 4);
        s.spec = (Specialty)spec;

        s.physics = InputMark("physics");
        s.math = InputMark("math");

        switch (s.spec)
        {
        case KN:
            s.third.programming = InputMark("programming");
            break;
        case INF:
            s.third.numerical = InputMark("numerical methods");
            break;
        default:
            s.third.pedagogy = InputMark("pedagogy");
            break;
        }

        fout.write((char*)&s, sizeof(Student)); // записали структуру у файл

        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary); // відкрили файл для зчитування
    Student s;
    int i = 0; // порядковий номер студента

    // ширина таблиці: (2+10+4+14+4+4+5+4+4) + 9*3 + 1 = 79
    string line(79, '-');
    string dline(79, '=');

    cout << dline << endl;
    cout << "| " << setw(2) << right << "№" << " "
        << "| " << setw(10) << left << "Прізвище" << " "
        << "| " << setw(4) << right << "Курс" << " "
        << "| " << setw(14) << left << "Спеціальність" << " "
        << "| " << setw(4) << right << "Фіз." << " "
        << "| " << setw(4) << right << "Мат." << " "
        << "| " << setw(5) << right << "Прог." << " "
        << "| " << setw(4) << right << "Чис." << " "
        << "| " << setw(4) << right << "Пед." << " |" << endl;
    cout << line << endl;

    while (fin.read((char*)&s, sizeof(Student))) // поки можна прочитати запис
    {
        i++;
        cout << "| " << setw(2) << right << i << " "
            << "| " << setw(10) << left << s.surname << " "
            << "| " << setw(4) << right << s.course << " "
            << "| " << setw(14) << left << specialtyStr[s.spec] << " "
            << "| " << setw(4) << right << s.physics << " "
            << "| " << setw(4) << right << s.math << " ";

        switch (s.spec)
        {
        case KN:
            cout << "| " << setw(5) << right << s.third.programming << " "
                << "| " << setw(4) << "" << " "
                << "| " << setw(4) << "" << " |" << endl;
            break;
        case INF:
            cout << "| " << setw(5) << "" << " "
                << "| " << setw(4) << right << s.third.numerical << " "
                << "| " << setw(4) << "" << " |" << endl;
            break;
        default:
            cout << "| " << setw(5) << "" << " "
                << "| " << setw(4) << "" << " "
                << "| " << setw(4) << right << s.third.pedagogy << " |" << endl;
            break;
        }
    }
    cout << dline << endl << endl;
}

// Обчислює кількість оцінок 5, 4, 3 з фізики
void CountPhysicsMarks(char* fname, int& k5, int& k4, int& k3)
{
    ifstream f(fname, ios::binary);
    Student s;
    k5 = k4 = k3 = 0;
    while (f.read((char*)&s, sizeof(Student)))
    {
        switch (s.physics)
        {
        case 5: k5++; break;
        case 4: k4++; break;
        case 3: k3++; break;
        }
    }
}

// Обчислює кількість студентів, які отримали і з фізики, і з математики 4 або 5
int CountPhysMath45(char* fname)
{
    ifstream f(fname, ios::binary);
    Student s;
    int k = 0;
    while (f.read((char*)&s, sizeof(Student)))
        if ((s.physics == 4 || s.physics == 5) &&
            (s.math == 4 || s.math == 5))
            k++;
    return k;
}