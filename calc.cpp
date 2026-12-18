#include "calc.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>
using namespace std;

void checkValidInput()
{
    if (cin.fail())
        throw "Некоректне введення: очікувалось число";
    int next = cin.peek();
    if (next != EOF && !isspace(next))
        throw "Некоректне введення: зайві символи після числа";
}

void checkValidParams(int n)
{
    if (n < 4)
        throw "Значення n має бути не менше 4";
}

void checkValidRange(double a, double b, double h)
{
    if (h <= 0)
        throw "Крок h має бути більшим за 0";
    if (a > b)
        throw "Початок інтервалу a не може бути більшим за кінець b";
}

double calculate(int n, double x)
{
    double y;
    if (x < 0)
    {
        y = 1;
        for (int j = 2; j <= n - 2; j++)
            y *= (j + 1);
    }
    else
    {
        y = 0;
        for (int i = 0; i <= n - 1; i++)
        {
            double p = 1;
            for (int j = 0; j <= n - 1; j++)
                p *= (x + i + j * j);
            y += p;
        }
    }
    return y;
}

void readParamsFromFile(const string& fileName, int& n, double& a, double& b, double& h)
{
    ifstream fin(fileName);
    if (!fin)
        throw "Не вдалося відкрити файл з вхідними даними";
    if (!(fin >> n >> a >> b >> h))
        throw "Файл з вхідними даними має містити чотири числа: n a b h";
    string rest;
    if (fin >> rest)
        throw "У файлі з вхідними даними є зайві дані";
    checkValidParams(n);
    checkValidRange(a, b, h);
}

vector<Point> calculateRange(int n, double a, double b, double h)
{
    checkValidParams(n);
    checkValidRange(a, b, h);
    vector<Point> points;
    for (int k = 0; a + k * h <= b + h * 1e-9; k++)
    {
        double x = a + k * h;
        points.push_back({ x, calculate(n, x) });
    }
    return points;
}

void findMinMax(const vector<Point>& points, Point& minPoint, Point& maxPoint)
{
    if (points.empty())
        throw "Немає обчислених значень";
    minPoint = points[0];
    maxPoint = points[0];
    for (const Point& p : points)
    {
        if (p.y < minPoint.y)
            minPoint = p;
        if (p.y > maxPoint.y)
            maxPoint = p;
    }
}

void saveTable(const string& fileName, int n, const vector<Point>& points)
{
    ofstream fout(fileName);
    if (!fout)
        throw "Не вдалося створити файл для результатів";
    fout << "n = " << n << endl;
    fout << setw(7) << "№" << setw(12) << "x" << setw(22) << "y" << endl;
    fout << fixed << setprecision(3);
    for (size_t k = 0; k < points.size(); k++)
        fout << setw(4) << k + 1 << setw(12) << points[k].x << setw(22) << points[k].y << endl;
}
