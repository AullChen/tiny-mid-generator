#include "scanner.h"
#include "parser.h"
#include "codegen.h"
#include <iostream>
#include <string>
#include <fstream>

void printUsage() {
    std::cout << "Usage: tiny_gen <source_file>" << std::endl;
    std::cout << "Example: tiny_gen test.tiny" << std::endl;
}

int main(int argc, char* argv[]) {
    // 检查命令行参数
    if (argc != 2) {
        std::cerr << "Error: Invalid number of arguments." << std::endl;
        printUsage();
        return 1;
    }
    
    std::string sourceFile = argv[1];
    
    // 检查文件是否存在
    std::ifstream file(sourceFile);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open source file '" << sourceFile << "'." << std::endl;
        return 1;
    }
    file.close();
    
    try {
        // 创建语法分析器
        Parser parser(sourceFile);
        
        // 进行语法分析，生成语法树
        std::shared_ptr<TreeNode> syntaxTree = parser.parse();
        
        // 创建代码生成器
        CodeGenerator codeGen;
        
        // 生成中间代码
        codeGen.generate(syntaxTree);
        
        // 打印中间代码
        codeGen.printCode();
        
        std::cout << "\nCompilation successful." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}