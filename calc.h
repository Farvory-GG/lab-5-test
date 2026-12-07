#pragma once
#include <istream>
#include <string>

// Перевірка параметрів; кидає invalid_argument
void checkValidParams(int n, double a, double b, double h);

// Читання чисел; кидають invalid_argument, якщо введено не число
int readInt(std::istream &in);
double readDouble(std::istream &in);

// Гілки формули
double calcNegative(double x, int n);   // x < 0
double calcPositive(double x, int n);   // x >= 0, кидає domain_error при i == j

// Загальна функція обчислення y
double calculate(double x, int n);
