#pragma once

#include <iostream>
#include <stack>
#include <vector>
#include <random>
#include <stdexcept>
#include <iomanip>

using namespace std;

class StackSimulator {
private:
    double mu;
    double eta;
    int stepsCount;
    int experimentsCount;
    vector<size_t> maxSizesHistory;
    mt19937 rng;                    // Генератор випадкових чисел
public:
    StackSimulator(double pushProb, double popProb, int steps, int experiments);
    // Проводить один експеримент зі стеком і повертає його максимальний розмір
    size_t RunSingleExperiment();
    // Проводить серію експериментів та обчислює середній максимальний розмір через ітератор
    double RunSimulation();
    // Виводить результати та статистику на екран
    void PrintReport() const;
};