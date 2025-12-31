#include "parser.h"
#include <iostream>
#include <cstring>

// TreeNode构造函数
TreeNode::TreeNode() : sibling(nullptr), lineNum(0), nodeKind(NodeKind::STMT_K)
{
    for (int i = 0; i < 3; i++)
    {
        child[i] = nullptr;
    }
    // 使用std::string，不需要初始化为nullptr
}

// TreeNode析构函数
TreeNode::~TreeNode()
{
    // 使用std::string，不需要手动释放内存
}

// Parser构造函数
Parser::Parser(const std::string &filename) : scanner(filename)
{
    token = scanner.getToken();
}

// 语法错误处理
void Parser::syntaxError(const std::string &message)
{
    std::cerr << "Syntax error at line " << scanner.getLineNum() << ": " << message << std::endl;
    throw std::runtime_error("Syntax error at line " + std::to_string(scanner.getLineNum()) + ": " + message);
}

// 匹配当前词法单元
void Parser::match(TokenType expectedToken)
{
    if (token.type == expectedToken)
    {
        token = scanner.getToken();
    }
    else
    {
        std::string expected = Scanner::getTokenTypeName(expectedToken);
        std::string found = Scanner::getTokenTypeName(token.type);
        syntaxError("Expected " + expected + " but found " + found);
    }
}

// 创建语句节点
std::shared_ptr<TreeNode> Parser::newStmtNode(StmtKind kind)
{
    std::shared_ptr<TreeNode> node = std::make_shared<TreeNode>();
    node->nodeKind = NodeKind::STMT_K;
    node->kind.stmt = kind;
    node->lineNum = scanner.getLineNum();
    return node;
}

// 创建表达式节点
std::shared_ptr<TreeNode> Parser::newExpNode(ExpKind kind)
{
    std::shared_ptr<TreeNode> node = std::make_shared<TreeNode>();
    node->nodeKind = NodeKind::EXP_K;
    node->kind.exp = kind;
    node->lineNum = scanner.getLineNum();
    return node;
}

// 语句序列
std::shared_ptr<TreeNode> Parser::stmt_sequence()
{
    std::shared_ptr<TreeNode> firstStmt = statement();
    std::shared_ptr<TreeNode> currentStmt = firstStmt;

    while (token.type == TokenType::SEMI)
    {
        match(TokenType::SEMI);
        // 检查是否还有有效的语句
        if (token.type == TokenType::ENDDO || token.type == TokenType::END ||
            token.type == TokenType::UNTIL || token.type == TokenType::ELSE ||
            token.type == TokenType::ENDFILE)
        {
            break; // 语句序列结束
        }
        std::shared_ptr<TreeNode> nextStmt = statement();
        if (nextStmt != nullptr)
        {
            currentStmt->sibling = nextStmt;
            currentStmt = nextStmt;
        }
    }

    return firstStmt;
}

// 语句
std::shared_ptr<TreeNode> Parser::statement()
{
    std::shared_ptr<TreeNode> stmtNode = nullptr;

    switch (token.type)
    {
    case TokenType::IF:
        stmtNode = if_stmt();
        break;
    case TokenType::REPEAT:
        stmtNode = repeat_stmt();
        break;
    case TokenType::WHILE:
        stmtNode = while_stmt();
        break;
    case TokenType::FOR:
        stmtNode = for_stmt();
        break;
    case TokenType::ID:
        stmtNode = assign_stmt();
        break;
    case TokenType::READ:
        stmtNode = read_stmt();
        break;
    case TokenType::WRITE:
        stmtNode = write_stmt();
        break;
    default:
        syntaxError("Unexpected token " + Scanner::getTokenTypeName(token.type));
        break;
    }

    return stmtNode;
}

// if语句
std::shared_ptr<TreeNode> Parser::if_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = newStmtNode(StmtKind::IF_K);

    match(TokenType::IF);
    stmtNode->child[0] = exp();
    match(TokenType::THEN);
    stmtNode->child[1] = stmt_sequence();

    if (token.type == TokenType::ELSE)
    {
        match(TokenType::ELSE);
        stmtNode->child[2] = stmt_sequence();
    }

    match(TokenType::END);

    return stmtNode;
}

// repeat语句
std::shared_ptr<TreeNode> Parser::repeat_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = newStmtNode(StmtKind::REPEAT_K);

    match(TokenType::REPEAT);
    stmtNode->child[0] = stmt_sequence();
    match(TokenType::UNTIL);
    stmtNode->child[1] = exp();

    return stmtNode;
}

// while语句
std::shared_ptr<TreeNode> Parser::while_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = newStmtNode(StmtKind::WHILE_K);

    match(TokenType::WHILE);
    stmtNode->child[0] = exp();
    match(TokenType::DO);
    stmtNode->child[1] = stmt_sequence();
    match(TokenType::ENDDO);

    return stmtNode;
}

