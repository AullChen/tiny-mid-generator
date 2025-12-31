#ifndef SCANNER_H
#define SCANNER_H

#define UNICODE
#define _UNICODE

#ifdef ERROR
#undef ERROR
#endif

#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>

// 词法单元类型
enum class TokenType
{
    // 特殊标记
    ENDFILE,
    ERR,
    // 保留字
    IF,
    THEN,
    ELSE,
    END,
    REPEAT,
    UNTIL,
    READ,
    WRITE,
    // 扩充的保留字
    WHILE,
    DO,
    ENDDO,
    FOR,
    TO,
    DOWNTO,
    AND,
    OR,
    // 标识符和数字
    ID,
    NUM,
    // 特殊符号
    ASSIGN,
    EQ,
    LT,
    PLUS,
    MINUS,
    TIMES,
    OVER,
    LPAREN,
    RPAREN,
    SEMI,
    // 扩充的特殊符号
    GT,
    LTE,
    GTE,
    NEQ,
    MOD,
    POWER,
    PLUSASSIGN,
    MINUSASSIGN,
    INC,
    DEC
};

// 词法单元结构
struct Token
{
    TokenType type;     // 词法单元类型
    std::string lexeme; // 词素
    int lineNum;        // 行号
};

// 词法分析器类
class Scanner
{
private:
    std::ifstream source;                                     // 源文件
    int lineNum;                                              // 当前行号
    char currentChar;                                         // 当前字符
    bool endOfFile;                                           // 文件结束标志
    std::unordered_map<std::string, TokenType> reservedWords; // 保留字表

    // 获取下一个字符
    void getNextChar();

    // 跳过空白字符和注释
    void skipWhitespace();

    // 处理标识符和保留字
    Token handleIdentifier();

    // 处理数字
    Token handleNumber();

    // 处理特殊符号
    Token handleSpecialSymbol();

public:
    // 构造函数
    Scanner(const std::string &filename);

    // 析构函数
    ~Scanner();

    // 获取下一个词法单元
    Token getToken();

    // 获取当前行号
    int getLineNum() const { return lineNum; }

    // 获取词法单元类型的字符串表示
    static std::string getTokenTypeName(TokenType type);
};

#endif // SCANNER_H