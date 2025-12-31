#include <string>
#include <sstream>
#include <fstream>
#include <cstdio> // for tmpnam
#include "parser.h"
#include "codegen.h"

// Windows API headers
#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include "codegen.h"

// 全局变量
HWND hEditSource, hEditCode, hButtonOpen, hButtonSave, hButtonCompile;
std::string currentFilePath;
CodeGenerator codeGen;

// 命令行编译函数
void compileFromFile(const std::string &filename)
{
    try
    {
        printf("开始编译文件: %s\n", filename.c_str());

        // 创建语法分析器
        Parser parser(filename);

        // 进行语法分析，生成语法树
        printf("开始语法分析\n");
        std::shared_ptr<TreeNode> syntaxTree = parser.parse();
        printf("语法分析完成\n");

        // 生成中间代码
        printf("开始生成中间代码\n");
        CodeGenerator codeGen;
        codeGen.generate(syntaxTree);
        printf("中间代码生成完成\n");

        // 输出中间代码
        const auto &quads = codeGen.getQuadruples();
        printf("生成 %zu 个四元式:\n", quads.size());
        for (size_t i = 0; i < quads.size(); ++i)
        {
            std::string quadStr = quads[i].toString();
            printf("%zu: %s\n", i, quadStr.c_str());
        }

        printf("编译成功！\n");
    }
    catch (const std::exception &e)
    {
        printf("编译失败: %s\n", e.what());
        // 不调用exit(1)，让程序继续运行，窗口保持打开
    }
}

// main函数用于命令行模式
int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        // 命令行模式
        std::string filename = argv[1];
        compileFromFile(filename);
        return 0;
    }
    else
    {
        // GUI模式 - 委托给WinMain
        return WinMain(GetModuleHandle(NULL), NULL, NULL, SW_SHOW);
    }
}

