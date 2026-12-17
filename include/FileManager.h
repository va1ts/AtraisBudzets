#pragma once
#include <string>
#include <vector>
using namespace std;

class FileManager {
private:
    string filePath;
public:
    FileManager(const string& filePath);
    vector<string> readFile() const;
    void writeFile(const vector<string>& lines) const;
};