#include "codegen.h"
#include <iostream>
#include <sstream>
#include <cmath>

// 获取操作码的字符串表示
std::string Quadruple::getOpName() const
{
    switch (op)
    {
    case OpCode::ADD:
        return "ADD";
    case OpCode::SUB:
        return "SUB";
    case OpCode::MUL:
        return "MUL";
    case OpCode::DIV:
        return "DIV";
    case OpCode::MOD:
        return "MOD";
    case OpCode::POW:
        return "POW";
    case OpCode::LT:
        return "LT";
    case OpCode::EQ:
        return "EQ";
    case OpCode::GT:
        return "GT";
    case OpCode::LTE:
        return "LTE";
    case OpCode::GTE:
        return "GTE";
    case OpCode::NEQ:
        return "NEQ";
    case OpCode::AND:
        return "AND";
    case OpCode::OR:
        return "OR";
    case OpCode::ASSIGN:
        return "ASSIGN";
    case OpCode::PLUS_ASSIGN:
        return "PLUS_ASSIGN";
    case OpCode::MINUS_ASSIGN:
        return "MINUS_ASSIGN";
    case OpCode::JMP:
        return "JMP";
    case OpCode::JZ:
        return "JZ";
    case OpCode::JNZ:
        return "JNZ";
    case OpCode::READ:
        return "READ";
    case OpCode::WRITE:
        return "WRITE";
    case OpCode::LABEL:
        return "LABEL";
    case OpCode::HALT:
        return "HALT";
    default:
        return "UNKNOWN";
    }
}

// 获取四元式的字符串表示
std::string Quadruple::toString() const
{
    std::stringstream ss;
    ss << "(" << getOpName() << ", " << arg1 << ", " << arg2 << ", " << result << ")";
    return ss.str();
}

// 构造函数
CodeGenerator::CodeGenerator() : tempVarCount(0), labelCount(0) {}

// 生成新的临时变量名
std::string CodeGenerator::newTemp()
{
    return "t" + std::to_string(tempVarCount++);
}

// 生成新的标签名
std::string CodeGenerator::newLabel()
{
    return "L" + std::to_string(labelCount++);
}

// 为表达式节点生成代码
std::string CodeGenerator::genExp(std::shared_ptr<TreeNode> tree)
{
    if (tree == nullptr)
        return "";

    // 根据表达式类型生成代码
    if (tree->nodeKind == NodeKind::EXP_K)
    {
        switch (tree->kind.exp)
        {
        case ExpKind::OP_K:
        {
            // 运算符表达式
            std::string leftResult = genExp(tree->child[0]);
            std::string rightResult = genExp(tree->child[1]);
            std::string tempVar = newTemp();

            // 根据运算符类型生成相应的四元式
            switch (tree->attr.op)
            {
            case OpKind::PLUS_OP:
                quads.emplace_back(OpCode::ADD, leftResult, rightResult, tempVar);
                break;
            case OpKind::MINUS_OP:
                quads.emplace_back(OpCode::SUB, leftResult, rightResult, tempVar);
                break;
            case OpKind::TIMES_OP:
                quads.emplace_back(OpCode::MUL, leftResult, rightResult, tempVar);
                break;
            case OpKind::OVER_OP:
                quads.emplace_back(OpCode::DIV, leftResult, rightResult, tempVar);
                break;
            case OpKind::MOD_OP:
                quads.emplace_back(OpCode::MOD, leftResult, rightResult, tempVar);
                break;
            case OpKind::POWER_OP:
                quads.emplace_back(OpCode::POW, leftResult, rightResult, tempVar);
                break;
            case OpKind::LT_OP:
                quads.emplace_back(OpCode::LT, leftResult, rightResult, tempVar);
                break;
            case OpKind::EQ_OP:
                quads.emplace_back(OpCode::EQ, leftResult, rightResult, tempVar);
                break;
            case OpKind::GT_OP:
                quads.emplace_back(OpCode::GT, leftResult, rightResult, tempVar);
                break;
            case OpKind::LTE_OP:
                quads.emplace_back(OpCode::LTE, leftResult, rightResult, tempVar);
                break;
            case OpKind::GTE_OP:
                quads.emplace_back(OpCode::GTE, leftResult, rightResult, tempVar);
                break;
            case OpKind::NEQ_OP:
                quads.emplace_back(OpCode::NEQ, leftResult, rightResult, tempVar);
                break;
            case OpKind::AND_OP:
                quads.emplace_back(OpCode::AND, leftResult, rightResult, tempVar);
                break;
            case OpKind::OR_OP:
                quads.emplace_back(OpCode::OR, leftResult, rightResult, tempVar);
                break;
            case OpKind::INC_OP:
            {
                // 后缀++：返回原值，但生成 var = var + 1 的代码
                std::string varName = leftResult;
                std::string oneVar = newTemp();
                quads.emplace_back(OpCode::ASSIGN, "1", "", oneVar);
                std::string newVal = newTemp();
                quads.emplace_back(OpCode::ADD, varName, oneVar, newVal);
                quads.emplace_back(OpCode::ASSIGN, newVal, "", varName);
                return varName; // 返回原值
            }
            case OpKind::DEC_OP:
            {
                // 后缀--：返回原值，但生成 var = var - 1 的代码
                std::string varName = leftResult;
                std::string oneVar = newTemp();
                quads.emplace_back(OpCode::ASSIGN, "1", "", oneVar);
                std::string newVal = newTemp();
                quads.emplace_back(OpCode::SUB, varName, oneVar, newVal);
                quads.emplace_back(OpCode::ASSIGN, newVal, "", varName);
                return varName; // 返回原值
            }
            default:
                std::cerr << "Unknown operator" << std::endl;
                break;
            }

            return tempVar;
        }
        case ExpKind::CONST_K:
        {
            // 常量表达式
            return std::to_string(tree->attr.val);
        }
        case ExpKind::ID_K:
        {
            // 标识符表达式
            return tree->attr.name;
        }
        default:
            std::cerr << "Unknown expression kind" << std::endl;
            return "";
        }
    }
    else
    {
        std::cerr << "Expected expression node" << std::endl;
        return "";
    }
}

