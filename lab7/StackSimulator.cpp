#include "StackSimulator.h"

StackSimulator::StackSimulator(double pushProb, double popProb, int steps, int experiments)
    : mu(pushProb), eta(popProb), stepsCount(steps), experimentsCount(experiments) {
    if (mu < 0.0 || mu > 1.0 || eta < 0.0 || eta > 1.0) {
        throw invalid_argument("Probabilities mu and eta must be in range [0.0, 1.0]!");
    }
    if (stepsCount <= 0 || experimentsCount <= 0) {
        throw invalid_argument("Steps count and experiments count must be greater than 0!");
    }

    random_device rd;
    rng.seed(rd());
}

size_t StackSimulator::RunSingleExperiment() {
    stack<int> numStack; // Контейнерний адаптер STL для зберігання чисел
    size_t currentMaxSize = 0;

    uniform_real_distribution<double> probDist(0.0, 1.0);
    uniform_int_distribution<int> valueDist(1, 1000);

    for (int step = 0; step < stepsCount; ++step) {
        // 1. Занесення даних у стек з імовірністю mu
        if (probDist(rng) < mu) {
            int randomValue = valueDist(rng);
            numStack.push(randomValue);
        }

        // 2. Зчитування та видалення даних зі стека з імовірністю eta
        if (probDist(rng) < eta && !numStack.empty()) {
            int topValue = numStack.top(); // Зчитування верхнього елемента
            (void)topValue;
            numStack.pop();                // Вилучення зі стека
        }

        // 3. Фіксація максимально необхідного розміру стека
        if (numStack.size() > currentMaxSize) {
            currentMaxSize = numStack.size();
        }
    }

    return currentMaxSize;
}

double StackSimulator::RunSimulation() {
    maxSizesHistory.clear();
    maxSizesHistory.reserve(experimentsCount);

    for (int i = 0; i < experimentsCount; ++i) {
        size_t maxInRun = RunSingleExperiment();
        maxSizesHistory.push_back(maxInRun);
    }

    // Обхід вектора результатів за допомогою константного ітератора STL
    size_t sumOfMaxSizes = 0;
    for (vector<size_t>::const_iterator it = maxSizesHistory.begin(); it != maxSizesHistory.end(); ++it) {
        sumOfMaxSizes += *it;
    }

    return static_cast<double>(sumOfMaxSizes) / maxSizesHistory.size();
}

void StackSimulator::PrintReport() const {
    if (maxSizesHistory.empty()) {
        cout << "Simulation has not been run yet." << endl;
        return;
    }

    cout << "\n--- Simulation Parameters ---" << endl;
    cout << "Push probability (mu):   " << mu << endl;
    cout << "Pop probability (eta):   " << eta << endl;
    cout << "Steps per experiment:    " << stepsCount << endl;
    cout << "Total experiments:       " << experimentsCount << endl;

    cout << "Peak stack sizes (first 10 runs): ";
    int shown = 0;
    for (vector<size_t>::const_iterator it = maxSizesHistory.begin();
         it != maxSizesHistory.end() && shown < 10; ++it, ++shown) {
        cout << *it << " ";
    }
    if (maxSizesHistory.size() > 10) cout << "...";
    cout << endl;
}