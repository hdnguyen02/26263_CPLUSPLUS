# Phase 2: OOP & Thiet Ke (4-6 tuan)

## Muc Tieu
- Hieu va ap dung 4 tinh chat OOP
- Thiet ke class ro rang, co trach nhiem don
- Nam vung ke thua va da hinh trong C++

---

## Tuan 7: Class & Object Co Ban

### Kien Thuc
- [ ] Class vs struct (khac biet chinh: access default)
- [ ] Thanh vien du lieu (attributes) va phuong thuc (methods)
- [ ] Access specifiers: `public`, `private`, `protected`
- [ ] Constructor: default, tham so, copy constructor
- [ ] Destructor: khi nao can, khi nao khong can
- [ ] `this` pointer
- [ ] Encapsulation: getter/setter

### Vi Du
```cpp
class BankAccount {
private:
    string owner;
    double balance;

public:
    // Constructor
    BankAccount(string name, double initial = 0.0)
        : owner(name), balance(initial) {}

    // Methods
    void deposit(double amount) {
        if (amount > 0) balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    double getBalance() const { return balance; }
    string getOwner() const { return owner; }
};
```

### Bai Tap
1. Class `Rectangle`: chieu dai, chieu rong, tinh dien tich, chu vi
2. Class `Student`: ten, mssv, diem cac mon, tinh DTB, xep loai
3. Class `Stack` don gian dung mang

---

## Tuan 8: Constructor Nang Cao & Operator Overloading

### Kien Thuc
- [ ] Member initializer list (tai sao tot hon gan trong than)
- [ ] Copy constructor va move constructor (gioi thieu)
- [ ] `const` methods
- [ ] Static members va static methods
- [ ] Operator overloading: `+`, `-`, `==`, `<<`, `>>`
- [ ] Rule of Three/Five (gioi thieu khai niem)

### Vi Du Operator Overloading
```cpp
class Vector2D {
public:
    double x, y;
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}

    // Overload +
    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }

    // Overload ==
    bool operator==(const Vector2D& other) const {
        return x == other.x && y == other.y;
    }

    // Overload << cho cout
    friend ostream& operator<<(ostream& os, const Vector2D& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }
};
```

### Bai Tap
1. Class `Fraction` (phan so): overload `+`, `-`, `*`, `/`, `==`, `<<`
2. Class `Matrix2x2`: overload nhan ma tran
3. Class `String` don gian (khong dung std::string)

---

## Tuan 9: Ke Thua (Inheritance)

### Kien Thuc
- [ ] Ke thua don (`class B : public A`)
- [ ] `public`, `protected`, `private` inheritance (khac nhau gi?)
- [ ] Goi constructor lop cha: `: Base(args)`
- [ ] Override phuong thuc cha
- [ ] `protected` vs `private` trong ke thua
- [ ] Ke thua nhieu lop (multiple inheritance) - van de diamond
- [ ] `virtual` destructor - tai sao BAT BUOC?

### Vi Du
```cpp
class Shape {
protected:
    string color;
public:
    Shape(string c) : color(c) {}
    virtual ~Shape() {}  // QUAN TRONG: virtual destructor

    string getColor() const { return color; }
    virtual double area() const = 0;  // pure virtual
};

class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r, string c = "red") : Shape(c), radius(r) {}
    double area() const override { return 3.14159 * radius * radius; }
};

class Rectangle : public Shape {
private:
    double width, height;
public:
    Rectangle(double w, double h, string c = "blue")
        : Shape(c), width(w), height(h) {}
    double area() const override { return width * height; }
};
```

### Bai Tap
1. He thong dong vat: `Animal` -> `Dog`, `Cat`, `Bird`
2. He thong nhan vien: `Employee` -> `Manager`, `Engineer`, `Intern`
3. He thong hinh hoc: `Shape` -> `Circle`, `Rectangle`, `Triangle`

---

## Tuan 10: Da Hinh (Polymorphism)

### Kien Thuc
- [ ] Da hinh tinh (compile-time): function overloading, templates
- [ ] Da hinh dong (runtime): virtual functions
- [ ] `virtual`, `override`, `final`
- [ ] Abstract class va pure virtual functions (`= 0`)
- [ ] Interface trong C++ (pure abstract class)
- [ ] vtable va vptr (hieu o muc khai niem)
- [ ] Dynamic cast: `dynamic_cast<>`

### Vi Du Da Hinh Dong
```cpp
// Dung pointer/reference den lop co so de dat da hinh
vector<Shape*> shapes;
shapes.push_back(new Circle(5.0));
shapes.push_back(new Rectangle(3.0, 4.0));

for (Shape* s : shapes) {
    cout << "Area: " << s->area() << endl;  // goi dung ham cua lop con
    delete s;
}

// Hoac dung smart pointer (phan sau)
vector<unique_ptr<Shape>> smartShapes;
```

### Van De Thuong Gap
```cpp
// WRONG: khong co virtual destructor -> memory leak
class Base { ~Base() {} };
class Derived : public Base { ~Derived() { /* don dep */ } };

Base* obj = new Derived();
delete obj;  // Chi goi ~Base(), khong goi ~Derived()!

// CORRECT:
class Base { virtual ~Base() {} };
```

### Bai Tap
1. He thong thanh toan: interface `IPayment` -> `CashPayment`, `CardPayment`, `MomoPayment`
2. He thong log: interface `ILogger` -> `ConsoleLogger`, `FileLogger`
3. Game don gian: cac loai Enemy khac nhau voi `attack()` rieng

---

## Tuan 11: Thiet Ke OOP Tot

### Kien Thuc
- [ ] SOLID principles (gioi thieu ngan gon)
  - S: Single Responsibility
  - O: Open/Closed
  - L: Liskov Substitution
  - I: Interface Segregation
  - D: Dependency Inversion
- [ ] Composition vs Inheritance (khi nao dung cai nao)
- [ ] "Prefer composition over inheritance"
- [ ] Phan tich UML don gian (class diagram)

### Composition vs Inheritance
```cpp
// WRONG: dung ke thua khi khong phu hop
class Car : public Engine { ... };  // Car IS-A Engine? Sai!

// CORRECT: dung composition (Car HAS-A Engine)
class Car {
private:
    Engine engine;    // composition
    Wheels wheels;
public:
    void start() { engine.start(); }
};
```

### Bai Tap
1. Thiet ke he thong thu vien: `Book`, `Member`, `Library`, `Loan`
2. Refactor code vi pham SRP thanh nhieu class nho hon
3. Ve class diagram cho he thong quan ly sinh vien

---

## Tuan 12: Kiem Tra Phase 2

### Du An: He Thong Quan Ly Cua Hang

Thiet ke va implement he thong:
- `Product` (id, ten, gia, so luong)
- `Category` (ten, danh sach san pham)
- `Cart` (gio hang, tinh tien)
- `Order` (don hang, trang thai)
- `IDiscount` interface -> `PercentDiscount`, `FixedDiscount`
- `Customer` (thong tin, lich su don hang)

**Yeu Cau:**
- [ ] Ap dung day du encapsulation
- [ ] Co it nhat 1 abstract class/interface
- [ ] Dung da hinh cho tinh tien giam gia
- [ ] Khong co memory leak (kiem tra bang Valgrind)
- [ ] Viet test don gian cho tung class