// for语句 (Pascal风格: for identifier := simple-exp to|downto simple-exp do stmt-sequence enddo)
std::shared_ptr<TreeNode> Parser::for_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = newStmtNode(StmtKind::FOR_K);

    match(TokenType::FOR);

    // 循环变量
    if (token.type == TokenType::ID)
    {
        std::shared_ptr<TreeNode> idNode = newExpNode(ExpKind::ID_K);
        idNode->attr.name = token.lexeme;
        stmtNode->child[0] = idNode;
        match(TokenType::ID);
    }
    else
    {
        syntaxError("Expected identifier after 'for'");
    }

    // 赋值操作符
    match(TokenType::ASSIGN);

    // 初始值表达式
    stmtNode->child[0]->sibling = simple_exp();

    // to 或 downto
    bool isIncrement = true;
    if (token.type == TokenType::TO)
    {
        isIncrement = true;
        match(TokenType::TO);
    }
    else if (token.type == TokenType::DOWNTO)
    {
        isIncrement = false;
        match(TokenType::DOWNTO);
    }
    else
    {
        syntaxError("Expected 'to' or 'downto' in for statement");
    }

    // 结束值表达式
    stmtNode->child[1] = simple_exp();

    match(TokenType::DO);

    // 循环体
    stmtNode->child[2] = stmt_sequence();

    match(TokenType::ENDDO);

    // 为兼容codegen，创建增量操作节点
    std::shared_ptr<TreeNode> incVarNode = newExpNode(ExpKind::ID_K);
    incVarNode->attr.name = stmtNode->child[0]->attr.name; // 循环变量名
    stmtNode->child[1]->sibling = incVarNode;

    std::shared_ptr<TreeNode> incOpNode = newExpNode(ExpKind::OP_K);
    incOpNode->attr.op = isIncrement ? OpKind::INC_OP : OpKind::DEC_OP;
    stmtNode->child[1]->sibling->sibling = incOpNode;

    return stmtNode;
}

// 赋值语句
std::shared_ptr<TreeNode> Parser::assign_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = nullptr;

    if (token.type == TokenType::ID)
    {
        std::string idName = token.lexeme;
        match(TokenType::ID);

        if (token.type == TokenType::ASSIGN)
        {
            // 普通赋值语句 id := exp
            stmtNode = newStmtNode(StmtKind::ASSIGN_K);

            // 保存变量名
            stmtNode->attr.name = idName;

            match(TokenType::ASSIGN);
            stmtNode->child[0] = exp();
        }
        else if (token.type == TokenType::PLUSASSIGN)
        {
            // 加法赋值语句 id += exp
            stmtNode = newStmtNode(StmtKind::PLUSASSIGN_K);

            // 保存变量名
            stmtNode->attr.name = idName;

            match(TokenType::PLUSASSIGN);
            stmtNode->child[0] = exp();
        }
        else if (token.type == TokenType::MINUSASSIGN)
        {
            // 减法赋值语句 id -= exp
            stmtNode = newStmtNode(StmtKind::MINUSASSIGN_K);

            // 保存变量名
            stmtNode->attr.name = idName;

            match(TokenType::MINUSASSIGN);
            stmtNode->child[0] = exp();
        }
        else if (token.type == TokenType::INC)
        {
            // 自增语句 id++
            stmtNode = newStmtNode(StmtKind::INC_K);

            // 保存变量名
            stmtNode->attr.name = idName;

            match(TokenType::INC);
        }
        else if (token.type == TokenType::DEC)
        {
            // 自减语句 id--
            stmtNode = newStmtNode(StmtKind::DEC_K);

            // 保存变量名
            stmtNode->attr.name = idName;

            match(TokenType::DEC);
        }
        else
        {
            syntaxError("Expected assignment operator");
        }
    }
    else
    {
        syntaxError("Expected identifier");
    }

    return stmtNode;
}

// read语句
std::shared_ptr<TreeNode> Parser::read_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = newStmtNode(StmtKind::READ_K);

    match(TokenType::READ);

    if (token.type == TokenType::ID)
    {
        stmtNode->attr.name = token.lexeme;
        match(TokenType::ID);
    }
    else
    {
        syntaxError("Expected identifier after read");
    }

    return stmtNode;
}

// write语句
std::shared_ptr<TreeNode> Parser::write_stmt()
{
    std::shared_ptr<TreeNode> stmtNode = newStmtNode(StmtKind::WRITE_K);

    match(TokenType::WRITE);
    stmtNode->child[0] = exp();

    return stmtNode;
}