// 窗口过程函数
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
    {
        if (LOWORD(wParam) == 1)
        { // 打开文件按钮
            OPENFILENAMEW ofn;
            WCHAR szFile[260] = {0};

            ZeroMemory(&ofn, sizeof(ofn));
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hwnd;
            ofn.lpstrFile = szFile;
            ofn.nMaxFile = sizeof(szFile) / sizeof(WCHAR);
            ofn.lpstrFilter = L"TINY文件 (*.tiny)\0*.tiny\0所有文件 (*.*)\0*.*\0";
            ofn.nFilterIndex = 1;
            ofn.lpstrFileTitle = NULL;
            ofn.nMaxFileTitle = 0;
            ofn.lpstrInitialDir = NULL;
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

            if (GetOpenFileNameW(&ofn) == TRUE)
            {
                // 转换宽字符路径为多字节字符串
                char mbPath[260];
                WideCharToMultiByte(CP_UTF8, 0, szFile, -1, mbPath, sizeof(mbPath), NULL, NULL);
                currentFilePath = mbPath;

                // 读取文件内容
                std::ifstream file(currentFilePath);
                if (file.is_open())
                {
                    std::string content((std::istreambuf_iterator<char>(file)),
                                        std::istreambuf_iterator<char>());
                    file.close();

                    // 转换UTF-8内容为宽字符并显示
                    int len = MultiByteToWideChar(CP_UTF8, 0, content.c_str(), -1, NULL, 0);
                    WCHAR *wContent = new WCHAR[len];
                    MultiByteToWideChar(CP_UTF8, 0, content.c_str(), -1, wContent, len);
                    SetWindowTextW(hEditSource, wContent);
                    delete[] wContent;

                    // 清空中间代码显示
                    SetWindowTextW(hEditCode, L"");
                }
            }
        }
        else if (LOWORD(wParam) == 2)
        { // 保存文件按钮
            OPENFILENAMEW ofn;
            WCHAR szFile[260] = {0};

            ZeroMemory(&ofn, sizeof(ofn));
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hwnd;
            ofn.lpstrFile = szFile;
            ofn.nMaxFile = sizeof(szFile) / sizeof(WCHAR);
            ofn.lpstrFilter = L"TINY文件 (*.tiny)\0*.tiny\0所有文件 (*.*)\0*.*\0";
            ofn.nFilterIndex = 1;
            ofn.lpstrFileTitle = NULL;
            ofn.nMaxFileTitle = 0;
            ofn.lpstrInitialDir = NULL;
            ofn.Flags = OFN_OVERWRITEPROMPT;
            ofn.lpstrDefExt = L"tiny";

            if (GetSaveFileNameW(&ofn) == TRUE)
            {
                // 获取编辑框内容
                int len = GetWindowTextLengthW(hEditSource) + 1;
                WCHAR *wContent = new WCHAR[len];
                GetWindowTextW(hEditSource, wContent, len);

                // 转换宽字符为UTF-8
                char mbPath[260];
                WideCharToMultiByte(CP_UTF8, 0, szFile, -1, mbPath, sizeof(mbPath), NULL, NULL);

                char *content = new char[len * 3]; // UTF-8可能需要更多空间
                WideCharToMultiByte(CP_UTF8, 0, wContent, -1, content, len * 3, NULL, NULL);

                // 保存到文件
                std::ofstream file(mbPath);
                if (file.is_open())
                {
                    file << content;
                    file.close();
                    MessageBoxW(hwnd, L"文件保存成功！", L"成功", MB_OK | MB_ICONINFORMATION);
                }
                else
                {
                    MessageBoxW(hwnd, L"文件保存失败！", L"错误", MB_OK | MB_ICONERROR);
                }

                delete[] wContent;
                delete[] content;
            }
        }
        else if (LOWORD(wParam) == 3)
        { // 编译按钮
            // 获取编辑框中的源代码
            int len = GetWindowTextLengthW(hEditSource) + 1;
            if (len > 1)
            { // 确保有内容
                WCHAR *wSourceCode = new WCHAR[len];
                GetWindowTextW(hEditSource, wSourceCode, len);

                // 转换宽字符为UTF-8
                char *sourceCode = new char[len * 3];
                int converted = WideCharToMultiByte(CP_UTF8, 0, wSourceCode, -1, sourceCode, len * 3, NULL, NULL);

                if (converted == 0)
                {
                    MessageBoxW(hwnd, L"字符串转换失败", L"错误", MB_OK | MB_ICONERROR);
                    delete[] wSourceCode;
                    return 0;
                }

                printf("转换后的源代码长度: %d\n", converted);
                printf("源代码内容:\n%s\n", sourceCode);

                try
                {
                    printf("开始编译过程\n");
                    // 创建临时文件
                    std::string tempFileName = "temp_source.tiny";
                    printf("临时文件名: %s\n", tempFileName.c_str());

                    std::ofstream tempFile(tempFileName.c_str(), std::ios::binary);
                    if (tempFile.is_open())
                    {
                        printf("写入源代码到临时文件\n");
                        // 确保字符串以换行符结束，如果没有的话
                        std::string sourceStr(sourceCode);
                        if (!sourceStr.empty() && sourceStr.back() != '\n')
                        {
                            sourceStr += '\n';
                        }
                        tempFile.write(sourceStr.c_str(), sourceStr.length());
                        tempFile.close();
                        printf("临时文件写入完成，写入 %zu 字节\n", sourceStr.length());

                        // 读取临时文件内容验证
                        std::ifstream checkFile(tempFileName.c_str());
                        if (checkFile.is_open())
                        {
                            std::string content((std::istreambuf_iterator<char>(checkFile)), std::istreambuf_iterator<char>());
                            printf("临时文件内容:\n%s\n", content.c_str());
                            checkFile.close();
                        }

                        // 创建语法分析器
                        printf("创建语法分析器\n");
                        Parser parser(tempFileName);

                        // 进行语法分析，生成语法树
                        printf("开始语法分析\n");
                        std::shared_ptr<TreeNode> syntaxTree = parser.parse();
                        printf("语法分析完成\n");

                        // 生成中间代码
                        printf("开始生成中间代码\n");
                        codeGen = CodeGenerator();
                        codeGen.generate(syntaxTree);
                        printf("中间代码生成完成\n");

                        // 显示中间代码
                        const auto &quads = codeGen.getQuadruples();
                        std::wstringstream wss;
                        printf("生成 %zu 个四元式\n", quads.size());
                        for (size_t i = 0; i < quads.size(); ++i)
                        {
                            std::string quadStr = quads[i].toString();
                            printf("四元式 %zu: %s\n", i, quadStr.c_str());
                            int quadLen = MultiByteToWideChar(CP_UTF8, 0, quadStr.c_str(), -1, NULL, 0);
                            if (quadLen > 0)
                            {
                                WCHAR *wQuadStr = new WCHAR[quadLen];
                                MultiByteToWideChar(CP_UTF8, 0, quadStr.c_str(), -1, wQuadStr, quadLen);
                                wss << i << L": " << wQuadStr << L"\r\n";
                                delete[] wQuadStr;
                            }
                        }
                        SetWindowTextW(hEditCode, wss.str().c_str());

                        MessageBoxW(hwnd, L"编译成功！", L"成功", MB_OK | MB_ICONINFORMATION);

                        // 删除临时文件
                        remove(tempFileName.c_str());
                    }
                    else
                    {
                        MessageBoxW(hwnd, L"无法创建临时文件", L"错误", MB_OK | MB_ICONERROR);
                    }
                }
                catch (const std::exception &e)
                {
                    std::string errorMsg = "编译失败：";
                    errorMsg += e.what();
                    printf("编译异常: %s\n", errorMsg.c_str());

                    // 转换错误消息为宽字符
                    int errorLen = MultiByteToWideChar(CP_UTF8, 0, errorMsg.c_str(), -1, NULL, 0);
                    if (errorLen > 0)
                    {
                        WCHAR *wErrorMsg = new WCHAR[errorLen];
                        MultiByteToWideChar(CP_UTF8, 0, errorMsg.c_str(), -1, wErrorMsg, errorLen);
                        MessageBoxW(hwnd, wErrorMsg, L"错误", MB_OK | MB_ICONERROR);
                        delete[] wErrorMsg;
                    }

                    SetWindowTextW(hEditCode, L"");
                }

                delete[] wSourceCode;
                delete[] sourceCode;
            }
            else
            {
                MessageBoxW(hwnd, L"请先输入源代码", L"警告", MB_OK | MB_ICONWARNING);
            }
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // 分配控制台用于调试输出
    AllocConsole();
    freopen("CONOUT$", "w", stdout);
    freopen("CONOUT$", "w", stderr);

    printf("程序启动\n");

    // 注册窗口类
    const WCHAR CLASS_NAME[] = L"TinyCompilerWindow";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    // 创建窗口
    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"TINY扩充语言编译器",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1000, 700,
        NULL,
        NULL,
        hInstance,
        NULL);

    if (hwnd == NULL)
    {
        return 0;
    }

    // 创建控件
    // 文件选择区域
    CreateWindowW(L"STATIC", L"源文件：", WS_VISIBLE | WS_CHILD, 10, 10, 60, 20, hwnd, NULL, hInstance, NULL);
    hButtonOpen = CreateWindowW(L"BUTTON", L"打开文件", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                80, 10, 100, 30, hwnd, (HMENU)1, hInstance, NULL);
    hButtonSave = CreateWindowW(L"BUTTON", L"保存文件", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                190, 10, 100, 30, hwnd, (HMENU)2, hInstance, NULL);

    // 源代码编辑框（现在允许编辑）
    CreateWindowW(L"STATIC", L"源代码：", WS_VISIBLE | WS_CHILD, 10, 50, 60, 20, hwnd, NULL, hInstance, NULL);
    hEditSource = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_VSCROLL | ES_MULTILINE,
                                10, 70, 470, 250, hwnd, NULL, hInstance, NULL);

    // 中间代码编辑框
    CreateWindowW(L"STATIC", L"中间代码：", WS_VISIBLE | WS_CHILD, 500, 50, 80, 20, hwnd, NULL, hInstance, NULL);
    hEditCode = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                              500, 70, 470, 250, hwnd, NULL, hInstance, NULL);

    // 编译按钮
    hButtonCompile = CreateWindowW(L"BUTTON", L"编译生成中间代码", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                   10, 330, 200, 30, hwnd, (HMENU)3, hInstance, NULL);

    // 设置字体
    HFONT hFont = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                              DEFAULT_PITCH | FF_SWISS, L"Consolas");
    SendMessageW(hEditSource, WM_SETFONT, (WPARAM)hFont, TRUE);
    SendMessageW(hEditCode, WM_SETFONT, (WPARAM)hFont, TRUE);

    // 显示窗口
    ShowWindow(hwnd, nCmdShow);

    // 消息循环
    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}