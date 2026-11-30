#include <iostream>
#include <limits>
#include "StackSimulator.h"

using namespace std;

void ExecuteTest(const string& title, double mu, double eta, int steps, int experiments) {
    cout << "\n==========================================" << endl;
    cout << title << endl;
    StackSimulator sim(mu, eta, steps, experiments);
    double avgMax = sim.RunSimulation();
    sim.PrintReport();
    cout << fixed << setprecision(2);
    cout << ">>> Average maximum required stack size: " << avgMax << " elements" << endl;
    cout << "==========================================" << endl;
}

int main() {
    int choice = -1;

    do {
        cout << "\n=== STL Stack Simulation (Variant 12) ===" << endl;
        cout << "1. Run Preset Dataset 1 (Balanced load: mu = 0.4, eta = 0.6)" << endl;
        cout << "2. Run Preset Dataset 2 (Heavy load:    mu = 0.75, eta = 0.25)" << endl;
        cout << "3. Enter custom parameters" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: ";

        try {
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = -1;
                throw invalid_argument("Invalid menu input!");
            }

            switch (choice) {
            case 1:
                ExecuteTest("DATASET 1: Balanced / Low Load (mu < eta)", 0.4, 0.6, 1000, 50);
                break;
            case 2:
                ExecuteTest("DATASET 2: High Load / Stack Growth (mu > eta)", 0.75, 0.25, 1000, 50);
                break;
            case 3: {
                double mu, eta;
                int steps, experiments;
                cout << "Enter push probability mu (0.0 - 1.0): ";
                cin >> mu;
                cout << "Enter pop probability eta (0.0 - 1.0): ";
                cin >> eta;
                cout << "Enter number of steps per experiment (e.g. 1000): ";
                cin >> steps;
                cout << "Enter number of experiments (e.g. 50): ";
                cin >> experiments;

                if (!cin) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    throw invalid_argument("Invalid numeric input!");
                }

                ExecuteTest("CUSTOM DATASET", mu, eta, steps, experiments);
                break;
            }
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Unknown option. Try again." << endl;
            }
        }
        catch (const exception& e) {
            cout << "\n[ERROR]: " << e.what() << endl;
        }
    } while (choice != 0);

    return 0;
}