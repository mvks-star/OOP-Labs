#include <iostream>
#include <limits>
#include "FileWorker.h"

using namespace std;

int main() {
    TextFileWorker textWorker;
    BinaryFileWorker binaryWorker;

    FileWorker* workerPtr = &textWorker;
    bool isBinaryMode = false;
    string filename = "lab5_text.txt";
    int choice = -1;

    do {
        cout << "\nCurrent mode: " << (isBinaryMode ? "BINARY" : "TEXT")
             << " (" << filename << ")" << endl;
        cout << "1. Open file and write data" << endl;
        cout << "2. Read data from file" << endl;
        cout << "3. Switch worker (Text / Binary)" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: ";

        try {
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = -1;
                throw invalid_argument("Invalid input format!");
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
            case 1: {
                workerPtr->OpenFile(filename, ios::out | ios::trunc);

                cout << "\nEnter text to write (type STOP on a new line to finish):\n";
                string line;
                while (getline(cin, line)) {
                    if (line == "STOP") break;
                    workerPtr->WriteData(line);
                }

                workerPtr->CloseFile();
                cout << "[Success] Data successfully written to '" << filename << "'!\n";
                break;
            }
            case 2: {
                workerPtr->OpenFile(filename, ios::in);
                workerPtr->ReadData();
                break;
            }
            case 3: {
                isBinaryMode = !isBinaryMode;
                if (isBinaryMode) {
                    workerPtr = &binaryWorker;
                    filename = "lab5_binary.bin";
                } else {
                    workerPtr = &textWorker;
                    filename = "lab5_text.txt";
                }
                cout << "[Info] Switched to " << (isBinaryMode ? "BinaryFileWorker" : "TextFileWorker") << endl;
                break;
            }
            case 0:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
            }
        }
        catch (const exception& e) {
            cout << "\n[EXCEPTION CAUGHT]: " << e.what() << endl;
        }
    } while (choice != 0);

    return 0;
}