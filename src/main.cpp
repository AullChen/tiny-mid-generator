#include <string>
#include <sstream>
#include <fstream>
#include "parser.h"
#include "codegen.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>

// 全局变量
HWND hEditSource, hEditCode, hButtonOpen, hButtonCompile;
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
            OPENFILENAME ofn;
            char szFile[260] = {0};

            ZeroMemory(&ofn, sizeof(ofn));
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hwnd;
            ofn.lpstrFile = szFile;
            ofn.nMaxFile = sizeof(szFile);
            ofn.lpstrFilter = "TINY文件 (*.tiny)\0*.tiny\0所有文件 (*.*)\0*.*\0";
            ofn.nFilterIndex = 1;
            ofn.lpstrFileTitle = NULL;
            ofn.nMaxFileTitle = 0;
            ofn.lpstrInitialDir = NULL;
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

            if (GetOpenFileName(&ofn) == TRUE)
            {
                currentFilePath = szFile;

                // 读取文件内容
                std::ifstream file(szFile);
                if (file.is_open())
                {
                    std::string content((std::istreambuf_iterator<char>(file)),
                                        std::istreambuf_iterator<char>());
                    file.close();

                    // 显示源代码
                    SetWindowText(hEditSource, content.c_str());

                    // 清空中间代码显示
                    SetWindowText(hEditCode, "");
                }
            }
        }
        else if (LOWORD(wParam) == 2)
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
                    std::stringstream ss;
                    for (size_t i = 0; i < quads.size(); ++i)
                    {
                        ss << i << ": " << quads[i].toString() << "\r\n";
                    }
                    SetWindowText(hEditCode, ss.str().c_str());

                    MessageBox(hwnd, "编译成功！", "成功", MB_OK | MB_ICONINFORMATION);
                }
                catch (const std::exception &e)
                {
                    std::string errorMsg = "编译失败：";
                    errorMsg += e.what();
                    MessageBox(hwnd, errorMsg.c_str(), "错误", MB_OK | MB_ICONERROR);
                    SetWindowText(hEditCode, "");
                }
            }
            else
            {
                MessageBox(hwnd, "请先选择源文件", "警告", MB_OK | MB_ICONWARNING);
            }
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // 注册窗口类
    const char CLASS_NAME[] = "TinyCompilerWindow";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);

    // 创建窗口
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "TINY扩充语言编译器",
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
    CreateWindow("STATIC", "源文件：", WS_VISIBLE | WS_CHILD, 10, 10, 60, 20, hwnd, NULL, hInstance, NULL);
    hButtonOpen = CreateWindow("BUTTON", "打开文件", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                               80, 10, 100, 30, hwnd, (HMENU)1, hInstance, NULL);

    // 源代码编辑框
    CreateWindow("STATIC", "源代码：", WS_VISIBLE | WS_CHILD, 10, 50, 60, 20, hwnd, NULL, hInstance, NULL);
    hEditSource = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                               10, 70, 470, 250, hwnd, NULL, hInstance, NULL);

    // 中间代码编辑框
    CreateWindow("STATIC", "中间代码：", WS_VISIBLE | WS_CHILD, 500, 50, 80, 20, hwnd, NULL, hInstance, NULL);
    hEditCode = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                             500, 70, 470, 250, hwnd, NULL, hInstance, NULL);

    // 编译按钮
    hButtonCompile = CreateWindow("BUTTON", "编译生成中间代码", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                  10, 330, 200, 30, hwnd, (HMENU)2, hInstance, NULL);

    // 设置字体
    HFONT hFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_SWISS, "Consolas");
    SendMessage(hEditSource, WM_SETFONT, (WPARAM)hFont, TRUE);
    SendMessage(hEditCode, WM_SETFONT, (WPARAM)hFont, TRUE);

    // 显示窗口
    ShowWindow(hwnd, nCmdShow);

    // 消息循环
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}