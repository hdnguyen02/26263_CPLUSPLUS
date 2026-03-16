# Phase 6: Nang Cao & Thuc Chien (4-6 tuan)

## Muc Tieu
- Su dung templates de viet code tong quat
- Hieu concurrency co ban trong C++
- Nam vung cac design patterns quan trong
- Xay dung du an thuc te hoan chinh

---

## Tuan 29: Templates

### Kien Thuc
- [ ] Function templates: `template<typename T>`
- [ ] Class templates
- [ ] Template specialization: full va partial
- [ ] Non-type template parameters
- [ ] Variadic templates (C++11): `template<typename... Args>`
- [ ] Template metaprogramming co ban
- [ ] Concepts (C++20 - gioi thieu)

### Vi Du
```cpp
// Function template
template<typename T>
T max(T a, T b) { return a > b ? a : b; }

// Su dung: compiler tu suy dien kieu
cout << max(3, 5);           // int
cout << max(3.14, 2.72);     // double
cout << max(string("b"), string("a"));  // string

// Class template
template<typename T, size_t N>
class FixedQueue {
    array<T, N> data;
    size_t front = 0, back = 0, count = 0;
public:
    bool push(T val) {
        if (count == N) return false;
        data[back] = val;
        back = (back + 1) % N;
        ++count;
        return true;
    }
    // ...
};

// Variadic template
template<typename T>
T sum(T val) { return val; }

template<typename T, typename... Args>
T sum(T first, Args... rest) {
    return first + sum(rest...);
}

cout << sum(1, 2, 3, 4, 5);  // 15
```

### Template Specialization
```cpp
// Primary template
template<typename T>
struct TypeName { static string get() { return "unknown"; } };

// Full specialization
template<>
struct TypeName<int> { static string get() { return "int"; } };

template<>
struct TypeName<double> { static string get() { return "double"; } };
```

### Bai Tap
1. Implement `Pair<T1, T2>` giong `std::pair`
2. Implement `Stack<T>` template
3. Viet ham `print_all` voi variadic template

---

## Tuan 30: Exception Handling

### Kien Thuc
- [ ] `try`, `catch`, `throw`
- [ ] Exception hierarchy trong STL: `std::exception`
- [ ] Viet custom exception class
- [ ] `noexcept` specifier
- [ ] Exception safety levels: no-throw, strong, basic
- [ ] RAII dam bao exception safety
- [ ] Khi nao NEN va KHONG NEN dung exception

### Vi Du
```cpp
// Custom exception hierarchy
class AppException : public runtime_error {
public:
    explicit AppException(const string& msg) : runtime_error(msg) {}
};

class ValidationError : public AppException {
    string field;
public:
    ValidationError(const string& f, const string& msg)
        : AppException("Validation failed for " + f + ": " + msg)
        , field(f) {}
    const string& getField() const { return field; }
};

// Su dung
void validateAge(int age) {
    if (age < 0 || age > 150)
        throw ValidationError("age", "must be between 0 and 150");
}

try {
    validateAge(-5);
} catch (const ValidationError& e) {
    cout << "Field: " << e.getField() << endl;
    cout << "Error: " << e.what() << endl;
} catch (const AppException& e) {
    cout << "App error: " << e.what() << endl;
} catch (...) {
    cout << "Unknown error" << endl;
}
```

### Bai Tap
1. Viet exception hierarchy cho ung dung CRUD
2. Viet ham doc file: ket hop exception handling va RAII
3. Phan tich: ham nao nen `noexcept`?

---

## Tuan 31: Concurrency Co Ban

### Kien Thuc
- [ ] `std::thread`: tao va join
- [ ] Data race la gi? Tai sao nguy hiem?
- [ ] `std::mutex` va `std::lock_guard`
- [ ] `std::atomic<T>`: don gian hon mutex cho bien don
- [ ] `std::async` va `std::future`
- [ ] `std::condition_variable`
- [ ] Thread pool don gian

### Vi Du
```cpp
#include <thread>
#include <mutex>
#include <atomic>

// Van de: data race
int counter = 0;
void increment() {
    for (int i = 0; i < 100000; i++)
        counter++;  // RACE CONDITION!
}

// Fix 1: Mutex
mutex mtx;
void safeIncrement() {
    for (int i = 0; i < 100000; i++) {
        lock_guard<mutex> lock(mtx);
        counter++;
    }
}

// Fix 2: Atomic (don gian hon, nhanh hon cho truong hop nay)
atomic<int> atomicCounter{0};
void atomicIncrement() {
    for (int i = 0; i < 100000; i++)
        atomicCounter++;  // Thread-safe!
}

// std::async: chay task bat dong bo
auto future = async(launch::async, []() {
    // Chay trong thread rieng
    this_thread::sleep_for(chrono::seconds(1));
    return 42;
});

cout << "Doing other work..." << endl;
int result = future.get();  // Cho ket qua
cout << "Result: " << result << endl;
```