// 为语句节点生成代码
void CodeGenerator::genStmt(std::shared_ptr<TreeNode> tree)
{
    if (tree == nullptr)
        return;

    // 根据语句类型生成代码
    if (tree->nodeKind == NodeKind::STMT_K)
    {
        switch (tree->kind.stmt)
        {
        case StmtKind::IF_K:
            genIfStmt(tree);
            break;
        case StmtKind::REPEAT_K:
            genRepeatStmt(tree);
            break;
        case StmtKind::ASSIGN_K:
            genAssignStmt(tree);
            break;
        case StmtKind::READ_K:
            genReadStmt(tree);
            break;
        case StmtKind::WRITE_K:
            genWriteStmt(tree);
            break;
        case StmtKind::WHILE_K:
            genWhileStmt(tree);
            break;
        case StmtKind::FOR_K:
            genForStmt(tree);
            break;
        case StmtKind::PLUSASSIGN_K:
            genPlusAssignStmt(tree);
            break;
        case StmtKind::MINUSASSIGN_K:
            genMinusAssignStmt(tree);
            break;
        case StmtKind::INC_K:
            genIncStmt(tree);
            break;
        case StmtKind::DEC_K:
            genDecStmt(tree);
            break;
        default:
            std::cerr << "Unknown statement kind" << std::endl;
            break;
        }
    }
    else
    {
        std::cerr << "Expected statement node" << std::endl;
    }
}

// 为语句序列生成代码
void CodeGenerator::genStmtSequence(std::shared_ptr<TreeNode> tree)
{
    while (tree != nullptr)
    {
        genStmt(tree);
        tree = tree->sibling;
    }
}

// 为if语句生成代码
void CodeGenerator::genIfStmt(std::shared_ptr<TreeNode> tree)
{
    // 生成条件表达式的代码
    std::string condResult = genExp(tree->child[0]);

    // 创建标签
    std::string elseLabel = newLabel();
    std::string endLabel = newLabel();

    // 生成条件跳转的四元式
    quads.emplace_back(OpCode::JZ, condResult, "", elseLabel);

    // 生成then部分的代码
    genStmtSequence(tree->child[1]);

    // 如果有else部分
    if (tree->child[2] != nullptr)
    {
        // 生成跳过else部分的四元式
        quads.emplace_back(OpCode::JMP, "", "", endLabel);

        // 生成else标签
        quads.emplace_back(OpCode::LABEL, "", "", elseLabel);

        // 生成else部分的代码
        genStmtSequence(tree->child[2]);

        // 生成结束标签
        quads.emplace_back(OpCode::LABEL, "", "", endLabel);
    }
    else
    {
        // 没有else部分，直接生成else标签
        quads.emplace_back(OpCode::LABEL, "", "", elseLabel);
    }
}

