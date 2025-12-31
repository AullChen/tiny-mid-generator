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

## 项目结构

```
├── src/                  # 源代码目录
│   ├── scanner.h         # 词法分析器头文件
│   ├── scanner.cpp       # 词法分析器实现
│   ├── parser.h          # 语法分析器头文件
│   ├── parser.cpp        # 语法分析器实现
│   ├── codegen.h         # 中间代码生成器头文件
│   ├── codegen.cpp       # 中间代码生成器实现
│   └── main.cpp          # 主程序
├── test/                 # 测试目录
│   ├── test1.tiny        # 测试文件1
│   └── test2.tiny        # 测试文件2
├── CMakeLists.txt        # CMake配置文件
├── build.py              # Python构建脚本
└── README.md             # 项目说明文档
```

## 构建与运行

### 依赖项

- CMake 3.10+
- Ninja构建系统
- C++14兼容的编译器（如GCC、Clang或MSVC）
- Python 3.6+（用于构建脚本）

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

# 运行程序
./bin/tiny_gen ../test/test1.tiny
```

## 使用方法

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