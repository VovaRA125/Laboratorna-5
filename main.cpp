#include "calc.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;

void readParamsFromKeyboard(int& n, double& a, double& b, double& h)
{
    cout << "Введіть n (n >= 4): ";
    cin >> n;
    checkValidInput();
    checkValidParams(n);
    cout << "Введіть початок інтервалу a: ";
    cin >> a;
    checkValidInput();
    cout << "Введіть кінець інтервалу b: ";
    cin >> b;
    checkValidInput();
    cout << "Введіть крок h: ";
    cin >> h;
    checkValidInput();
    checkValidRange(a, b, h);
}

void printTable(const vector<Point>& points)
{
    cout << setw(7) << "№" << setw(12) << "x" << setw(22) << "y" << endl;
    cout << fixed << setprecision(3);
    for (size_t k = 0; k < points.size(); k++)
        cout << setw(4) << k + 1 << setw(12) << points[k].x << setw(22) << points[k].y << endl;
}

int main()
{
    system("chcp 65001 > nul");

    while (true)
    {
        int choice;
        cout << endl << "1 - ввести дані з клавіатури" << endl;
        cout << "2 - зчитати дані з файлу" << endl;
        cout << "0 - вихід" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;
        if (cin.eof())
            break;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: Потрібно ввести 0, 1 або 2" << endl;
            continue;
        }
        if (choice == 0)
            break;

        try
        {
            int n;
            double a, b, h;
            if (choice == 1)
                readParamsFromKeyboard(n, a, b, h);
            else if (choice == 2)
            {
                string inputName;
                cout << "Введіть назву файлу з даними: ";
                cin >> inputName;
                readParamsFromFile(inputName, n, a, b, h);
                cout << "Зчитано: n = " << n << ", a = " << a << ", b = " << b << ", h = " << h << endl;
            }
            else
                throw "Потрібно ввести 0, 1 або 2";

            vector<Point> points = calculateRange(n, a, b, h);
            printTable(points);

            Point minPoint, maxPoint;
            findMinMax(points, minPoint, maxPoint);
            cout << "Кількість точок: " << points.size() << endl;
            cout << "Найменше y = " << minPoint.y << " при x = " << minPoint.x << endl;
            cout << "Найбільше y = " << maxPoint.y << " при x = " << maxPoint.x << endl;
            cout.unsetf(ios::fixed);

            char answer;
            cout << "Записати результати у файл? (y/n): ";
            cin >> answer;
            if (answer == 'y' || answer == 'Y')
            {
                string outputName;
                cout << "Введіть назву файлу для результатів: ";
                cin >> outputName;
                saveTable(outputName, n, points);
                cout << "Результати записано у файл " << outputName << endl;
            }
        }
        catch (const char* ex)
        {
            cout << "Помилка: " << ex << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
        catch (...)
        {
            cout << "Невідома помилка" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    cout << "Роботу завершено" << endl;
    return 0;
}