// 为repeat语句生成代码
void CodeGenerator::genRepeatStmt(std::shared_ptr<TreeNode> tree)
{
    // 创建开始标签
    std::string startLabel = newLabel();

    // 生成开始标签
    quads.emplace_back(OpCode::LABEL, "", "", startLabel);

    // 生成循环体代码
    genStmtSequence(tree->child[0]);

    // 生成条件表达式的代码
    std::string condResult = genExp(tree->child[1]);

    // 生成条件跳转的四元式（如果条件为假，则跳回循环开始）
    quads.emplace_back(OpCode::JZ, condResult, "", startLabel);
}

// 为while语句生成代码
void CodeGenerator::genWhileStmt(std::shared_ptr<TreeNode> tree)
{
    // 创建标签
    std::string startLabel = newLabel();
    std::string endLabel = newLabel();

    // 生成开始标签
    quads.emplace_back(OpCode::LABEL, "", "", startLabel);

    // 生成条件表达式的代码
    std::string condResult = genExp(tree->child[0]);

    // 生成条件跳转的四元式（如果条件为假，则跳出循环）
    quads.emplace_back(OpCode::JZ, condResult, "", endLabel);

    // 生成循环体代码
    genStmtSequence(tree->child[1]);

    // 生成跳回循环开始的四元式
    quads.emplace_back(OpCode::JMP, "", "", startLabel);

    // 生成结束标签
    quads.emplace_back(OpCode::LABEL, "", "", endLabel);
}

// 为for语句生成代码
void CodeGenerator::genForStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取循环变量名
    std::string loopVar = tree->child[0]->attr.name;

    // 生成初始值表达式的代码
    std::string initResult = genExp(tree->child[0]->sibling);

    // 生成赋值四元式（初始化循环变量）
    quads.emplace_back(OpCode::ASSIGN, initResult, "", loopVar);

    // 生成结束值表达式的代码
    std::string endResult = genExp(tree->child[1]);

    // 创建标签
    std::string startLabel = newLabel();
    std::string endLabel = newLabel();

    // 生成开始标签
    quads.emplace_back(OpCode::LABEL, "", "", startLabel);

    // 生成条件检查：根据增量方向生成不同的条件
    OpKind incOp = tree->child[1]->sibling->sibling->attr.op;
    std::string condResult = newTemp();

    if (incOp == OpKind::INC_OP)
    {
        // 增量循环：loopVar <= endResult
        quads.emplace_back(OpCode::LTE, loopVar, endResult, condResult);
    }
    else if (incOp == OpKind::DEC_OP)
    {
        // 减量循环：loopVar >= endResult
        quads.emplace_back(OpCode::GTE, loopVar, endResult, condResult);
    }

    // 生成条件跳转的四元式（如果条件为假，则跳出循环）
    quads.emplace_back(OpCode::JZ, condResult, "", endLabel);

    // 生成循环体代码
    genStmtSequence(tree->child[2]);

    // 生成增量操作
    std::string incVar = tree->child[1]->sibling->attr.name;

    if (incOp == OpKind::INC_OP)
    {
        // ++ 操作：incVar = incVar + 1
        std::string oneVar = newTemp();
        quads.emplace_back(OpCode::ASSIGN, "1", "", oneVar);
        std::string newVal = newTemp();
        quads.emplace_back(OpCode::ADD, incVar, oneVar, newVal);
        quads.emplace_back(OpCode::ASSIGN, newVal, "", incVar);
    }
    else if (incOp == OpKind::DEC_OP)
    {
        // -- 操作：incVar = incVar - 1
        std::string oneVar = newTemp();
        quads.emplace_back(OpCode::ASSIGN, "1", "", oneVar);
        std::string newVal = newTemp();
        quads.emplace_back(OpCode::SUB, incVar, oneVar, newVal);
        quads.emplace_back(OpCode::ASSIGN, newVal, "", incVar);
    }

    // 生成跳回循环开始的四元式
    quads.emplace_back(OpCode::JMP, "", "", startLabel);

    // 生成结束标签
    quads.emplace_back(OpCode::LABEL, "", "", endLabel);
}

