#include "calc.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <cstdio>
using namespace std;

struct AssertFailed
{
    string message;
};

namespace Assert
{
    void AreEqual(double expected, double actual)
    {
        if (fabs(expected - actual) > 1e-9 * (fabs(expected) > 1 ? fabs(expected) : 1))
        {
            ostringstream s;
            s << "очікувалось <" << expected << ">, отримано <" << actual << ">";
            throw AssertFailed{ s.str() };
        }
    }
    void IsTrue(bool condition)
    {
        if (!condition)
            throw AssertFailed{ "умова хибна" };
    }
    void Fail()
    {
        throw AssertFailed{ "Assert::Fail()" };
    }
}

struct TestMethod
{
    string testClass;
    string name;
    void (*body)();
};

void readFrom(const string& text, int& value)
{
    static istringstream in;
    in.clear();
    in.str(text);
    cin.rdbuf(in.rdbuf());
    cin.clear();
    cin >> value;
}

void calculate_get4andMinus1_3returned()
{
    int n = 4;
    double x = -1;
    double expected = 3;
    double actual = calculate(n, x);
    Assert::AreEqual(expected, actual);
}

void calculate_get6andMinus5_60returned()
{
    Assert::AreEqual(60, calculate(6, -5));
}

void calculate_get4and0_1504returned()
{
    Assert::AreEqual(1504, calculate(4, 0));
}

void calculate_get4and1_3584returned()
{
    Assert::AreEqual(3584, calculate(4, 1));
}

void calculate_get5and0_69580returned()
{
    Assert::AreEqual(69580, calculate(5, 0));
}

void checkValidParams_get10_exceptionNotThrown()
{
    try
    {
        checkValidParams(10);
        Assert::IsTrue(true);
    }
    catch (const char*)
    {
        Assert::Fail();
    }
}

void checkValidParams_get4_exceptionNotThrown()
{
    try
    {
        checkValidParams(4);
        Assert::IsTrue(true);
    }
    catch (const char*)
    {
        Assert::Fail();
    }
}

