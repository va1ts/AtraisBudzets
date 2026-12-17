#include "FileManager.h"
#include <fstream>
using namespace std;

FileManager::FileManager(const string& filePath) : filePath(filePath) {}

void FileManager::writeFile(const vector<string>& lines) const {
    ofstream outFile(filePath);
    if (!outFile.is_open()) {
        return;
    }
    for (const auto& line : lines) {
        outFile << line << "\n";
    }
}

vector<string> FileManager::readFile() const {
    vector<string> lines;
    ifstream inFile(filePath);
    if (!inFile.is_open()) {
        return lines;
    }
    string line;
    while (getline(inFile, line)) {
        lines.push_back(line);
    }
    return lines;
}