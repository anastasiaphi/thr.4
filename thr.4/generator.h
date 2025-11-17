#pragma once
#include <string>

class FileGenerator {
public:
   
    static void generateTypeA(const std::string& filename, int operationCount = 100000);
    static void generateTypeB(const std::string& filename, int operationCount = 100000);
    static void generateTypeC(const std::string& filename, int operationCount = 100000);
};

