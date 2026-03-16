# Phase 1: Nen Tang C++ (4-6 tuan)

## Muc Tieu
- Hieu duoc su khac biet giua C va C++
- Nam vung cu phap co ban cua C++
- Viet duoc chuong trinh don gian co doc/xuat du lieu

---

## Tuan 1: Gioi Thieu & Moi Truong

### Kien Thuc
- [ ] C++ la gi? Lich su va ung dung thuc te
- [ ] So sanh C vs C++ vs Java (khi nao dung C++?)
- [ ] Cai dat moi truong: GCC/Clang, VS Code / CLion / Visual Studio
- [ ] Cau truc mot chuong trinh C++ dau tien
- [ ] Quy trinh bien dich: `.cpp` -> compiler -> executable
- [ ] Namespace `std`, `using namespace std`

### Vi Du Minh Hoa
```cpp
// hello.cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Hello, World!" << endl;
    return 0;
}
```

### Bai Tap
1. Cai dat va chay chuong trinh "Hello World"
2. In ra ten, tuoi, truong hoc cua ban
3. Tinh tong 2 so nhap tu ban phim

---

## Tuan 2: Kieu Du Lieu & Bien

### Kien Thuc
- [ ] Kieu nguyen thuy: `int`, `double`, `float`, `char`, `bool`, `long long`
- [ ] Khai bao va khoi tao bien (`int x = 5;` vs `int x{5};`)
- [ ] Hang so: `const`, `constexpr` (khac nhau gi?)
- [ ] Kieu `string` - KHONG dung `char[]` nhu C
- [ ] Ep kieu: `static_cast<>`, `(int)x`
- [ ] Tran so (overflow) - nguyen nhan va cach tranh

### Luu Y Quan Trong
```cpp
// WRONG: dung char array kieu C
char name[50] = "Nguyen Van A";

// CORRECT: dung std::string
string name = "Nguyen Van A";

// WRONG: ep kieu kieu C
int x = (int)3.14;

// BETTER: ep kieu C++
int x = static_cast<int>(3.14);
```

### Bai Tap
1. Khai bao cac bien voi kieu phu hop: tuoi, diem trung binh, ten, gioi tinh
2. Tim hieu tran so: int max la bao nhieu? Dieu gi xay ra khi cong them 1?
3. Tinh chu vi va dien tich hinh tron

---

## Tuan 3: Toan Tu & Bieu Thuc

### Kien Thuc
- [ ] Toan tu so hoc: `+`, `-`, `*`, `/`, `%`
- [ ] Phan chia nguyen vs phan chia thuc (`5/2` vs `5.0/2`)
- [ ] Toan tu so sanh: `==`, `!=`, `<`, `>`, `<=`, `>=`
- [ ] Toan tu logic: `&&`, `||`, `!`
- [ ] Toan tu bit: `&`, `|`, `^`, `~`, `<<`, `>>`
- [ ] Thu tu uu tien toan tu
- [ ] `++i` vs `i++` (pre vs post increment)

### Bai Tap
1. Viet chuong trinh kiem tra so chan/le
2. Tinh so du phep chia, ung dung thuc te (ket thuc tuan, ket thuc thang)
3. Su dung phep toan bit de swap 2 bien khong dung bien tam

---

## Tuan 4: Cau Truc Dieu Khien

### Kien Thuc
- [ ] `if / else if / else`
- [ ] `switch / case` (khi nao dung switch thay if-else?)
- [ ] Toan tu ba ngoi: `condition ? a : b`
- [ ] Vong lap `for`, `while`, `do-while`
- [ ] Range-based for: `for (auto& x : container)`
- [ ] `break`, `continue`, `goto` (tai sao tranh `goto`)
- [ ] Vong lap long

### Vi Du So Sanh
```cpp
// switch tot hon if-else khi so sanh gia tri ro rang
switch (day) {
    case 1: cout << "Monday"; break;
    case 2: cout << "Tuesday"; break;
    default: cout << "Other";
}

// range-based for - C++ hien dai
vector<int> nums = {1, 2, 3, 4, 5};
for (auto num : nums) {
    cout << num << " ";
}
```

### Bai Tap
1. In bang nhan tu 1 den 10
2. Kiem tra so nguyen to
3. In tam giac Pascal (vong lap long)
4. Tim min/max trong mang nhap tu ban phim

---

## Tuan 5: Ham (Functions)

### Kien Thuc
- [ ] Khai bao, dinh nghia va goi ham
- [ ] Tham so: truyen gia tri vs truyen tham chieu (`&`)
- [ ] Gia tri mac dinh cua tham so
- [ ] Ham overloading (cung ten, khac tham so)
- [ ] Ham `inline`
- [ ] Pham vi bien (scope): local, global
- [ ] De quy (recursion) va stack overflow

### Vi Du Quan Trong
```cpp
// truyen gia tri - khong thay doi bien goc
void doubleVal(int x) { x *= 2; }     // khong co tac dung

// truyen tham chieu - thay doi bien goc
void doubleRef(int& x) { x *= 2; }    // thay doi bien goc

// default parameter
void greet(string name, string prefix = "Hello") {
    cout << prefix << ", " << name << endl;
}
```

### Bai Tap
1. Viet ham tinh giai thua (de quy va vong lap)
2. Viet ham swap dung tham chieu
3. Viet ham kiem tra palindrome
4. Overload ham tinh dien tich: hinh vuong, chu nhat, tam giac

---

## Tuan 6: Mang & Strings

### Kien Thuc
- [ ] Mang tinh (array): khai bao, truy cap, duyet
- [ ] `std::array<T, N>` - mang an toan hon
- [ ] `std::vector<T>` - mang dong (gioi thieu, hoc sau o Phase 4)
- [ ] Chuoi `std::string`: cac phuong thuc co ban
- [ ] Truyen mang vao ham
- [ ] Mang 2 chieu (ma tran)

### Vi Du String
```cpp
string s = "Hello, C++!";

cout << s.length();          // do dai
cout << s.substr(7, 3);      // "C++"
cout << s.find("C++");       // vi tri
s.replace(7, 3, "World");    // thay the

// kiem tra rong
if (s.empty()) { ... }
```

### Bai Tap
1. Dao nguoc mot chuoi
2. Dem so tu trong mot cau
3. Ma tran: nhap ma tran NxN, tinh tong hang, cot, duong cheo
4. Viet ham tim kiem nhi phan trong mang sap xep

---

## Kiem Tra Phase 1

### Bai Kiem Tra Cuoi Phase
Viet chuong trinh **Quan Ly Diem Sinh Vien** (dung mang):
- Nhap ten va diem (toan, ly, hoa) cua N sinh vien
- Tinh diem trung binh moi sinh vien
- Xep loai: Gioi (>= 8.0), Kha (>= 6.5), TB (>= 5.0), Yeu (< 5.0)
- In danh sach sap xep theo diem giam dan
- In sinh vien gioi nhat, kem nhat

### Tieu Chi Dat
- [ ] Chuong trinh bien dich khong loi
- [ ] Ket qua dung voi nhieu bo test
- [ ] Code sach, ten bien co nghia
- [ ] Co dung ham (it nhat 3 ham rieng biet)