void checkValidParams_get3_exceptionThrown()
{
    try
    {
        checkValidParams(3);
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void checkValidRange_get0and2and05_exceptionNotThrown()
{
    try
    {
        checkValidRange(0, 2, 0.5);
        Assert::IsTrue(true);
    }
    catch (const char*)
    {
        Assert::Fail();
    }
}

void checkValidRange_getStep0_exceptionThrown()
{
    try
    {
        checkValidRange(0, 2, 0);
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void checkValidRange_getAGreaterB_exceptionThrown()
{
    try
    {
        checkValidRange(5, 1, 1);
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void checkValidInput_get7_exceptionNotThrown()
{
    int n;
    readFrom("7", n);
    try
    {
        checkValidInput();
        Assert::IsTrue(n == 7);
    }
    catch (const char*)
    {
        Assert::Fail();
    }
}

void checkValidInput_getLetters_exceptionThrown()
{
    int n;
    readFrom("abc", n);
    try
    {
        checkValidInput();
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void checkValidInput_get4point5_exceptionThrown()
{
    int n;
    readFrom("4.5", n);
    try
    {
        checkValidInput();
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void writeFile(const string& name, const string& text)
{
    ofstream f(name);
    f << text;
}

void readParamsFromFile_getValidFile_paramsRead()
{
    writeFile("test_input.txt", "5 0 2 0.5");
    int n;
    double a, b, h;
    readParamsFromFile("test_input.txt", n, a, b, h);
    Assert::AreEqual(5, n);
    Assert::AreEqual(0, a);
    Assert::AreEqual(2, b);
    Assert::AreEqual(0.5, h);
    remove("test_input.txt");
}

void readParamsFromFile_getMissingFile_exceptionThrown()
{
    int n;
    double a, b, h;
    try
    {
        readParamsFromFile("no_such_file.txt", n, a, b, h);
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void readParamsFromFile_getLetters_exceptionThrown()
{
    writeFile("test_input.txt", "5 abc 2 0.5");
    int n;
    double a, b, h;
    bool thrown = false;
    try
    {
        readParamsFromFile("test_input.txt", n, a, b, h);
    }
    catch (const char*)
    {
        thrown = true;
    }
    remove("test_input.txt");
    Assert::IsTrue(thrown);
}

void readParamsFromFile_getN3_exceptionThrown()
{
    writeFile("test_input.txt", "3 0 2 0.5");
    int n;
    double a, b, h;
    bool thrown = false;
    try
    {
        readParamsFromFile("test_input.txt", n, a, b, h);
    }
    catch (const char*)
    {
        thrown = true;
    }
    remove("test_input.txt");
    Assert::IsTrue(thrown);
}

void calculateRange_get5and0and2and05_5pointsReturned()
{
    vector<Point> points = calculateRange(5, 0, 2, 0.5);
    Assert::AreEqual(5, points.size());
    Assert::AreEqual(0, points[0].x);
    Assert::AreEqual(69580, points[0].y);
    Assert::AreEqual(2, points[4].x);
    Assert::AreEqual(285860, points[4].y);
}

void calculateRange_getStep0_exceptionThrown()
{
    try
    {
        calculateRange(5, 0, 2, 0);
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void findMinMax_getThreePoints_minAndMaxFound()
{
    vector<Point> points = { { -1, 12 }, { 0, 69580 }, { 1, 148960 } };
    Point minPoint, maxPoint;
    findMinMax(points, minPoint, maxPoint);
    Assert::AreEqual(-1, minPoint.x);
    Assert::AreEqual(12, minPoint.y);
    Assert::AreEqual(1, maxPoint.x);
    Assert::AreEqual(148960, maxPoint.y);
}

void findMinMax_getEmpty_exceptionThrown()
{
    vector<Point> points;
    Point minPoint, maxPoint;
    try
    {
        findMinMax(points, minPoint, maxPoint);
        Assert::Fail();
    }
    catch (const char*)
    {
        Assert::IsTrue(true);
    }
}

void saveTable_getTwoPoints_fileWithFourLinesCreated()
{
    vector<Point> points = { { 0, 1504 }, { 1, 3584 } };
    saveTable("test_output.txt", 4, points);
    ifstream fin("test_output.txt");
    string line;
    int lines = 0;
    while (getline(fin, line))
        lines++;
    fin.close();
    remove("test_output.txt");
    Assert::AreEqual(4, lines);
}

int main()
{
    system("chcp 65001 > nul");
    streambuf* original = cin.rdbuf();

    vector<TestMethod> tests = {
        { "calculate_Tests", "calculate_get4andMinus1_3returned", calculate_get4andMinus1_3returned },
        { "calculate_Tests", "calculate_get6andMinus5_60returned", calculate_get6andMinus5_60returned },
        { "calculate_Tests", "calculate_get4and0_1504returned", calculate_get4and0_1504returned },
        { "calculate_Tests", "calculate_get4and1_3584returned", calculate_get4and1_3584returned },
        { "calculate_Tests", "calculate_get5and0_69580returned", calculate_get5and0_69580returned },
        { "checkValidParams_Tests", "checkValidParams_get10_exceptionNotThrown", checkValidParams_get10_exceptionNotThrown },
        { "checkValidParams_Tests", "checkValidParams_get4_exceptionNotThrown", checkValidParams_get4_exceptionNotThrown },
        { "checkValidParams_Tests", "checkValidParams_get3_exceptionThrown", checkValidParams_get3_exceptionThrown },
        { "checkValidRange_Tests", "checkValidRange_get0and2and05_exceptionNotThrown", checkValidRange_get0and2and05_exceptionNotThrown },
        { "checkValidRange_Tests", "checkValidRange_getStep0_exceptionThrown", checkValidRange_getStep0_exceptionThrown },
        { "checkValidRange_Tests", "checkValidRange_getAGreaterB_exceptionThrown", checkValidRange_getAGreaterB_exceptionThrown },
        { "checkValidInput_Tests", "checkValidInput_get7_exceptionNotThrown", checkValidInput_get7_exceptionNotThrown },
        { "checkValidInput_Tests", "checkValidInput_getLetters_exceptionThrown", checkValidInput_getLetters_exceptionThrown },
        { "checkValidInput_Tests", "checkValidInput_get4point5_exceptionThrown", checkValidInput_get4point5_exceptionThrown },
        { "readParamsFromFile_Tests", "readParamsFromFile_getValidFile_paramsRead", readParamsFromFile_getValidFile_paramsRead },
        { "readParamsFromFile_Tests", "readParamsFromFile_getMissingFile_exceptionThrown", readParamsFromFile_getMissingFile_exceptionThrown },
        { "readParamsFromFile_Tests", "readParamsFromFile_getLetters_exceptionThrown", readParamsFromFile_getLetters_exceptionThrown },
        { "readParamsFromFile_Tests", "readParamsFromFile_getN3_exceptionThrown", readParamsFromFile_getN3_exceptionThrown },
        { "calculateRange_Tests", "calculateRange_get5and0and2and05_5pointsReturned", calculateRange_get5and0and2and05_5pointsReturned },
        { "calculateRange_Tests", "calculateRange_getStep0_exceptionThrown", calculateRange_getStep0_exceptionThrown },
        { "findMinMax_Tests", "findMinMax_getThreePoints_minAndMaxFound", findMinMax_getThreePoints_minAndMaxFound },
        { "findMinMax_Tests", "findMinMax_getEmpty_exceptionThrown", findMinMax_getEmpty_exceptionThrown },
        { "saveTable_Tests", "saveTable_getTwoPoints_fileWithFourLinesCreated", saveTable_getTwoPoints_fileWithFourLinesCreated },
    };

    int passed = 0, failed = 0;
    string currentClass;
    for (const TestMethod& t : tests)
    {
        if (t.testClass != currentClass)
        {
            currentClass = t.testClass;
            cout << currentClass << endl;
        }
        try
        {
            t.body();
            cout << "  [PASSED] " << t.name << endl;
            passed++;
        }
        catch (const AssertFailed& e)
        {
            cout << "  [FAILED] " << t.name << " - " << e.message << endl;
            failed++;
        }
        cin.rdbuf(original);
    }

    cout << endl << "Підсумок: " << (failed == 0 ? "усі тести пройдено" : "є тести, що не пройшли") << endl;
    cout << "  Пройдено: " << passed << endl;
    cout << "  Не пройдено: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
