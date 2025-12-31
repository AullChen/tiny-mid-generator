# TINY扩充语言编译器

## 项目简介

本项目是TINY语言的扩充版本编译器，实现了词法分析、语法分析和中间代码生成功能。扩充的语法包括while循环、for循环、扩充的算术运算符和比较运算符等。

## 扩充的语法特性

1. **while循环**：
   ```
   while-stmt --> while exp do stmt-sequence enddo
   ```

2. **for循环**（C语言风格）：
   ```
   for-stmt --> for ( identifier := simple-exp ; exp ; identifier ++ | identifier -- ) stmt-sequence
   ```

3. **扩充的算术运算符**：
   - `++`：前置自增运算符
   - `--`：前置自减运算符
   - `-=`：减法赋值运算符
   - `+=`：加法赋值运算符
   - `%`：求余运算符
   - `^`：乘方运算符

4. **扩充的比较运算符**：
   - `>`：大于
   - `<=`：小于等于
   - `>=`：大于等于
   - `<>`：不等于

## GUI功能

- **源程序编辑**：支持输入、编辑源程序代码
- **文件操作**：打开和保存.tiny文件
- **编译功能**：生成四元组中间代码并显示
- **Unicode支持**：正确显示中文字符

## 构建和运行

### 构建项目

```bash
# 创建构建目录
mkdir build
cd build

# 配置CMake
cmake .. -G "MinGW Makefiles"

# 编译项目
mingw32-make
```

### 运行GUI应用程序

```bash
# 运行编译器GUI
./bin/tiny_gen.exe
```

### GUI使用说明

1. 启动应用程序后，会显示一个窗口包含以下组件：
   - **源文件区域**：可编辑的源代码输入框
   - **中间代码区域**：显示生成的四元组中间代码
   - **打开文件按钮**：选择要编辑的.tiny文件
   - **保存文件按钮**：保存当前编辑的源代码
   - **编译按钮**：生成中间代码

2. 使用步骤：
   - 在源代码区域直接输入或编辑TINY程序
   - 或者点击"打开文件"加载现有文件
   - 编辑完成后可点击"保存文件"保存
   - 点击"编译生成中间代码"查看四元组输出

## 项目结构

```
├── src/                  # 源代码目录
│   ├── scanner.h/cpp     # 词法分析器
│   ├── parser.h/cpp      # 语法分析器
│   ├── codegen.h/cpp     # 中间代码生成器
│   └── main.cpp          # WinAPI GUI主程序
├── test/                 # 测试目录
│   ├── test1.tiny        # 测试文件1
│   ├── test2.tiny        # 测试文件2
│   └── test_new_features.tiny # 新功能测试文件
├── CMakeLists.txt        # CMake配置文件
├── README.md             # 项目说明文档
└── test_compiler.bat     # 测试脚本
```</content>
<parameter name="filePath">f:\QtProject\TinyMidGenerator\README.md