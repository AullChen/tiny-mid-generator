#ifndef CODEGEN_H
#define CODEGEN_H

#include "parser.h"
#include <string>
#include <vector>
#include <unordered_map>

// 四元式操作码枚举
enum class OpCode
{
    // 算术运算
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    POW,
    // 比较运算
    LT,
    EQ,
    GT,
    LTE,
    GTE,
    NEQ,
    // 逻辑运算
    AND,
    OR,
    // 赋值运算
    ASSIGN,
    PLUS_ASSIGN,
    MINUS_ASSIGN,
    // 控制流
    JMP,
    JZ,
    JNZ,
    // 输入输出
    READ,
    WRITE,
    // 标签
    LABEL,
    // 其他
    HALT
};

// 四元式结构
struct Quadruple
{
    OpCode op;          // 操作码
    std::string arg1;   // 参数1
    std::string arg2;   // 参数2
    std::string result; // 结果

    Quadruple(OpCode op, const std::string &arg1, const std::string &arg2, const std::string &result)
        : op(op), arg1(arg1), arg2(arg2), result(result) {}

    // 获取操作码的字符串表示
    std::string getOpName() const;

    // 获取四元式的字符串表示
    std::string toString() const;
};

// 代码生成器类
class CodeGenerator
{
private:
    std::vector<Quadruple> quads;                     // 四元式列表
    std::unordered_map<std::string, int> symbolTable; // 符号表
    int tempVarCount;                                 // 临时变量计数器
    int labelCount;                                   // 标签计数器

    // 生成新的临时变量名
    std::string newTemp();

    // 生成新的标签名
    std::string newLabel();

    // 为表达式节点生成代码
    std::string genExp(std::shared_ptr<TreeNode> tree);

    // 为语句节点生成代码
    void genStmt(std::shared_ptr<TreeNode> tree);

    // 为语句序列生成代码
    void genStmtSequence(std::shared_ptr<TreeNode> tree);

    // 为if语句生成代码
    void genIfStmt(std::shared_ptr<TreeNode> tree);

    // 为repeat语句生成代码
    void genRepeatStmt(std::shared_ptr<TreeNode> tree);

    // 为while语句生成代码
    void genWhileStmt(std::shared_ptr<TreeNode> tree);

    // 为for语句生成代码
    void genForStmt(std::shared_ptr<TreeNode> tree);

    // 为赋值语句生成代码
    void genAssignStmt(std::shared_ptr<TreeNode> tree);

    // 为加法赋值语句生成代码
    void genPlusAssignStmt(std::shared_ptr<TreeNode> tree);

    // 为减法赋值语句生成代码
    void genMinusAssignStmt(std::shared_ptr<TreeNode> tree);

    // 为自增语句生成代码
    void genIncStmt(std::shared_ptr<TreeNode> tree);

    // 为自减语句生成代码
    void genDecStmt(std::shared_ptr<TreeNode> tree);

    // 为read语句生成代码
    void genReadStmt(std::shared_ptr<TreeNode> tree);

    // 为write语句生成代码
    void genWriteStmt(std::shared_ptr<TreeNode> tree);

public:
    // 构造函数
    CodeGenerator();

    // 生成中间代码
    void generate(std::shared_ptr<TreeNode> syntaxTree);

    // 获取生成的四元式列表
    const std::vector<Quadruple> &getQuadruples() const;

    // 打印生成的中间代码
    void printCode() const;
};

#endif // CODEGEN_H