# TINY扩充语言编译器

## 项目简介

本项目是TINY语言的扩充版本编译器，实现了词法分析、语法分析和中间代码生成功能。扩充的语法包括while循环、Pascal风格for循环、扩充的算术运算符、比较运算符和复合赋值运算符等。

## 扩充的语法特性

### 1. while循环
```
while-stmt --> while exp do stmt-sequence enddo
```

### 2. for循环（Pascal风格）
```
for-stmt --> for identifier := simple-exp to|downto simple-exp do stmt-sequence enddo
```

**示例：**
```tiny
{ 增量循环 }
for i := 1 to 5 do
    write i;
enddo;

{ 减量循环 }
for j := 10 downto 1 do
    write j;
enddo;
```

### 3. 自增/自减运算符
- `++`：前置自增运算符（变量自增1）
- `--`：前置自减运算符（变量自减1）

**示例：**
```tiny
x := 5;
x++;        { x = x + 1 }
x--;        { x = x - 1 }
```

### 4. 复合赋值运算符
- `+=`：加法赋值
- `-=`：减法赋值

**示例：**
```tiny
x := 10;
x += 5;  { x = x + 5 }
x -= 3;  { x = x - 3 }
```

### 5. 扩充的算术运算符
- `%`：求余运算符
- `^`：乘方运算符

**示例：**
```tiny
a := 15 % 4;  { 求余 }
b := 2 ^ 3;   { 乘方 }
```

### 6. 扩充的比较运算符
- `>`：大于
- `>=`：大于等于
- `<=`：小于等于
- `<>`：不等于

### 6. repeat-until循环
```
repeat-stmt --> repeat stmt-sequence until exp
```

## 构建和运行

### 环境要求

- **编译器**：MinGW GCC 或 MSVC
- **构建工具**：CMake 3.10+
- **操作系统**：Windows

### 构建项目

```bash
# 创建构建目录
mkdir build
cd build

# 配置CMake (MinGW)
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug

# 或使用MSVC
cmake .. -G "Visual Studio 16 2019" -DCMAKE_BUILD_TYPE=Debug

# 编译
make  # MinGW
# 或
cmake --build . --config Debug  # MSVC
```

### 运行程序

```bash
# GUI模式（默认）
./bin/tiny_gen.exe

# 命令行模式
./bin/tiny_gen.exe test/test1.tiny
```

## 测试

项目包含两个测试文件：

- `test/test1.tiny`：测试基础语法和所有扩充特性
- `test/test_new_features.tiny`：专门测试扩充语法特性

运行测试：
```bash
./bin/tiny_gen.exe test/test1.tiny
./bin/tiny_gen.exe test/test_new_features.tiny
```

## 语法示例

### 基本语法
```tiny
{ 变量声明和赋值 }
x := 10;
y := 5;

{ 条件语句 }
if x > y then
    write x;
else
    write y;
end;

{ while循环 }
while x > 0 do
    write x;
    x := x - 1;
enddo;
```

### 扩充语法
```tiny
{ for循环 }
for i := 1 to 5 do
    write i;
enddo;

{ 复合赋值 }
a := 10;
a += 5;  { a = 15 }
a -= 3;  { a = 12 }

{ 扩充运算符 }
b := 17 % 5;  { 求余：2 }
c := 2 ^ 4;   { 乘方：16 }
{ 自增/自减运算符 }
counter := 5;
counter++;    { counter = counter + 1 }
counter--;    { counter = counter - 1 }
{ repeat循环 }
count := 0;
repeat
    count := count + 1;
    write count;
until count = 3;
```

## 开发说明

- **词法分析**：`scanner.cpp` 识别关键字、标识符、运算符等
- **语法分析**：`parser.cpp` 构建语法树，支持递归下降分析
- **代码生成**：`codegen.cpp` 生成四元组中间代码
- **GUI界面**：`main.cpp` 使用WinAPI实现Windows界面

## 许可证

本项目仅用于教学和学习目的。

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