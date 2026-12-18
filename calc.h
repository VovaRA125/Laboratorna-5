#ifndef CALC_H
#define CALC_H

#include <string>
#include <vector>

void checkValidInput();
void checkValidParams(int n);
void checkValidRange(double a, double b, double h);
double calculate(int n, double x);

struct Point
{
    double x;
    double y;
};

void readParamsFromFile(const std::string& fileName, int& n, double& a, double& b, double& h);
std::vector<Point> calculateRange(int n, double a, double b, double h);
void findMinMax(const std::vector<Point>& points, Point& minPoint, Point& maxPoint);
void saveTable(const std::string& fileName, int n, const std::vector<Point>& points);

#endif
