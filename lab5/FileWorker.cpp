#include "FileWorker.h"

TextFileWorker::TextFileWorker() {
    currentFilename = "";
}

TextFileWorker::~TextFileWorker() {
    CloseFile();
}

void TextFileWorker::OpenFile(const string& filename, ios::openmode mode) {
    currentFilename = filename;
    fileStream.open(currentFilename, mode);
    if (!fileStream.is_open()) {
        throw runtime_error("Error: Could not open file: " + currentFilename);
    }
}

void TextFileWorker::WriteData(const string& data) {
    if (!fileStream.is_open()) {
        throw runtime_error("Error: File is not open for writing");
    }
    fileStream << data << endl;
}

void TextFileWorker::ReadData() {
    if (fileStream.is_open()) {
        fileStream.close();
    }

    fileStream.open(currentFilename, ios::in);
    if (!fileStream.is_open()) {
        throw runtime_error("Error: Could not open file for reading: " + currentFilename);
    }

    cout << "\nReading data from text file (" << currentFilename << ")" << endl;
    string line;
    while (getline(fileStream, line)) {
        cout << line << endl;
    }

    fileStream.close();
}

void TextFileWorker::CloseFile() {
    if (fileStream.is_open()) {
        fileStream.close();
    }
}

BinaryFileWorker::BinaryFileWorker() : currentFilename("") {}

BinaryFileWorker::~BinaryFileWorker() {
    CloseFile();
}

void BinaryFileWorker::OpenFile(const string& filename, ios::openmode mode) {
    if (fileStream.is_open()) {
        fileStream.close();
    }
    currentFilename = filename;

    fileStream.open(currentFilename, mode | ios::binary);
    if (!fileStream.is_open()) {
        throw runtime_error("Error: Could not open binary file: " + currentFilename);
    }
}

void BinaryFileWorker::WriteData(const string& data) {
    if (!fileStream.is_open()) {
        throw runtime_error("Error: Binary file is not open for writing");
    }

    size_t length = data.size();
    fileStream.write(reinterpret_cast<const char*>(&length), sizeof(length));
    fileStream.write(data.data(), length);
}

void BinaryFileWorker::ReadData() {
    if (fileStream.is_open()) {
        fileStream.close();
    }

    fileStream.open(currentFilename, ios::in | ios::binary);
    if (!fileStream.is_open()) {
        throw runtime_error("Error: Could not open binary file for reading: " + currentFilename);
    }

    cout << "\nReading data from binary file (" << currentFilename << ")" << endl;
    size_t length = 0;
    int recordNum = 1;

    while (fileStream.read(reinterpret_cast<char*>(&length), sizeof(length))) {
        string buffer(length, '\0');
        if (fileStream.read(&buffer[0], length)) {
            cout << "Record #" << recordNum++ << " [" << length << " bytes]: " << buffer << endl;
        }
    }

    fileStream.close();
}

void BinaryFileWorker::CloseFile() {
    if (fileStream.is_open()) {
        fileStream.close();
    }
}