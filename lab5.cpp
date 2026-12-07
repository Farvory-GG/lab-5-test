#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "calc.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Point { double x; double y; bool defined; };

// Читання параметрів з будь-якого потоку (клавіатура або файл)
void readParams(istream& in, bool prompt, int& n, double& a, double& b, double& h)
{
    if (prompt) cout << "n (від 1 до 1000): ";
    n = readInt(in);
    if (prompt) cout << "a: ";
    a = readDouble(in);
    if (prompt) cout << "b: ";
    b = readDouble(in);
    if (prompt) cout << "h: ";
    h = readDouble(in);
    checkValidParams(n, a, b, h);
}

// Обчислення таблиці; невизначені значення позначаються прапорцем
vector<Point> calculateTable(int n, double a, double b, double h)
{
    vector<Point> table;
    int steps = static_cast<int>(floor((b - a) / h + 1e-9));
    for (int k = 0; k <= steps; k++) {
        double x = a + k * h;
        if (fabs(x) < 1e-9) x = 0;
        try {
            table.push_back({ x, calculate(x, n), true });
        }
        catch (const domain_error&) {
            table.push_back({ x, 0, false });
        }
    }
    return table;
}

// Виведення таблиці в будь-який потік (екран або файл)
void printTable(ostream& out, const vector<Point>& table)
{
    out << setw(8) << "x" << setw(16) << "y" << endl;
    for (const Point& p : table) {
        out << setw(8) << p.x << setw(16) << right;
        if (p.defined) out << p.y;
        else out << " не визначено";
        out << endl;
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int choice;
    do {
        try {
            int n; double a, b, h;
            cout << "\n1 - ввести з клавіатури, 2 - прочитати з input.txt\nВибір: ";
            int source = readInt(cin);
            if (source == 2) {
                ifstream fin("input.txt");
                if (!fin) throw runtime_error("не вдалося відкрити файл input.txt");
                readParams(fin, false, n, a, b, h);
            }
            else if (source == 1) {
                readParams(cin, true, n, a, b, h);
            }
            else {
                throw invalid_argument("потрібно ввести 1 або 2");
            }
            vector<Point> table = calculateTable(n, a, b, h);
            cout << endl;
            printTable(cout, table);
            cout << "Зберегти у result.txt? (1 - так, 0 - ні): ";
            if (readInt(cin) == 1) {
                ofstream fout("result.txt");
                printTable(fout, table);
                cout << "Результати записано" << endl;
            }
        }
        catch (const exception& e) {
            cout << "Помилка: " << e.what() << endl;
            cin.clear();
        }
        cout << "1 - новий розрахунок, 0 - вихід: ";
        try { choice = readInt(cin); }
        catch (...) { choice = 0; }
    } while (choice == 1);
    return 0;
}
