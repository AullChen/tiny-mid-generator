#include "scanner.h"
#include <cctype>
#include <stdexcept>

Scanner::Scanner(const std::string &filename) : lineNum(1), endOfFile(false)
{
    source.open(filename);
    if (!source.is_open())
    {
        throw std::runtime_error("Cannot open source file: " + filename);
    }

    // 初始化保留字表
    reservedWords["if"] = TokenType::IF;
    reservedWords["then"] = TokenType::THEN;
    reservedWords["else"] = TokenType::ELSE;
    reservedWords["end"] = TokenType::END;
    reservedWords["repeat"] = TokenType::REPEAT;
    reservedWords["until"] = TokenType::UNTIL;
    reservedWords["read"] = TokenType::READ;
    reservedWords["write"] = TokenType::WRITE;

    // 扩充的保留字
    reservedWords["while"] = TokenType::WHILE;
    reservedWords["do"] = TokenType::DO;
    reservedWords["enddo"] = TokenType::ENDDO;
    reservedWords["for"] = TokenType::FOR;
    reservedWords["to"] = TokenType::TO;
    reservedWords["downto"] = TokenType::DOWNTO;
    reservedWords["and"] = TokenType::AND;
    reservedWords["or"] = TokenType::OR;

    // 读取第一个字符
    getNextChar();
}

Scanner::~Scanner()
{
    if (source.is_open())
    {
        source.close();
    }
}

void Scanner::getNextChar()
{
    if (source.get(currentChar))
    {
        // 成功读取字符
    }
    else
    {
        endOfFile = true;
        currentChar = EOF;
    }
}

void Scanner::skipWhitespace()
{
    while (!endOfFile)
    {
        if (std::isspace(currentChar))
        {
            if (currentChar == '\n')
            {
                lineNum++;
            }
            // 跳过\r字符，不增加行号
            getNextChar();
        }
        else if (currentChar == '{')
        { // 跳过注释
            do
            {
                getNextChar();
                if (currentChar == '\n')
                {
                    lineNum++;
                }
                if (endOfFile)
                {
                    std::cerr << "Error: Unclosed comment at line " << lineNum << std::endl;
                    break;
                }
            } while (currentChar != '}');
            if (!endOfFile)
            {
                getNextChar();
            }
        }
        else
        {
            break;
        }
    }
}

Token Scanner::handleIdentifier()
{
    Token token;
    token.lineNum = lineNum;
    token.lexeme = "";

    // 收集标识符字符
    do
    {
        token.lexeme += currentChar;
        getNextChar();
    } while (!endOfFile && (std::isalnum(currentChar) || currentChar == '_'));

    // 检查是否是保留字
    auto it = reservedWords.find(token.lexeme);
    if (it != reservedWords.end())
    {
        token.type = it->second;
    }
    else
    {
        token.type = TokenType::ID;
    }

    return token;
}

Token Scanner::handleNumber()
{
    Token token;
    token.lineNum = lineNum;
    token.lexeme = "";
    token.type = TokenType::NUM;

    // 收集数字字符
    do
    {
        token.lexeme += currentChar;
        getNextChar();
    } while (!endOfFile && std::isdigit(currentChar));

    return token;
}

