#include "generator.h"
#include <fstream>
#include <random>
#include <iostream>
using namespace std;
void FileGenerator::generateTypeA(const string& filename, int operationCount) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "can not create the file   1'' " << filename << endl;
        return;
    }

    random_device rd;
    mt19937 gen(rd());
    vector<string> commands = {
        "read 0",   
        "write 0",  
        "read 1",  
        "write 1",  
        "string"    
    };
    vector<int> proc = { 10, 5, 50, 5, 30 };
    discrete_distribution<int> dist(proc.begin(), proc.end());
    uniform_int_distribution<int> values(1, 100);  

    for (int i = 0; i < operationCount; i++) {
        int id = dist(gen);
        if (commands[id].rfind("write", 0) == 0) {
            file << commands[id] << " " << values(gen) << "\n";
        }
        else {
            file << commands[id] << "\n";
        }
    }
    cout << "generated File A " << filename << endl;
}

void FileGenerator::generateTypeB(const string& filename, int operationCount) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "can not create the file  " << filename << endl;
        return;
    }

    random_device rd;
    mt19937 gen(rd());

    vector<string> commands = {
        "read 0",
        "write 0",
        "read 1",
        "write 1",
        "string"
    };

  
    vector<int> proc = { 20, 20, 20, 20, 20 };
    discrete_distribution<int> dist(proc.begin(), proc.end());
    uniform_int_distribution<int> values(1, 100);

    for (int i = 0; i < operationCount; i++) {
        int id = dist(gen);
        if (commands[id].rfind("write", 0) == 0) {
            file << commands[id] << " " << values(gen) << "\n";
        }
        else {
            file << commands[id] << "\n";
        }
    }

   cout << "generated File B " << filename << endl;
}

void FileGenerator::generateTypeC(const string& filename, int operationCount) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "can not create the file " << filename << endl;
        return;
    }

    random_device rd;
    mt19937 gen(rd());

    vector<string> commands = {
        "write 0",  
        "write 1",  
        "string",   
        "read 0",   
        "read 1"    
    };

    vector<int> proc = { 40, 40, 10, 5, 5 };
    discrete_distribution<int> dist(proc.begin(), proc.end());
    uniform_int_distribution<int> values(1, 100);

    for (int i = 0; i < operationCount; i++) {
        int id = dist(gen);
        if (commands[id].rfind("write", 0) == 0) {
            file << commands[id] << " " << values(gen) << "\n";
        }
        else {
            file << commands[id] << "\n";
        }
    };
    cout << "generated File C " << filename << endl;
}