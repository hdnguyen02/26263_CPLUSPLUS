# Phase 3: C++ Hien Dai - C++11/14/17 (4-6 tuan)

## Muc Tieu
- Su dung duoc cac tinh nang hien dai cua C++11/14/17
- Viet code ngan gon, an toan va hieu qua hon
- Hieu va ap dung move semantics, smart pointers

---

## Tuan 13: Type Inference & Range-Based For

### Kien Thuc
- [ ] `auto` - suy dien kieu tu dong
- [ ] `decltype` - lay kieu cua bieu thuc
- [ ] Range-based for loop
- [ ] Uniform initialization `{}`
- [ ] `nullptr` thay the `NULL`
- [ ] `override` va `final` keyword

### Vi Du
```cpp
// auto - compiler tu suy dien kieu
auto x = 42;              // int
auto pi = 3.14;           // double
auto name = string("AI"); // string

// decltype
auto a = 5;
decltype(a) b = 10;   // b cung la int

// Range-based for
vector<string> names = {"An", "Binh", "Cuong"};
for (const auto& name : names) {
    cout << name << endl;
}

// Uniform initialization - nhat quan hon
int arr[] = {1, 2, 3};
vector<int> v = {4, 5, 6};
map<string, int> m = {{"a", 1}, {"b", 2}};

// nullptr thay NULL
int* ptr = nullptr;    // DUNG
int* p2 = NULL;        // TRANH DUNG
```

### Bai Tap
1. Refactor code Phase 1/2 de dung `auto` va range-based for
2. Viet ham template dung `decltype` de tra ve ket qua phep cong

---

## Tuan 14: Lambda & Functional Programming

### Kien Thuc
- [ ] Cu phap lambda: `[capture](params) -> return { body }`
- [ ] Capture list: `[=]`, `[&]`, `[x]`, `[&x]`, `[this]`
- [ ] Lambda va STL algorithms (`sort`, `find_if`, `for_each`)
- [ ] `std::function<>` - luu tru callable
- [ ] `std::bind` (biet ton tai, thich dung lambda hon)

### Vi Du
```cpp
// Lambda co ban
auto add = [](int a, int b) { return a + b; };
cout << add(3, 4);  // 7

// Capture bien ngoai
int multiplier = 3;
auto triple = [multiplier](int x) { return x * multiplier; };

// Lambda voi STL
vector<int> nums = {5, 2, 8, 1, 9, 3};

// Sort giam dan
sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });

// Tim phan tu toa dieu kien
auto it = find_if(nums.begin(), nums.end(), [](int x) { return x > 5; });

// Loc theo dieu kien
vector<int> evens;
copy_if(nums.begin(), nums.end(), back_inserter(evens),
    [](int x) { return x % 2 == 0; });

// std::function
function<int(int, int)> operation = add;
operation = [](int a, int b) { return a * b; };  // thay the duoc
```

### Bai Tap
1. Sap xep danh sach sinh vien theo nhieu tieu chi (ten, diem, tuoi) dung lambda
2. Viet ham `filter`, `map`, `reduce` chung dung `std::function`
3. Calculator don gian dung map<string, function<>> cho cac phep tinh

---

## Tuan 15: Move Semantics & Rvalue References

### Kien Thuc
- [ ] Lvalue vs rvalue (khai niem co ban)
- [ ] Rvalue reference: `T&&`
- [ ] Move constructor va move assignment
- [ ] `std::move()` - ep chuyen sang rvalue
- [ ] `std::forward()` - perfect forwarding
- [ ] Rule of Five
- [ ] Copy elision va RVO (Return Value Optimization)

### Vi Du
```cpp
class Buffer {
    int* data;
    size_t size;
public:
    // Copy constructor - sao chep du lieu
    Buffer(const Buffer& other) : size(other.size) {
        data = new int[size];
        copy(other.data, other.data + size, data);
    }

    // Move constructor - "an cap" tai nguyen, NHANH HON
    Buffer(Buffer&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr;  // de lai trang thai hop le
        other.size = 0;
    }

    ~Buffer() { delete[] data; }
};

// Su dung std::move
Buffer a(1000);
Buffer b = std::move(a);  // move, khong copy - O(1) thay vi O(n)
```