Token Scanner::handleSpecialSymbol()
{
    Token token;
    token.lineNum = lineNum;
    token.lexeme = currentChar;

    switch (currentChar)
    {
    case '=':
        token.type = TokenType::EQ;
        break;
    case '<':
        getNextChar();
        if (currentChar == '=')
        {
            token.type = TokenType::LTE;
            token.lexeme += currentChar;
            getNextChar();
        }
        else if (currentChar == '>')
        {
            token.type = TokenType::NEQ;
            token.lexeme += currentChar;
            getNextChar();
        }
        else
        {
            token.type = TokenType::LT;
        }
        return token;
    case '>':
        getNextChar();
        if (currentChar == '=')
        {
            token.type = TokenType::GTE;
            token.lexeme += currentChar;
            getNextChar();
        }
        else
        {
            token.type = TokenType::GT;
        }
        return token;
    case '+':
        getNextChar();
        if (currentChar == '=')
        {
            token.type = TokenType::PLUSASSIGN;
            token.lexeme += currentChar;
            getNextChar();
        }
        else if (currentChar == '+')
        {
            token.type = TokenType::INC;
            token.lexeme += currentChar;
            getNextChar();
        }
        else
        {
            token.type = TokenType::PLUS;
        }
        return token;
    case '-':
        getNextChar();
        if (currentChar == '=')
        {
            token.type = TokenType::MINUSASSIGN;
            token.lexeme += currentChar;
            getNextChar();
        }
        else if (currentChar == '-')
        {
            token.type = TokenType::DEC;
            token.lexeme += currentChar;
            getNextChar();
        }
        else
        {
            token.type = TokenType::MINUS;
        }
        return token;
    case '*':
        token.type = TokenType::TIMES;
        break;
    case '/':
        token.type = TokenType::OVER;
        break;
    case '%':
        token.type = TokenType::MOD;
        break;
    case '^':
        token.type = TokenType::POWER;
        break;
    case '(':
        token.type = TokenType::LPAREN;
        break;
    case ')':
        token.type = TokenType::RPAREN;
        break;
    case ';':
        token.type = TokenType::SEMI;
        break;
    case ':':
        getNextChar();
        if (currentChar == '=')
        {
            token.type = TokenType::ASSIGN;
            token.lexeme += currentChar;
            getNextChar();
        }
        else
        {
            token.type = TokenType::ERR;
            token.lexeme = ":";
        }
        return token;
    default:
        token.type = TokenType::ERR;
        break;
    }

    getNextChar();
    return token;
}

Token Scanner::getToken()
{
    // 跳过空白字符和注释
    skipWhitespace();

    // 创建词法单元
    Token token;
    token.lineNum = lineNum;

    // 检查文件结束
    if (endOfFile)
    {
        token.type = TokenType::ENDFILE;
        token.lexeme = "EOF";
        return token;
    }

    // 根据当前字符类型处理不同的词法单元
    if (std::isalpha(currentChar) || currentChar == '_')
    {
        return handleIdentifier();
    }
    else if (std::isdigit(currentChar))
    {
        return handleNumber();
    }
    else
    {
        return handleSpecialSymbol();
    }
}

std::string Scanner::getTokenTypeName(TokenType type)
{
    switch (type)
    {
    case TokenType::ENDFILE:
        return "ENDFILE";
    case TokenType::ERR:
        return "ERR";
    case TokenType::IF:
        return "IF";
    case TokenType::THEN:
        return "THEN";
    case TokenType::ELSE:
        return "ELSE";
    case TokenType::END:
        return "END";
    case TokenType::REPEAT:
        return "REPEAT";
    case TokenType::UNTIL:
        return "UNTIL";
    case TokenType::READ:
        return "READ";
    case TokenType::WRITE:
        return "WRITE";
    case TokenType::WHILE:
        return "WHILE";
    case TokenType::DO:
        return "DO";
    case TokenType::ENDDO:
        return "ENDDO";
    case TokenType::FOR:
        return "FOR";
    case TokenType::TO:
        return "TO";
    case TokenType::DOWNTO:
        return "DOWNTO";
    case TokenType::AND:
        return "AND";
    case TokenType::OR:
        return "OR";
    case TokenType::ID:
        return "ID";
    case TokenType::NUM:
        return "NUM";
    case TokenType::ASSIGN:
        return "ASSIGN";
    case TokenType::EQ:
        return "EQ";
    case TokenType::LT:
        return "LT";
    case TokenType::GT:
        return "GT";
    case TokenType::LTE:
        return "LTE";
    case TokenType::GTE:
        return "GTE";
    case TokenType::NEQ:
        return "NEQ";
    case TokenType::PLUS:
        return "PLUS";
    case TokenType::MINUS:
        return "MINUS";
    case TokenType::TIMES:
        return "TIMES";
    case TokenType::OVER:
        return "OVER";
    case TokenType::MOD:
        return "MOD";
    case TokenType::POWER:
        return "POWER";
    case TokenType::PLUSASSIGN:
        return "PLUSASSIGN";
    case TokenType::MINUSASSIGN:
        return "MINUSASSIGN";
    case TokenType::INC:
        return "INC";
    case TokenType::DEC:
        return "DEC";
    case TokenType::LPAREN:
        return "LPAREN";
    case TokenType::RPAREN:
        return "RPAREN";
    case TokenType::SEMI:
        return "SEMI";
    default:
        return "UNKNOWN";
    }
}