# Tai Lieu Tham Khao

## Sach

### Co Ban - Bat Dau
| Ten Sach | Tac Gia | Ghi Chu |
|----------|---------|---------|
| C++ Primer (5th Ed) | Lippman et al. | Toan dien, tot cho nguoi moi |
| Programming: Principles and Practice Using C++ | Stroustrup | Cua cha de C++, kha dai |

### Trung Cap
| Ten Sach | Tac Gia | Ghi Chu |
|----------|---------|---------|
| Effective C++ (3rd Ed) | Scott Meyers | 55 cach viet C++ tot hon |
| More Effective C++ | Scott Meyers | Tiep theo Effective C++ |
| Effective Modern C++ | Scott Meyers | C++11/14 best practices |
| Effective STL | Scott Meyers | 50 cach dung STL tot hon |

### Nang Cao
| Ten Sach | Tac Gia | Ghi Chu |
|----------|---------|---------|
| The C++ Programming Language (4th Ed) | Stroustrup | Sach goc, rat day |
| C++ Templates (2nd Ed) | Vandevoorde et al. | Chuyen sau ve templates |
| C++ Concurrency in Action (2nd Ed) | Anthony Williams | Multi-threading chuyen sau |
| Large-Scale C++ Software Design | John Lakos | Thiet ke he thong lon |

---

## Online Resources

### Hoc Tap
- **cppreference.com** - Tai lieu chuan thuc, tra cuu hang ngay
- **learncpp.com** - Tutorial online rat tot, mien phi
- **isocpp.org** - Trang chinh thuc C++, news, guidelines

### Thuc Hanh
- **LeetCode.com** - Bai tap thuat toan
- **HackerRank C++** - Bai tap co ban den nang cao
- **Codeforces** - Competitive programming

### Video
- **The Cherno (YouTube)** - C++ series rat pho bien
- **CppCon (YouTube)** - Conference talks, level cao
- **Jason Turner (YouTube)** - C++ best practices

---

## Cong Cu

### IDE / Editor
| Cong Cu | Platform | Ghi Chu |
|---------|----------|---------|
| CLion | Win/Mac/Linux | Toi uu cho C++, mien phi cho SV |
| VS Code + C++ extension | Tat ca | Nhe, mien phi |
| Visual Studio 2022 | Windows | Manh cho Windows dev |
| Xcode | macOS | Co san tren Mac |

### Compiler
```bash
# GCC (Linux/Mac)
g++ -std=c++17 -Wall -Wextra -g main.cpp -o main

# Clang (thay the)
clang++ -std=c++17 -Wall -Wextra main.cpp -o main

# Flag quan trong
-std=c++17        # Dung C++17
-Wall -Wextra     # Bat canh bao
-g                # Debug info
-O2               # Toi uu hoa (production)
-fsanitize=address,undefined  # Phat hien loi runtime
```

### Debug & Profiling
| Cong Cu | Muc Dich |
|---------|----------|
| GDB | Debugger |
| LLDB | Debugger (Mac/Clang) |
| Valgrind | Memory leak detector (Linux) |
| AddressSanitizer | Memory error detector |
| gprof / perf | Profiling |

### Testing
| Framework | Ghi Chu |
|-----------|---------|
| Google Test (gtest) | Pho bien nhat |
| Catch2 | Don gian, header-only |
| doctest | Nhe nhat, header-only |

### Build System
| Cong Cu | Ghi Chu |
|---------|---------|
| CMake | Tieu chuan de facto |
| Make | Co dien, van dung |
| Ninja | Nhanh hon Make |

---

## Setup Moi Truong Khuyen Nghi

### Linux/Mac
```bash
# Cai dat GCC
sudo apt install g++ cmake gdb valgrind   # Ubuntu/Debian
brew install gcc cmake                     # macOS

# Cai dat Google Test
sudo apt install libgtest-dev

# VS Code extensions
# C/C++ (Microsoft)
# CMake Tools
# C++ TestMate (cho testing)
```

### CMakeLists.txt Mau
```cmake
cmake_minimum_required(VERSION 3.15)
project(MyProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compile options
add_compile_options(-Wall -Wextra -Wpedantic)

# Executable
add_executable(main main.cpp)

# Neu dung Google Test
find_package(GTest REQUIRED)
add_executable(tests test_main.cpp)
target_link_libraries(tests GTest::gtest_main)
```

---

## C++ Community

- **Stack Overflow** - Tag [c++] cho cau hoi cu the
- **Reddit r/cpp** - Tin tuc, thao luan
- **Reddit r/cpp_questions** - Hoi dap
- **C++ Discord** - Chat truc tiep
- **CppCon** - Conference hang nam, video mien phi tren YouTube

---

## Ghi Chu Cho Gia Su

### Cac Loi Sinh Vien Hay Mac Phai
1. Quen `virtual` destructor -> memory leak khi da hinh
2. Dung `==` de so sanh string kieu C (`char*`)
3. Tran so khi tinh toan khong kiem tra
4. Quen goi `delete` hoac `delete[]`
5. Return dia chi bien local
6. Khong khoi tao bien truoc khi dung
7. Lam dung global variable

### Dieu Nen NHAC DI NHAC LAI
- "Dung smart pointer, quen raw new/delete di"
- "Khi ke thua, constructor/destructor phai la virtual"
- "prefer composition over inheritance"
- "Moi function chi lam 1 viec"
- "Dat ten bien/ham co y nghia, khong dung a, b, x, y"
