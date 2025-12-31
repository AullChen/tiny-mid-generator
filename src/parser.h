#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"
#include <vector>
#include <memory>

// 节点类型枚举
enum class NodeKind
{
    // 语句类型节点
    STMT_K,
    // 表达式类型节点
    EXP_K
};

// 语句类型枚举
enum class StmtKind
{
    IF_K,
    REPEAT_K,
    ASSIGN_K,
    READ_K,
    WRITE_K,
    // 扩充的语句类型
    WHILE_K,
    FOR_K,
    PLUSASSIGN_K,
    MINUSASSIGN_K,
    INC_K,
    DEC_K
};

// 表达式类型枚举
enum class ExpKind
{
    OP_K,
    CONST_K,
    ID_K
};

// 运算符类型枚举
enum class OpKind
{
    // 原有运算符
    PLUS_OP,
    MINUS_OP,
    TIMES_OP,
    OVER_OP,
    LT_OP,
    EQ_OP,
    // 扩充的运算符
    GT_OP,
    LTE_OP,
    GTE_OP,
    NEQ_OP,
    MOD_OP,
    POWER_OP,
    AND_OP,
    OR_OP,
    // 自增自减运算符
    INC_OP,
    DEC_OP
};

// 语法树节点结构
struct TreeNode
{
    // 兄弟节点
    std::shared_ptr<TreeNode> sibling;
    // 子节点（最多3个）
    std::shared_ptr<TreeNode> child[3];
    // 行号
    int lineNum;
    // 节点类型
    NodeKind nodeKind;

    // 节点具体类型
    union
    {
        StmtKind stmt;
        ExpKind exp;
    } kind;

    // 节点属性
    struct
    {
        // 运算符类型
        OpKind op;
        // 常量值
        int val;
        // 变量名
        std::string name;
    } attr;

    // 构造函数
    TreeNode();

    // 析构函数
    ~TreeNode();
};

// 语法分析器类
class Parser
{
private:
    Scanner scanner; // 词法分析器
    Token token;     // 当前词法单元

    // 获取下一个词法单元
    void match(TokenType expectedToken);

    // 语法分析函数
    std::shared_ptr<TreeNode> stmt_sequence();
    std::shared_ptr<TreeNode> statement();
    std::shared_ptr<TreeNode> if_stmt();
    std::shared_ptr<TreeNode> repeat_stmt();
    std::shared_ptr<TreeNode> assign_stmt();
    std::shared_ptr<TreeNode> read_stmt();
    std::shared_ptr<TreeNode> write_stmt();

    // 扩充的语法分析函数
    std::shared_ptr<TreeNode> while_stmt();
    std::shared_ptr<TreeNode> for_stmt();

    // 表达式分析函数
    std::shared_ptr<TreeNode> exp();
    std::shared_ptr<TreeNode> simple_exp();
    std::shared_ptr<TreeNode> term();
    std::shared_ptr<TreeNode> factor();

    // 创建新节点
    std::shared_ptr<TreeNode> newStmtNode(StmtKind kind);
    std::shared_ptr<TreeNode> newExpNode(ExpKind kind);

    // 语法错误处理
    void syntaxError(const std::string &message);

    // 打印语法树（用于调试）
    void printTree(std::shared_ptr<TreeNode> tree, int indent);

public:
    // 构造函数
    Parser(const std::string &filename);

    // 开始语法分析
    std::shared_ptr<TreeNode> parse();

    // 打印语法树
    void printTree();
};

#endif // PARSER_H