### Bai Tap
1. Tinh pi bang Monte Carlo method voi nhieu thread
2. Producer-consumer voi condition_variable
3. Implement thread-safe queue

---

## Tuan 32: Design Patterns Trong C++

### Kien Thuc

**Creational Patterns:**
- [ ] Singleton (voi thread safety)
- [ ] Factory Method & Abstract Factory
- [ ] Builder pattern

**Structural Patterns:**
- [ ] Adapter
- [ ] Decorator
- [ ] Composite

**Behavioral Patterns:**
- [ ] Observer / Event system
- [ ] Strategy
- [ ] Command

### Vi Du - Observer Pattern
```cpp
// Interface
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const string& event, int value) = 0;
};

class Subject {
    vector<weak_ptr<Observer>> observers;  // weak_ptr tranh cycle
public:
    void subscribe(shared_ptr<Observer> obs) {
        observers.push_back(obs);
    }

    void notify(const string& event, int value) {
        // Xoa cac observer da bi xoa (expired weak_ptr)
        observers.erase(
            remove_if(observers.begin(), observers.end(),
                [](const weak_ptr<Observer>& o) { return o.expired(); }),
            observers.end());

        for (auto& obs : observers) {
            if (auto sp = obs.lock()) sp->update(event, value);
        }
    }
};

// Vi du su dung
class StockDisplay : public Observer {
    string name;
public:
    StockDisplay(string n) : name(n) {}
    void update(const string& stock, int price) override {
        cout << name << ": " << stock << " = " << price << endl;
    }
};
```

### Vi Du - Strategy Pattern
```cpp
class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(vector<int>& data) = 0;
};

class QuickSort : public SortStrategy {
public:
    void sort(vector<int>& data) override { /* quicksort */ }
};

class MergeSort : public SortStrategy {
public:
    void sort(vector<int>& data) override { /* mergesort */ }
};

class Sorter {
    unique_ptr<SortStrategy> strategy;
public:
    Sorter(unique_ptr<SortStrategy> s) : strategy(move(s)) {}
    void setStrategy(unique_ptr<SortStrategy> s) { strategy = move(s); }
    void sort(vector<int>& data) { strategy->sort(data); }
};
```

### Bai Tap
1. Implement Singleton thread-safe (dung call_once)
2. Text editor dung Command pattern (undo/redo)
3. Plugin system dung Abstract Factory

---

## Tuan 33-34: Du An Cuoi Khoa

### Du An: He Thong Quan Ly Thu Vien

**Yeu Cau Chuc Nang:**
- Quan ly sach (them, xoa, tim kiem, cap nhat)
- Quan ly thanh vien (dang ky, sua thong tin)
- Quan ly muon tra (muon sach, tra sach, gia han)
- Bao cao: sach pho bien nhat, thanh vien muon nhieu nhat
- Luu tru du lieu vao file (binary va text)
- GUI don gian (optional: dung ncurses hoac Qt)

**Yeu Cau Ky Thuat:**
- [ ] OOP ro rang: co it nhat 8 class
- [ ] Su dung STL container phu hop
- [ ] Smart pointers - khong dung raw `new`/`delete`
- [ ] Exception handling cho tat ca loi
- [ ] Template cho it nhat 1 component
- [ ] Multi-threading cho bat dong bo (luu file, bao cao)
- [ ] Unit tests (dung Catch2 hoac GoogleTest)
- [ ] Khong co memory leak (Valgrind clean)
- [ ] README voi huong dan build va su dung

**Lich Timeline (2 tuan):**
```
Ngay 1-2: Thiet ke class diagram, UML
Ngay 3-4: Implement core classes + unit tests
Ngay 5-6: Implement business logic
Ngay 7-8: File I/O, exception handling
Ngay 9-10: Threading, optimization
Ngay 11-12: Integration testing, bug fix
Ngay 13: Documentation, code review
Ngay 14: Presentation & demo
```

---

## Kiem Tra Tong Ket

### Tieu Chi Danh Gia

| Hang Muc | Diem |
|----------|------|
| Correctness: code chay dung | 30% |
| Code quality: clean, readable | 20% |
| OOP design: encapsulation, polymorphism | 20% |
| Memory safety: no leak, no UB | 15% |
| Testing: unit tests, coverage | 10% |
| Documentation: README, comments | 5% |

### Checklist Truoc Nop
- [ ] `valgrind --leak-check=full` bao cao clean
- [ ] `-fsanitize=address,undefined` khong bao cao loi
- [ ] Tat ca unit tests pass
- [ ] Code duoc review boi it nhat 1 nguoi khac
- [ ] README co huong dan build ro rang
