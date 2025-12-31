#include <string>
#include <sstream>
#include <fstream>
#include "parser.h"
#include "codegen.h"

// Windows API headers
#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <sstream>
#include <fstream>
#include "parser.h"
#include "codegen.h"

// 全局变量
HWND hEditSource, hEditCode, hButtonOpen, hButtonSave, hButtonCompile;
std::string currentFilePath;
CodeGenerator codeGen;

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
            if (!currentFilePath.empty())
            {
                try
                {
                    // 创建语法分析器
                    Parser parser(currentFilePath);

                    // 进行语法分析，生成语法树
                    std::shared_ptr<TreeNode> syntaxTree = parser.parse();

                    // 生成中间代码
                    codeGen = CodeGenerator();
                    codeGen.generate(syntaxTree);

                    // 显示中间代码
                    const auto &quads = codeGen.getQuadruples();
                    std::wstringstream wss;
                    for (size_t i = 0; i < quads.size(); ++i)
                    {
                        std::string quadStr = quads[i].toString();
                        int len = MultiByteToWideChar(CP_UTF8, 0, quadStr.c_str(), -1, NULL, 0);
                        WCHAR *wQuadStr = new WCHAR[len];
                        MultiByteToWideChar(CP_UTF8, 0, quadStr.c_str(), -1, wQuadStr, len);
                        wss << i << L": " << wQuadStr << L"\r\n";
                        delete[] wQuadStr;
                    }
                    SetWindowTextW(hEditCode, wss.str().c_str());

                    MessageBoxW(hwnd, L"编译成功！", L"成功", MB_OK | MB_ICONINFORMATION);
                }
                catch (const std::exception &e)
                {
                    std::string errorMsg = "编译失败：";
                    errorMsg += e.what();

                    // 转换错误消息为宽字符
                    int len = MultiByteToWideChar(CP_UTF8, 0, errorMsg.c_str(), -1, NULL, 0);
                    WCHAR *wErrorMsg = new WCHAR[len];
                    MultiByteToWideChar(CP_UTF8, 0, errorMsg.c_str(), -1, wErrorMsg, len);

                    MessageBoxW(hwnd, wErrorMsg, L"错误", MB_OK | MB_ICONERROR);
                    SetWindowTextW(hEditCode, L"");

                    delete[] wErrorMsg;
                }
            }
            else
            {
                MessageBoxW(hwnd, L"请先选择源文件", L"警告", MB_OK | MB_ICONWARNING);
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