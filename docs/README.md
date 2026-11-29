# AIM 2627 C++ OOP Coursework 02 - 技术文档

## 1. 本地构建与测试
从仓库根目录出发，依次执行：
```bash
cmake -S . -B build
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