// 表达式
std::shared_ptr<TreeNode> Parser::exp()
{
    std::shared_ptr<TreeNode> expNode = simple_exp();

    if (token.type == TokenType::LT || token.type == TokenType::EQ ||
        token.type == TokenType::GT || token.type == TokenType::LTE ||
        token.type == TokenType::GTE || token.type == TokenType::NEQ)
    {

        std::shared_ptr<TreeNode> opNode = newExpNode(ExpKind::OP_K);
        opNode->child[0] = expNode;

        // 设置运算符类型
        switch (token.type)
        {
        case TokenType::LT:
            opNode->attr.op = OpKind::LT_OP;
            break;
        case TokenType::EQ:
            opNode->attr.op = OpKind::EQ_OP;
            break;
        case TokenType::GT:
            opNode->attr.op = OpKind::GT_OP;
            break;
        case TokenType::LTE:
            opNode->attr.op = OpKind::LTE_OP;
            break;
        case TokenType::GTE:
            opNode->attr.op = OpKind::GTE_OP;
            break;
        case TokenType::NEQ:
            opNode->attr.op = OpKind::NEQ_OP;
            break;
        default:
            break;
        }

        match(token.type);
        opNode->child[1] = simple_exp();

        // 处理逻辑运算符 AND 和 OR
        while (token.type == TokenType::AND || token.type == TokenType::OR)
        {
            std::shared_ptr<TreeNode> logicNode = newExpNode(ExpKind::OP_K);
            logicNode->child[0] = opNode;

            // 设置逻辑运算符类型
            if (token.type == TokenType::AND)
            {
                logicNode->attr.op = OpKind::AND_OP;
            }
            else
            { // OR
                logicNode->attr.op = OpKind::OR_OP;
            }

            match(token.type);
            logicNode->child[1] = simple_exp();

            opNode = logicNode;
        }

        return opNode;
    }

    // 处理单独的逻辑运算符 AND 和 OR
    if (token.type == TokenType::AND || token.type == TokenType::OR)
    {
        std::shared_ptr<TreeNode> logicNode = newExpNode(ExpKind::OP_K);
        logicNode->child[0] = expNode;

        // 设置逻辑运算符类型
        if (token.type == TokenType::AND)
        {
            logicNode->attr.op = OpKind::AND_OP;
        }
        else
        { // OR
            logicNode->attr.op = OpKind::OR_OP;
        }

        match(token.type);
        logicNode->child[1] = simple_exp();

        return logicNode;
    }

    return expNode;
}

// 简单表达式
std::shared_ptr<TreeNode> Parser::simple_exp()
{
    std::shared_ptr<TreeNode> expNode = term();

    while (token.type == TokenType::PLUS || token.type == TokenType::MINUS)
    {
        std::shared_ptr<TreeNode> opNode = newExpNode(ExpKind::OP_K);
        opNode->child[0] = expNode;

        // 设置运算符类型
        if (token.type == TokenType::PLUS)
        {
            opNode->attr.op = OpKind::PLUS_OP;
        }
        else
        {
            opNode->attr.op = OpKind::MINUS_OP;
        }

        match(token.type);
        opNode->child[1] = term();

        expNode = opNode;
    }

    return expNode;
}

// 项
std::shared_ptr<TreeNode> Parser::term()
{
    std::shared_ptr<TreeNode> expNode = factor();

    while (token.type == TokenType::TIMES || token.type == TokenType::OVER ||
           token.type == TokenType::MOD || token.type == TokenType::POWER)
    {

        std::shared_ptr<TreeNode> opNode = newExpNode(ExpKind::OP_K);
        opNode->child[0] = expNode;

        // 设置运算符类型
        switch (token.type)
        {
        case TokenType::TIMES:
            opNode->attr.op = OpKind::TIMES_OP;
            break;
        case TokenType::OVER:
            opNode->attr.op = OpKind::OVER_OP;
            break;
        case TokenType::MOD:
            opNode->attr.op = OpKind::MOD_OP;
            break;
        case TokenType::POWER:
            opNode->attr.op = OpKind::POWER_OP;
            break;
        default:
            break;
        }

        match(token.type);
        opNode->child[1] = factor();

        expNode = opNode;
    }

    return expNode;
}