### Bai Tap
1. Implement class `DynamicArray` day du Rule of Five
2. Do thoi gian: copy vs move cho vector lon
3. Viet ham tra ve string lon, quan sat RVO

---

## Tuan 16: Smart Pointers

### Kien Thuc
- [ ] Van de voi raw pointer: memory leak, dangling pointer
- [ ] `unique_ptr`: so huu doc quyen, khong copy duoc
- [ ] `shared_ptr`: so huu chia se, reference counting
- [ ] `weak_ptr`: tranh circular reference
- [ ] `make_unique<>` va `make_shared<>` (uu tien dung)
- [ ] Khi nao dung loai nao?

### Huong Dan Chon Smart Pointer
```
Loai so huu              -> unique_ptr  (default, 90% truong hop)
Chia se so huu           -> shared_ptr
Tham chieu yeu           -> weak_ptr (tranh cycle voi shared_ptr)
Tuong tac C API          -> raw pointer (khong so huu)
```

### Vi Du
```cpp
// unique_ptr - so huu doc quyen
auto dog = make_unique<Dog>("Rex");
// Khong the copy:  auto dog2 = dog;  // ERROR
auto dog2 = move(dog);  // Move OK

// shared_ptr - chia se so huu
auto cat = make_shared<Cat>("Mimi");
auto cat2 = cat;          // OK, ref count = 2
// Tu dong xoa khi ref count = 0

// weak_ptr - tranh circular reference
struct Node {
    shared_ptr<Node> next;
    weak_ptr<Node> prev;  // DUNG weak_ptr cho huong nguoc lai
};

// Voi da hinh
vector<unique_ptr<Shape>> shapes;
shapes.push_back(make_unique<Circle>(5.0));
shapes.push_back(make_unique<Rectangle>(3.0, 4.0));

for (const auto& s : shapes) {
    cout << s->area() << endl;
}
// Tu dong xoa khi ra khoi scope
```

### Bai Tap
1. Refactor du an Phase 2 de dung smart pointers thay raw pointers
2. Implement Linked List dung `unique_ptr`
3. Phat hien va fix circular reference voi `weak_ptr`

---

## Tuan 17: Structured Bindings & Optional/Variant

### Kien Thuc
- [ ] Structured bindings (C++17): `auto [a, b] = pair`
- [ ] `std::optional<T>` - gia tri co the khong ton tai
- [ ] `std::variant<T1, T2>` - union an toan
- [ ] `std::any` - kieu bat ky (tranh lam dung)
- [ ] If-with-initializer (C++17)
- [ ] `std::string_view` - tham chieu chuoi khong sao chep

### Vi Du
```cpp
// Structured bindings
map<string, int> scores = {{"An", 90}, {"Binh", 85}};
for (auto& [name, score] : scores) {
    cout << name << ": " << score << endl;
}

auto [min_val, max_val] = minmax({3, 1, 4, 1, 5});

// std::optional
optional<string> findUser(int id) {
    if (id == 1) return "Nguyen Van A";
    return nullopt;  // khong tim thay
}

auto user = findUser(42);
if (user.has_value()) {
    cout << *user;
} else {
    cout << "Not found";
}

// string_view - nhanh hon, khong sao chep
void printName(string_view name) {  // OK voi string va literal
    cout << name;
}
```

### Bai Tap
1. Refactor cac ham tra ve pair/tuple de dung structured bindings
2. Viet ham tim kiem tra ve `optional` thay vi throw exception
3. Parser don gian dung `variant` cho cac kieu token khac nhau

---

## Tuan 18: Kiem Tra Phase 3

### Du An: Text Processing Tool

Viet chuong trinh xu ly van ban dung cac tinh nang hien dai:
- Doc file van ban
- Dem tan suat xuat hien cua tung tu (dung `map`)
- Tim 10 tu pho bien nhat
- Thong ke: so dong, so tu, so ky tu
- Xu ly loi bang `optional` va exception

**Yeu Cau C++ Hien Dai:**
- [ ] Dung `auto` hop ly (khong lam dung)
- [ ] Dung lambda voi STL algorithms
- [ ] Dung `string_view` cho string parameters
- [ ] Dung smart pointers neu co dong cap phat
- [ ] Dung structured bindings khi co the
