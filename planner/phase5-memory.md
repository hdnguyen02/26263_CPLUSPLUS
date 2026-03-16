# Phase 5: Quan Ly Bo Nho (3-4 tuan)

## Muc Tieu
- Hieu mo hinh bo nho cua C++
- Tranh memory leak, dangling pointer, buffer overflow
- Ap dung RAII va smart pointers thanh thao

---

## Tuan 25: Mo Hinh Bo Nho C++

### Kien Thuc
- [ ] Stack vs Heap: su khac biet co ban
- [ ] Lifetime cua bien: local, static, dynamic
- [ ] `new` / `delete` va `new[]` / `delete[]`
- [ ] Memory layout: code, data, bss, heap, stack
- [ ] Stack overflow: de quy sau, mang lon tren stack
- [ ] Heap fragmentation

### Mo Hinh Bo Nho
```
High address
+------------------+
|      Stack       |  <- local vars, function calls, grows DOWN
|        |         |
|        v         |
|                  |
|        ^         |
|        |         |
|      Heap        |  <- dynamic allocation, grows UP
+------------------+
|    BSS (zero)    |  <- uninitialized globals
+------------------+
|    Data          |  <- initialized globals, static
+------------------+
|    Code (text)   |  <- executable instructions
+------------------+
Low address
```

### Vi Du
```cpp
void memoryDemo() {
    int stackVar = 42;                  // Stack: tu dong giai phong
    int* heapVar = new int(42);         // Heap: PHAI giai phong thu cong

    int* arr = new int[100];            // Heap array
    delete[] arr;                       // Dung delete[], KHONG dung delete

    delete heapVar;
    heapVar = nullptr;                  // Tranh dangling pointer
}
// stackVar tu dong xoa khi ra khoi scope
```

### Cac Loi Pho Bien
```cpp
// 1. Memory leak
void leak() {
    int* p = new int(5);
    // Quen delete p; -> leak!
}

// 2. Double free
void doubleFree() {
    int* p = new int(5);
    delete p;
    delete p;  // UNDEFINED BEHAVIOR
}

// 3. Dangling pointer
int* dangling() {
    int local = 5;
    return &local;  // WRONG: tra ve dia chi bien local!
}

// 4. Buffer overflow
void overflow() {
    int arr[5];
    arr[10] = 42;  // UNDEFINED BEHAVIOR
}
```

### Bai Tap
1. Dung Valgrind de phat hien memory leak trong code cu
2. Phan tich: cai gi nam tren stack, cai gi nam tren heap trong mot chuong trinh phuc tap
3. Viet chuong trinh co intentional leak, sau do fix voi smart pointer

---

## Tuan 26: RAII (Resource Acquisition Is Initialization)

### Kien Thuc
- [ ] RAII la gi? Tai sao day la idiom quan trong nhat cua C++
- [ ] Constructor cap phat, destructor giai phong
- [ ] Exception safety voi RAII
- [ ] Lock guard: `lock_guard`, `unique_lock`
- [ ] File handle wrapper
- [ ] Custom RAII wrappers

### Vi Du RAII
```cpp
// KHONG DUNG RAII - nguy hiem khi co exception
void badCode() {
    FILE* f = fopen("data.txt", "r");
    processFile(f);     // Neu ham nay throw -> leak!
    fclose(f);
}

// DUNG RAII - an toan
class FileGuard {
    FILE* file;
public:
    FileGuard(const char* name, const char* mode)
        : file(fopen(name, mode)) {
        if (!file) throw runtime_error("Cannot open file");
    }
    ~FileGuard() { if (file) fclose(file); }

    FILE* get() { return file; }

    // Non-copyable
    FileGuard(const FileGuard&) = delete;
    FileGuard& operator=(const FileGuard&) = delete;
};

void goodCode() {
    FileGuard f("data.txt", "r");
    processFile(f.get());
    // f.~FileGuard() goi tu dong du co exception hay khong
}
```

### Bai Tap
1. Viet `MutexGuard` RAII wrapper cho pthread_mutex
2. Viet `Timer` RAII - do thoi gian chay cua code block
3. Viet `DBConnection` RAII wrapper

---

## Tuan 27: Con Tro Nang Cao & Cac Van De

### Kien Thuc
- [ ] Con tro `const`: `const int*` vs `int* const` vs `const int* const`
- [ ] Con tro ham: khai bao, goi, mang con tro ham
- [ ] `std::function` vs function pointer
- [ ] Pointer arithmetic - nguy hiem va han che
- [ ] `void*` va tai sao tranh dung
- [ ] `reinterpret_cast` - khi nao dung, khi nao tranh
- [ ] Memory alignment

### Vi Du Con Tro Const
```cpp
int x = 5, y = 10;

const int* p1 = &x;    // Con tro toi const int: KHONG doi *p1, CO doi p1
int* const p2 = &x;    // Const con tro toi int: CO doi *p2, KHONG doi p2
const int* const p3 = &x;  // Ca hai deu const

*p1 = 10;  // ERROR
p1 = &y;   // OK

*p2 = 10;  // OK
p2 = &y;   // ERROR

// Con tro ham
int add(int a, int b) { return a + b; }
int (*funcPtr)(int, int) = add;   // Cu phap kho nho
auto func = add;                  // De hon voi auto
```

### Bai Tap
1. Viet function dispatcher dung mang con tro ham (nhu jump table)
2. Phan tich: dau hieu `const` can o dau trong cac khai bao

---

## Tuan 28: Debugging & Tools

### Kien Thuc
- [ ] GDB: breakpoint, step, inspect variables
- [ ] Valgrind: phat hien memory leak va invalid access
- [ ] AddressSanitizer (ASan): -fsanitize=address
- [ ] UndefinedBehaviorSanitizer (UBSan): -fsanitize=undefined
- [ ] Profiling voi gprof / perf
- [ ] Core dump analysis

### Cach Dung Tools
```bash
# Bien dich voi debug info
g++ -g -O0 main.cpp -o main

# Chay voi Valgrind
valgrind --leak-check=full --show-leak-kinds=all ./main

# Bien dich voi AddressSanitizer
g++ -fsanitize=address -g main.cpp -o main
./main

# Bien dich voi UBSan
g++ -fsanitize=undefined -g main.cpp -o main
./main

# GDB co ban
gdb ./main
(gdb) break main      # breakpoint
(gdb) run             # chay
(gdb) next            # next line
(gdb) print x         # in gia tri bien
(gdb) backtrace       # call stack
```

### Bai Tap
1. Debug chuong trinh co nhieu loi dung GDB
2. Phat hien va fix tat ca van de trong chuong trinh mau dung Valgrind + ASan
3. Profile chuong trinh, tim bottleneck va toi uu

---

## Kiem Tra Phase 5

### Bai Kiem Tra: Memory-Safe Container

Implement `SafeArray<T>` voi:
- Dynamic sizing
- Bounds checking (throw exception khi out of range)
- RAII (tu dong giai phong bo nho)
- Copy semantics va Move semantics dung
- Iterator support (de dung voi range-based for)
- Khong co memory leak (kiem tra Valgrind)

```cpp
SafeArray<int> arr(10);
arr[0] = 42;
arr[15] = 1;    // nen throw out_of_range

SafeArray<int> copy = arr;    // deep copy
SafeArray<int> moved = move(arr);  // move, arr giong rong
```