// 为赋值语句生成代码
void CodeGenerator::genAssignStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取变量名
    std::string varName = tree->attr.name;

    // 生成表达式的代码
    std::string expResult = genExp(tree->child[0]);

    // 生成赋值四元式
    quads.emplace_back(OpCode::ASSIGN, expResult, "", varName);
}

// 为加法赋值语句生成代码
void CodeGenerator::genPlusAssignStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取变量名
    std::string varName = tree->attr.name;

    // 生成表达式的代码
    std::string expResult = genExp(tree->child[0]);

    // 生成临时变量
    std::string tempVar = newTemp();

    // 生成加法四元式
    quads.emplace_back(OpCode::ADD, varName, expResult, tempVar);

    // 生成赋值四元式
    quads.emplace_back(OpCode::ASSIGN, tempVar, "", varName);
}

// 为减法赋值语句生成代码
void CodeGenerator::genMinusAssignStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取变量名
    std::string varName = tree->attr.name;

    // 生成表达式的代码
    std::string expResult = genExp(tree->child[0]);

    // 生成临时变量
    std::string tempVar = newTemp();

    // 生成减法四元式
    quads.emplace_back(OpCode::SUB, varName, expResult, tempVar);

    // 生成赋值四元式
    quads.emplace_back(OpCode::ASSIGN, tempVar, "", varName);
}

// 为自增语句生成代码
void CodeGenerator::genIncStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取变量名
    std::string varName = tree->attr.name;

    // 生成临时变量存储1
    std::string oneVar = newTemp();
    quads.emplace_back(OpCode::ASSIGN, "1", "", oneVar);

    // 生成加法四元式
    std::string tempVar = newTemp();
    quads.emplace_back(OpCode::ADD, varName, oneVar, tempVar);

    // 生成赋值四元式
    quads.emplace_back(OpCode::ASSIGN, tempVar, "", varName);
}

// 为自减语句生成代码
void CodeGenerator::genDecStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取变量名
    std::string varName = tree->attr.name;

    // 生成临时变量存储1
    std::string oneVar = newTemp();
    quads.emplace_back(OpCode::ASSIGN, "1", "", oneVar);

    // 生成减法四元式
    std::string tempVar = newTemp();
    quads.emplace_back(OpCode::SUB, varName, oneVar, tempVar);

    // 生成赋值四元式
    quads.emplace_back(OpCode::ASSIGN, tempVar, "", varName);
}

// 为read语句生成代码
void CodeGenerator::genReadStmt(std::shared_ptr<TreeNode> tree)
{
    // 获取变量名
    std::string varName = tree->attr.name;

    // 生成读取四元式
    quads.emplace_back(OpCode::READ, "", "", varName);
}

// 为write语句生成代码
void CodeGenerator::genWriteStmt(std::shared_ptr<TreeNode> tree)
{
    // 生成表达式的代码
    std::string expResult = genExp(tree->child[0]);

    // 生成写入四元式
    quads.emplace_back(OpCode::WRITE, expResult, "", "");
}

// 生成中间代码
void CodeGenerator::generate(std::shared_ptr<TreeNode> syntaxTree)
{
    // 清空之前的四元式列表
    quads.clear();
    tempVarCount = 0;
    labelCount = 0;

    // 生成语句序列的代码
    genStmtSequence(syntaxTree);

    // 生成结束四元式
    quads.emplace_back(OpCode::HALT, "", "", "");
}

// 获取生成的四元式列表
const std::vector<Quadruple> &CodeGenerator::getQuadruples() const
{
    return quads;
}

// 打印生成的中间代码
void CodeGenerator::printCode() const
{
    std::cout << "\nIntermediate Code:\n";
    for (size_t i = 0; i < quads.size(); i++)
    {
        std::cout << i << ": " << quads[i].toString() << std::endl;
    }
}