// 因子
std::shared_ptr<TreeNode> Parser::factor()
{
    std::shared_ptr<TreeNode> expNode = nullptr;

    switch (token.type)
    {
    case TokenType::LPAREN:
        match(TokenType::LPAREN);
        expNode = exp();
        match(TokenType::RPAREN);
        break;
    case TokenType::NUM:
        expNode = newExpNode(ExpKind::CONST_K);
        expNode->attr.val = std::stoi(token.lexeme);
        match(TokenType::NUM);
        break;
    case TokenType::ID:
        expNode = newExpNode(ExpKind::ID_K);
        expNode->attr.name = token.lexeme;
        match(TokenType::ID);

        // 检查后缀++或--
        if (token.type == TokenType::INC)
        {
            std::shared_ptr<TreeNode> opNode = newExpNode(ExpKind::OP_K);
            opNode->attr.op = OpKind::INC_OP;
            opNode->child[0] = expNode;
            expNode = opNode;
            match(TokenType::INC);
        }
        else if (token.type == TokenType::DEC)
        {
            std::shared_ptr<TreeNode> opNode = newExpNode(ExpKind::OP_K);
            opNode->attr.op = OpKind::DEC_OP;
            opNode->child[0] = expNode;
            expNode = opNode;
            match(TokenType::DEC);
        }
        break;
    default:
        syntaxError("Unexpected token " + Scanner::getTokenTypeName(token.type));
        break;
    }

    return expNode;
}

// 开始语法分析
std::shared_ptr<TreeNode> Parser::parse()
{
    std::shared_ptr<TreeNode> syntaxTree = stmt_sequence();

    if (token.type != TokenType::ENDFILE)
    {
        syntaxError("Code ends before file");
    }

    return syntaxTree;
}

// 打印语法树（用于调试）
void Parser::printTree(std::shared_ptr<TreeNode> tree, int indent)
{
    if (tree == nullptr)
        return;

    // 打印缩进
    for (int i = 0; i < indent; i++)
    {
        std::cout << "  ";
    }

    // 根据节点类型打印信息
    if (tree->nodeKind == NodeKind::STMT_K)
    {
        switch (tree->kind.stmt)
        {
        case StmtKind::IF_K:
            std::cout << "If\n";
            break;
        case StmtKind::REPEAT_K:
            std::cout << "Repeat\n";
            break;
        case StmtKind::ASSIGN_K:
            std::cout << "Assign to: " << tree->attr.name << "\n";
            break;
        case StmtKind::READ_K:
            std::cout << "Read: " << tree->attr.name << "\n";
            break;
        case StmtKind::WRITE_K:
            std::cout << "Write\n";
            break;
        case StmtKind::WHILE_K:
            std::cout << "While\n";
            break;
        case StmtKind::FOR_K:
            std::cout << "For\n";
            break;
        case StmtKind::PLUSASSIGN_K:
            std::cout << "PlusAssign to: " << tree->attr.name << "\n";
            break;
        case StmtKind::MINUSASSIGN_K:
            std::cout << "MinusAssign to: " << tree->attr.name << "\n";
            break;
        default:
            std::cout << "Unknown statement type\n";
            break;
        }
    }
    else if (tree->nodeKind == NodeKind::EXP_K)
    {
        switch (tree->kind.exp)
        {
        case ExpKind::OP_K:
            std::cout << "Op: ";
            switch (tree->attr.op)
            {
            case OpKind::PLUS_OP:
                std::cout << "+";
                break;
            case OpKind::MINUS_OP:
                std::cout << "-";
                break;
            case OpKind::TIMES_OP:
                std::cout << "*";
                break;
            case OpKind::OVER_OP:
                std::cout << "/";
                break;
            case OpKind::LT_OP:
                std::cout << "<";
                break;
            case OpKind::EQ_OP:
                std::cout << "=";
                break;
            case OpKind::GT_OP:
                std::cout << ">";
                break;
            case OpKind::LTE_OP:
                std::cout << "<=";
                break;
            case OpKind::GTE_OP:
                std::cout << ">=";
                break;
            case OpKind::NEQ_OP:
                std::cout << "<>";
                break;
            case OpKind::MOD_OP:
                std::cout << "%";
                break;
            case OpKind::POWER_OP:
                std::cout << "^";
                break;
            default:
                std::cout << "Unknown op";
                break;
            }
            std::cout << "\n";
            break;
        case ExpKind::CONST_K:
            std::cout << "Const: " << tree->attr.val << "\n";
            break;
        case ExpKind::ID_K:
            std::cout << "Id: " << tree->attr.name << "\n";
            break;
        default:
            std::cout << "Unknown expression type\n";
            break;
        }
    }
    else
    {
        std::cout << "Unknown node kind\n";
    }

    // 递归打印子节点
    for (int i = 0; i < 3; i++)
    {
        if (tree->child[i] != nullptr)
        {
            printTree(tree->child[i], indent + 1);
        }
    }

    // 递归打印兄弟节点
    if (tree->sibling != nullptr)
    {
        printTree(tree->sibling, indent);
    }
}

// 打印语法树
void Parser::printTree()
{
    std::shared_ptr<TreeNode> syntaxTree = parse();
    std::cout << "\nSyntax tree:\n";
    printTree(syntaxTree, 0);
}