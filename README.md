# TINY扩充语言编译器

## 项目简介

本项目是TINY语言的扩充版本编译器，实现了词法分析、语法分析和中间代码生成功能。扩充的语法包括while循环、for循环、扩充的算术运算符和比较运算符等。

## 扩充的语法特性

1. **while循环**：
   ```
   while-stmt --> while exp do stmt-sequence enddo
   ```

2. **for循环**：
   ```
   for-stmt --> for identifier := simple-exp to simple-exp do stmt-sequence enddo
   for-stmt --> for identifier := simple-exp downto simple-exp do stmt-sequence enddo
   ```

3. **扩充的算术运算符**：
   - `-=`：减法赋值运算符
   - `+=`：加法赋值运算符
   - `%`：求余运算符
   - `^`：乘方运算符

4. **扩充的比较运算符**：
   - `>`：大于
   - `<=`：小于等于
   - `>=`：大于等于
   - `<>`：不等于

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
   - **源文件区域**：显示选中的TINY源代码
   - **中间代码区域**：显示生成的中间代码（四元式）
   - **打开文件按钮**：选择要编译的.tiny文件
   - **编译按钮**：生成中间代码

2. 使用步骤：
   - 点击"打开文件"按钮选择一个.tiny文件
   - 源代码会显示在左侧编辑框中
   - 点击"编译生成中间代码"按钮
   - 中间代码会显示在右侧编辑框中

## 项目结构

```
├── src/                  # 源代码目录
│   ├── scanner.h         # 词法分析器头文件
│   ├── scanner.cpp       # 词法分析器实现
│   ├── parser.h          # 语法分析器头文件
│   ├── parser.cpp        # 语法分析器实现
│   ├── codegen.h         # 中间代码生成器头文件
│   ├── codegen.cpp       # 中间代码生成器实现
│   └── main.cpp          # 主程序（WinAPI GUI）
├── test/                 # 测试目录
│   ├── test1.tiny        # 测试文件1
│   └── test2.tiny        # 测试文件2
├── CMakeLists.txt        # CMake配置文件
├── build.py              # Python构建脚本
├── test_compiler.bat     # 测试脚本
└── README.md             # 项目说明文档
```

## 构建与运行

### 依赖项

- CMake 3.10+
- Ninja构建系统
- C++14兼容的编译器（如GCC、Clang或MSVC）
- Python 3.6+（用于构建脚本）
- Qt5或Qt6（用于GUI界面）

### Qt环境配置

由于项目使用Qt创建图形界面，您需要配置Qt开发环境：

#### Windows平台：

1. **下载并安装Qt Creator或Qt SDK**：
   - 访问 https://www.qt.io/download
   - 下载Qt Online Installer
   - 安装时选择Qt 5.15.x或Qt 6.x版本
   - 选择MinGW或MSVC编译器组件

2. **设置环境变量**：
   - 将Qt的bin目录添加到PATH环境变量
   - 例如：`C:\Qt\5.15.2\mingw81_64\bin` 或 `C:\Qt\6.5.0\mingw_64\bin`

3. **验证安装**：
   ```bash
   qmake --version
   ```

#### Linux平台：

```bash
# Ubuntu/Debian
sudo apt-get install qt5-default qtcreator

# 或安装Qt6
sudo apt-get install qt6-base-dev qt6-tools-dev
```

### 使用Python脚本构建

```bash
# 构建项目（Debug模式）
python build.py

# 构建项目（Release模式）
python build.py --build-type Release

# 构建并运行测试
python build.py --run

# 构建并运行特定测试文件
python build.py --test-file test/test1.tiny

# 构建但跳过测试
python build.py --skip-tests
```

### 手动构建

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake -G Ninja ..

# 构建项目
ninja

# 运行测试
ctest

# 运行GUI程序
./bin/tiny_gen
```

## 使用方法

### GUI界面使用

1. 运行程序后会打开图形界面窗口
2. 点击"打开文件"按钮选择TINY源文件（.tiny扩展名）
3. 源代码会显示在中间的文本框中
4. 点击"编译生成中间代码"按钮进行编译
5. 中间代码结果会显示在下方的文本框中

### 命令行使用

```bash
# 编译并生成TINY源文件的中间代码
tiny_gen <source_file>

# 例如
tiny_gen test1.tiny
```

## 中间代码格式

中间代码采用四元组形式表示，格式为：

```
(操作码, 参数1, 参数2, 结果)
```

例如：

```
(ADD, a, b, t0)     # t0 = a + b
(ASSIGN, t0, , c)   # c = t0
(JZ, cond, , L1)    # if cond == 0 goto L1
```

## 示例

### 输入（TINY源代码）

```
x := 10;
y := 5;
if x > y then
    write x
else
    write y
end
```

### 输出（中间代码）

```
0: (GT, 10, 5, t0)
1: (JZ, t0, , L0)
2: (WRITE, 10, , )
3: (JMP, , , L1)
4: (LABEL, , , L0)
5: (WRITE, 5, , )
6: (LABEL, , , L1)
7: (HALT, , , )
```