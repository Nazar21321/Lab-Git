#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <locale>
#include <windows.h>

using namespace std;

void checkValidInput()
{
    if (cin.fail())
    {
        throw "Incorrect input";
    }
}

void checkValidParams(int n)
{
    if (n < 3)
    {
        throw "Input incorrect";
    }
}

void checkIntervalParams(double a, double b, double h)
{
    if (h <= 0 || a > b)
    {
        throw "Input incorrect";
    }
}

void checkSaveChoice(int choice)
{
    if (choice != 0 && choice != 1)
    {
        throw "Error";
    }
}

double calculate(int n, double x)
{
    double y = 0;

    if (x <= 0)
    {
        for (int i = 2; i <= n - 1; i++)
        {
            y += x / i;
        }
    }
    else
    {
        for (int i = 0; i <= n - 1; i++)
        {
            for (int j = 0; j <= i; j++)
            {
                y += (double)i / (j + x);
            }
        }
    }

    return y;
}

string formatResultLine(int n, double x, double y)
{
    ostringstream oss;
    oss << "n= " << n << "; x= " << x << "; y= " << y;
    return oss.str();
}

#ifndef UNIT_TEST
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "UKR");

    int n;
    double a, b, h;
    int saveChoice;
    string fileName = "results.txt";

    try
    {
        cout << "Введіть значення n: ";
        cin >> n;
        checkValidInput();
        checkValidParams(n);

        cout << "Введіть a: ";
        cin >> a;
        checkValidInput();

        cout << "Введіть b: ";
        cin >> b;
        checkValidInput();

        cout << "Введіть h: ";
        cin >> h;
        checkValidInput();
        checkIntervalParams(a, b, h);

        cout << "Записати у файл? (1 - так, 0 - ні): ";
        cin >> saveChoice;
        checkValidInput();
        checkSaveChoice(saveChoice);

        ofstream fout;
        if (saveChoice == 1)
        {
            fout.open(fileName);
            if (!fout.is_open())
            {
                throw "File open error";
            }
        }

        for (double x = a; x <= b + 1e-12; x += h)
        {
            double currentX = (x > b) ? b : x;
            double y = calculate(n, currentX);
            string line = formatResultLine(n, currentX, y);

            cout << line << endl;

            if (saveChoice == 1)
            {
                fout << line << endl;
            }
        }

        if (saveChoice == 1)
        {
            fout.close();
        }
    }
    catch (const char* ex)
    {
        cout << ex << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
        return -2;
    }

    return 0;
}
#endif
