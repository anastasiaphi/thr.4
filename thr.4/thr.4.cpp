#include "data.h"
#include "generator.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <chrono>
#include <sstream>

using namespace std;

struct Operation {
    string type;
    int index;
    int value;
};

vector<Operation> loadOperations(const string& filename) {
    vector<Operation> operations;
    fstream file(filename);
    if (!file.is_open()) {
        cerr << "can`t open the file " << filename << endl;
        return operations;
    }

    string operationType;
    while (file >> operationType) {
        Operation op;
        op.type = operationType;

        if (operationType == "read") {
            file >> op.index;
            op.value = 0;
        }
        else if (operationType == "write") {
            file >> op.index >> op.value;
        }
        else if (operationType == "string") {
            op.index = 0;
            op.value = 0;
        }

        operations.push_back(op);
    }

    file.close();
    return operations;
}

void executeOperations(Data& data, const vector<Operation>& operations) {
    for (const auto& op : operations) {
        if (op.type == "read") {
            data.read(op.index);
        }
        else if (op.type == "write") {
            data.write(op.index, op.value);
        }
        else if (op.type == "string") {
            string result = data;
        }
    }
}

double measureSingleThread(Data& data, const string& filename) {
    vector<Operation> operations = loadOperations(filename);

    auto start = chrono::high_resolution_clock::now();

    executeOperations(data, operations);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    return duration.count();
}
double measureMultiThread(Data& data, const vector<string>& filenames) {
    vector<vector<Operation>> allOperations;
    for (const auto& filename : filenames) {
        allOperations.push_back(loadOperations(filename));
    }

    auto start = chrono::high_resolution_clock::now();
    vector<thread> threads;
    for (const auto& operations : allOperations) {
        threads.emplace_back(executeOperations, ref(data), cref(operations));
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    return duration.count();
}

int main() {
    
    FileGenerator::generateTypeA("data_a1.txt");
    FileGenerator::generateTypeA("data_a2.txt");
    FileGenerator::generateTypeA("data_a3.txt");

    FileGenerator::generateTypeB("data_b1.txt");
    FileGenerator::generateTypeB("data_b2.txt");
    FileGenerator::generateTypeB("data_b3.txt");

    FileGenerator::generateTypeC("data_c1.txt");
    FileGenerator::generateTypeC("data_c2.txt");
    FileGenerator::generateTypeC("data_c3.txt");

    
    double results[3][3];

    cout << "\nfiles type A" << endl;

    Data data1;
    results[0][0] = measureSingleThread(data1, "data_a1.txt");
    cout << "  1 thread " << results[0][0] << " s" << endl;

    Data data2;
    results[1][0] = measureMultiThread(data2, { "data_a1.txt", "data_a2.txt" });
    cout << "  2 threads " << results[1][0] << " s" << endl;

    Data data3;
    results[2][0] = measureMultiThread(data3, { "data_a1.txt", "data_a2.txt", "data_a3.txt" });
    cout << "  3 threads " << results[2][0] << " s" << endl;

    cout << "\nfiles type B" << endl;

    Data data4;
    results[0][1] = measureSingleThread(data4, "data_b1.txt");
    cout << "  1 thread " << results[0][1] << " s" << endl;

    Data data5;
    results[1][1] = measureMultiThread(data5, { "data_b1.txt", "data_b2.txt" });
    cout << " 2 threads " << results[1][1] << " s" << endl;

    Data data6;
    results[2][1] = measureMultiThread(data6, { "data_b1.txt", "data_b2.txt", "data_b3.txt" });
    cout << "  3 threads  " << results[2][1] << " s" << endl;

    cout << "\nFile type C " << endl;

    Data data7;
    results[0][2] = measureSingleThread(data7, "data_c1.txt");
    cout << "  1 thread  " << results[0][2] << " s" << endl;

    Data data8;
    results[1][2] = measureMultiThread(data8, { "data_c1.txt", "data_c2.txt" });
    cout << "  2 threads  " << results[1][2] << " s" << endl;

    Data data9;
    results[2][2] = measureMultiThread(data9, { "data_c1.txt", "data_c2.txt", "data_c3.txt" });
    cout << "  3 threads " << results[2][2] << " s" << endl;

    return 0;
}