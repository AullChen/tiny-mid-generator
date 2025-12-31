#!/usr/bin/env python3

import os
import sys
import subprocess
import platform
import argparse
from pathlib import Path

def check_requirements():
    """检查构建需求"""
    # 检查CMake
    try:
        subprocess.run(['cmake', '--version'], check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        print("✓ CMake已安装")
    except (subprocess.SubprocessError, FileNotFoundError):
        print("✗ 未找到CMake，请安装CMake")
        return False
    
    # 检查Ninja
    try:
        subprocess.run(['ninja', '--version'], check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        print("✓ Ninja已安装")
    except (subprocess.SubprocessError, FileNotFoundError):
        print("✗ 未找到Ninja，请安装Ninja")
        return False
    
    # 检查编译器
    if platform.system() == "Windows":
        try:
            subprocess.run(['cl'], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            print("✓ MSVC编译器已安装")
        except (subprocess.SubprocessError, FileNotFoundError):
            try:
                subprocess.run(['g++', '--version'], check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                print("✓ GCC编译器已安装")
            except (subprocess.SubprocessError, FileNotFoundError):
                print("✗ 未找到支持的编译器，请安装MSVC或GCC")
                return False
    else:  # Linux/Mac
        try:
            subprocess.run(['g++', '--version'], check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            print("✓ GCC编译器已安装")
        except (subprocess.SubprocessError, FileNotFoundError):
            try:
                subprocess.run(['clang++', '--version'], check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                print("✓ Clang编译器已安装")
            except (subprocess.SubprocessError, FileNotFoundError):
                print("✗ 未找到支持的编译器，请安装GCC或Clang")
                return False
    
    return True

def configure(build_dir, build_type):
    """配置项目"""
    print(f"\n配置项目 (构建类型: {build_type})...")
    
    # 创建构建目录
    os.makedirs(build_dir, exist_ok=True)
    
    # 运行CMake配置
    cmd = [
        'cmake',
        '-G', 'Ninja',
        f'-DCMAKE_BUILD_TYPE={build_type}',
        '..'
    ]
    
    try:
        subprocess.run(cmd, cwd=build_dir, check=True)
        print("✓ 项目配置成功")
        return True
    except subprocess.SubprocessError as e:
        print(f"✗ 项目配置失败: {e}")
        return False

def build(build_dir):
    """构建项目"""
    print("\n构建项目...")
    
    # 运行Ninja构建
    cmd = ['ninja']
    
    try:
        subprocess.run(cmd, cwd=build_dir, check=True)
        print("✓ 项目构建成功")
        return True
    except subprocess.SubprocessError as e:
        print(f"✗ 项目构建失败: {e}")
        return False

def run_tests(build_dir):
    """运行测试"""
    print("\n运行测试...")
    
    # 运行CTest
    cmd = ['ctest', '--output-on-failure']
    
    try:
        subprocess.run(cmd, cwd=build_dir, check=True)
        print("✓ 测试通过")
        return True
    except subprocess.SubprocessError as e:
        print(f"✗ 测试失败: {e}")
        return False

def run_program(build_dir, test_file=None):
    """运行程序"""
    print("\n运行程序...")
    
    # 程序路径
    if platform.system() == "Windows":
        program_path = os.path.join(build_dir, "bin", "tiny_gen.exe")
    else:
        program_path = os.path.join(build_dir, "bin", "tiny_gen")
    
    if not os.path.exists(program_path):
        print(f"✗ 程序不存在: {program_path}")
        return False
    
    # 如果指定了测试文件，则运行该文件
    if test_file:
        if not os.path.exists(test_file):
            print(f"✗ 测试文件不存在: {test_file}")
            return False
        
        cmd = [program_path, test_file]
        
        try:
            subprocess.run(cmd, check=True)
            print(f"✓ 成功运行程序，处理文件: {test_file}")
            return True
        except subprocess.SubprocessError as e:
            print(f"✗ 程序运行失败: {e}")
            return False
    else:
        print("未指定测试文件，跳过运行程序")
        return True

def main():
    # 解析命令行参数
    parser = argparse.ArgumentParser(description='TINY扩充语言编译器构建脚本')
    parser.add_argument('--build-type', choices=['Debug', 'Release'], default='Debug', help='构建类型 (Debug 或 Release)')
    parser.add_argument('--skip-tests', action='store_true', help='跳过测试')
    parser.add_argument('--run', action='store_true', help='构建后运行程序')
    parser.add_argument('--test-file', help='指定要运行的测试文件')
    args = parser.parse_args()
    
    # 项目根目录
    root_dir = Path(__file__).parent.absolute()
    
    # 构建目录
    build_dir = os.path.join(root_dir, 'build')
    
    # 检查构建需求
    if not check_requirements():
        sys.exit(1)
    
    # 配置项目
    if not configure(build_dir, args.build_type):
        sys.exit(1)
    
    # 构建项目
    if not build(build_dir):
        sys.exit(1)
    
    # 运行测试
    if not args.skip_tests:
        if not run_tests(build_dir):
            sys.exit(1)
    
    # 运行程序
    if args.run or args.test_file:
        test_file = args.test_file
        if test_file and not os.path.isabs(test_file):
            test_file = os.path.join(root_dir, test_file)
        if not run_program(build_dir, test_file):
            sys.exit(1)
    
    print("\n✓ 所有操作完成")

if __name__ == "__main__":
    main()