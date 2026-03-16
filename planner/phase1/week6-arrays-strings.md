# Tuan 6: Mang & Strings (Arrays & Strings)

## Muc Tieu Tuan Nay
- Hieu va su dung thanh thao mang tinh, `std::array`, `std::vector` co ban
- Su dung `std::string` voi cac thao tac xu ly chuoi pho bien
- Lam viec voi mang 2 chieu (ma tran)
- Ap dung mang + ham vao bai toan thuc te

---

## Ngay 1: Mang Tinh (Raw Arrays)

### Kien Thuc Can Nam
- [ ] Khai bao mang: `int arr[5];`, `int arr[5] = {1, 2, 3, 4, 5};`
- [ ] Truy cap phan tu: `arr[0]`, `arr[i]`
- [ ] Duyet mang: vong lap `for` va range-based `for`
- [ ] Kich thuoc mang: `sizeof(arr) / sizeof(arr[0])`
- [ ] Mang khoi tao zero: `int arr[5] = {};`
- [ ] Loi pho bien: out-of-bounds (truy cap ngoai pham vi)

### Vi Du Minh Hoa
```cpp
#include <iostream>
using namespace std;

int main() {
    // Khai bao va khoi tao
    int scores[5] = {85, 92, 78, 96, 88};

    // Duyet mang
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += scores[i];
        cout << "scores[" << i << "] = " << scores[i] << "\n";
    }

    cout << "Tong: " << sum << "\n";
    cout << "Trung binh: " << sum / 5.0 << "\n";

    // Range-based for (C++11)
    for (int score : scores) {
        cout << score << " ";
    }

    return 0;
}
```

### Luu Y Quan Trong
```cpp
// WRONG: truy cap ngoai pham vi - undefined behavior
int arr[5];
arr[5] = 10;   // loi! chi co arr[0]..arr[4]
arr[-1] = 5;   // loi!

// WRONG: kich thuoc mang bang bien (Variable Length Array - khong chuan C++)
int n = 10;
int arr[n];    // khong hop le trong C++ chuan (chi co trong GCC extension)

// CORRECT: dung const hoac literal
const int N = 10;
int arr[N];    // OK
```

### Bai Tap Ngay 1
1. Khai bao mang 10 phan tu, nhap tu ban phim, in ra tong va trung binh
2. Tim phan tu lon nhat, nho nhat va vi tri cua chung
3. Dao nguoc thu tu cac phan tu trong mang (in place)

---

## Ngay 2: std::array va std::vector (Gioi Thieu)

### Kien Thuc Can Nam
- [ ] `std::array<T, N>`: mang an toan, biet kich thuoc, khong decay thanh pointer
- [ ] So sanh raw array vs `std::array` vs `std::vector`
- [ ] Cac phuong thuc: `.size()`, `.at()`, `.front()`, `.back()`, `.fill()`
- [ ] `std::vector<T>`: mang dong, tu quan ly bo nho
- [ ] Vector co ban: khai bao, push_back, size, truy cap
- [ ] Khi nao dung array, khi nao dung vector?

### Bang So Sanh

| Dac Diem | `int arr[N]` | `std::array<int,N>` | `std::vector<int>` |
|---|---|---|---|
| Kich thuoc | Co dinh | Co dinh | Dong (thay doi duoc) |
| Biet kich thuoc | Khong (sizeof hack) | Co (.size()) | Co (.size()) |
| Kiem tra ngoai pham vi | Khong | Co (.at()) | Co (.at()) |
| Overhead | Khong | Khong | Nho (heap alloc) |
| Truyen vao ham | Decay thanh pointer | Nguyen ven | Nguyen ven |

### Vi Du std::array
```cpp
#include <iostream>
#include <array>
using namespace std;

int main() {
    array<int, 5> scores = {85, 92, 78, 96, 88};

    // An toan hon: .at() kiem tra bounds
    cout << scores.at(2) << "\n";    // 78
    // scores.at(10);                // throw std::out_of_range

    // Kich thuoc chinh xac
    cout << "Size: " << scores.size() << "\n";   // 5

    // Dien day gia tri
    array<int, 5> zeros;
    zeros.fill(0);

    // Range-based for
    for (auto& s : scores) {
        cout << s << " ";
    }

    return 0;
}
```

### Vi Du std::vector (Co Ban)
```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    // Khai bao rong
    vector<int> nums;

    // Them phan tu
    nums.push_back(10);
    nums.push_back(20);
    nums.push_back(30);

    // Kich thuoc dong
    cout << "Size: " << nums.size() << "\n";    // 3

    // Truy cap
    cout << nums[0] << "\n";          // 10
    cout << nums.at(1) << "\n";       // 20
    cout << nums.front() << "\n";     // 10
    cout << nums.back() << "\n";      // 30

    // Duyet
    for (int n : nums) {
        cout << n << " ";
    }

    // Xoa phan tu cuoi
    nums.pop_back();
    cout << "\nSau pop_back: " << nums.size() << "\n";  // 2

    return 0;
}
```

### Bai Tap Ngay 2
1. Viet lai bai tap ngay 1 dung `std::array` thay raw array
2. Dung `vector` nhap N so (N nhap tu ban phim), tinh trung binh
3. So sanh: viet 2 ham sap xep - 1 ham nhan `array`, 1 ham nhan `vector`

---

## Ngay 3: std::string - Xu Ly Chuoi

### Kien Thuc Can Nam
- [ ] Khai bao: `string s = "Hello";`
- [ ] Noi chuoi: `+`, `+=`
- [ ] Do dai: `.length()`, `.size()` (giong nhau)
- [ ] Truy cap ky tu: `s[i]`, `s.at(i)`, `s.front()`, `s.back()`
- [ ] Tim kiem: `.find()`, `.rfind()` (tra ve `string::npos` neu khong tim thay)
- [ ] Cat chuoi: `.substr(pos, len)`
- [ ] Thay the: `.replace(pos, len, new_str)`
- [ ] Xoa: `.erase(pos, len)`
- [ ] Chen: `.insert(pos, str)`
- [ ] Kiem tra rong: `.empty()`
- [ ] So sanh: `==`, `!=`, `<`, `>` (lexicographic)
- [ ] Chuyen doi: `stoi()`, `stod()`, `to_string()`

### Vi Du Toan Dien
```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string s = "Hello, C++!";

    // Thong tin co ban
    cout << "Do dai: " << s.length() << "\n";       // 11
    cout << "Ky tu dau: " << s.front() << "\n";     // H
    cout << "Ky tu cuoi: " << s.back() << "\n";     // !

    // Tim kiem
    size_t pos = s.find("C++");
    if (pos != string::npos) {
        cout << "Tim thay 'C++' tai vi tri: " << pos << "\n";  // 7
    }

    // Cat chuoi
    cout << s.substr(7, 3) << "\n";    // "C++"

    // Thay the
    s.replace(7, 3, "World");
    cout << s << "\n";                 // "Hello, World!"

    // Noi chuoi
    string greeting = "Xin chao";
    string name = " Viet Nam";
    string full = greeting + name;     // "Xin chao Viet Nam"

    // Chuyen doi
    int age = 25;
    string msg = "Tuoi: " + to_string(age);
    cout << msg << "\n";               // "Tuoi: 25"

    string numStr = "42";
    int num = stoi(numStr);            // string -> int
    cout << num + 8 << "\n";          // 50

    return 0;
}
```

### Xu Ly Chuoi Nang Cao
```cpp
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// Dem so tu trong cau
int countWords(const string& s) {
    if (s.empty()) return 0;
    int count = 0;
    bool inWord = false;
    for (char c : s) {
        if (c != ' ' && !inWord) {
            inWord = true;
            count++;
        } else if (c == ' ') {
            inWord = false;
        }
    }
    return count;
}

// Dao nguoc chuoi
string reverseString(string s) {
    int left = 0, right = s.length() - 1;
    while (left < right) {
        swap(s[left], s[right]);
        left++;
        right--;
    }
    return s;
}

// Kiem tra palindrome
bool isPalindrome(const string& s) {
    int left = 0, right = s.length() - 1;
    while (left < right) {
        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}

int main() {
    string sentence = "Hello World C++";
    cout << countWords(sentence) << "\n";              // 3
    cout << reverseString("abcdef") << "\n";           // "fedcba"
    cout << isPalindrome("racecar") << "\n";           // 1 (true)
    cout << isPalindrome("hello") << "\n";             // 0 (false)
    return 0;
}
```

### Bai Tap Ngay 3
1. Viet ham dem so lan xuat hien cua mot ky tu trong chuoi
2. Viet ham chuyen chuoi thanh chu hoa/chu thuong (khong dung thu vien)
3. Kiem tra 2 chuoi co la anagram khong (cung cac ky tu, khac thu tu)
4. Viet ham xoa khoang trang thua (nhieu khoang trang lien tiep -> 1)

---

## Ngay 4: Truyen Mang vao Ham

### Kien Thuc Can Nam
- [ ] Mang raw truyen vao ham: decay thanh pointer, mat thong tin kich thuoc
- [ ] Phai truyen kich thuoc rieng: `void func(int arr[], int n)`
- [ ] `std::array` truyen bang gia tri va tham chieu
- [ ] `std::vector` truyen bang tham chieu (tranh copy)
- [ ] `const` de bao ve du lieu khong bi thay doi
- [ ] Khi nao truyen gia tri, khi nao truyen tham chieu

### Vi Du So Sanh Cac Cach Truyen
```cpp
#include <iostream>
#include <array>
#include <vector>
using namespace std;

// --- RAW ARRAY ---
// Phai truyen n rieng, khong biet kich thuoc trong ham
void printRawArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

// --- std::array ---
// Kich thuoc la phan cua kieu - khong mat thong tin
void printArray(const array<int, 5>& arr) {
    for (int x : arr) {
        cout << x << " ";
    }
    cout << "\n";
}

// --- std::vector ---
// Truyen const& de tranh copy, chi doc
void printVector(const vector<int>& v) {
    for (int x : v) {
        cout << x << " ";
    }
    cout << "\n";
}

// Ham tinh tong - co the thay doi (truyen tham chieu thuong)
int sumVector(const vector<int>& v) {
    int sum = 0;
    for (int x : v) sum += x;
    return sum;
}

// Ham sap xep bubble sort - can thay doi mang
void bubbleSort(vector<int>& v) {
    int n = v.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (v[j] > v[j + 1]) {
                swap(v[j], v[j + 1]);
            }
        }
    }
}

int main() {
    int raw[5] = {3, 1, 4, 1, 5};
    printRawArray(raw, 5);

    array<int, 5> arr = {3, 1, 4, 1, 5};
    printArray(arr);

    vector<int> v = {3, 1, 4, 1, 5};
    printVector(v);
    cout << "Tong: " << sumVector(v) << "\n";

    bubbleSort(v);
    printVector(v);    // {1, 1, 3, 4, 5}

    return 0;
}
```

### Bai Tap Ngay 4
1. Viet ham `findMax(const vector<int>& v)` tra ve chi so cua phan tu lon nhat
2. Viet ham `removeDuplicates(vector<int>& v)` xoa phan tu trung lap
3. Viet ham `merge(const vector<int>& a, const vector<int>& b)` tron 2 mang sap xep

---

## Ngay 5: Mang 2 Chieu (Ma Tran)

### Kien Thuc Can Nam
- [ ] Khai bao ma tran: `int mat[3][4];`
- [ ] Khoi tao ma tran
- [ ] Duyet ma tran: vong lap long
- [ ] Ma tran vs vector of vectors: `vector<vector<int>>`
- [ ] Cac phep toan co ban tren ma tran
- [ ] Truyen ma tran vao ham

### Vi Du Ma Tran
```cpp
#include <iostream>
#include <vector>
using namespace std;

// Nhap ma tran
void inputMatrix(vector<vector<int>>& mat, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
        }
    }
}

// In ma tran
void printMatrix(const vector<vector<int>>& mat) {
    for (const auto& row : mat) {
        for (int val : row) {
            cout << val << "\t";
        }
        cout << "\n";
    }
}

// Tinh tong theo hang
void rowSums(const vector<vector<int>>& mat) {
    for (int i = 0; i < mat.size(); i++) {
        int sum = 0;
        for (int val : mat[i]) sum += val;
        cout << "Hang " << i << ": " << sum << "\n";
    }
}

// Tinh tong theo cot
void colSums(const vector<vector<int>>& mat) {
    if (mat.empty()) return;
    int cols = mat[0].size();
    for (int j = 0; j < cols; j++) {
        int sum = 0;
        for (const auto& row : mat) sum += row[j];
        cout << "Cot " << j << ": " << sum << "\n";
    }
}

// Tinh tong duong cheo chinh (chi ma tran vuong)
int mainDiagonal(const vector<vector<int>>& mat) {
    int sum = 0;
    for (int i = 0; i < mat.size(); i++) {
        sum += mat[i][i];
    }
    return sum;
}

// Chuyen vi ma tran
vector<vector<int>> transpose(const vector<vector<int>>& mat) {
    int rows = mat.size(), cols = mat[0].size();
    vector<vector<int>> result(cols, vector<int>(rows));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result[j][i] = mat[i][j];
    return result;
}

int main() {
    int n = 3;
    vector<vector<int>> mat(n, vector<int>(n));

    cout << "Nhap ma tran " << n << "x" << n << ":\n";
    inputMatrix(mat, n, n);

    cout << "\nMa tran:\n";
    printMatrix(mat);

    rowSums(mat);
    colSums(mat);
    cout << "Duong cheo chinh: " << mainDiagonal(mat) << "\n";

    cout << "\nChuyen vi:\n";
    printMatrix(transpose(mat));

    return 0;
}
```

### Bai Tap Ngay 5
1. Nhap ma tran NxN, kiem tra co phai ma tran doi xung khong (mat[i][j] == mat[j][i])
2. Cong 2 ma tran cung kich thuoc MxN
3. Nhan 2 ma tran: AxB (A la MxK, B la KxN, ket qua la MxN)

---

## Ngay 6-7: Ket Hop & Du An Tuan

### Du An: He Thong Quan Ly Sinh Vien

Viet chuong trinh hoan chinh quan ly danh sach sinh vien su dung mang va string:

#### Yeu Cau Chuc Nang
1. **Nhap** danh sach sinh vien (ten, diem toan, van, anh)
2. **Hien thi** bang diem co dinh dang dep
3. **Tim kiem** sinh vien theo ten (khong phan biet hoa/thuong)
4. **Sap xep** theo diem trung binh (giam dan)
5. **Thong ke**: so sinh vien Gioi/Kha/TB/Yeu
6. **Xuat bao cao** tom tat

#### Xep Loai
- **Gioi**: Diem trung binh >= 8.0 va khong co diem nao duoi 6.5
- **Kha**: Diem trung binh >= 6.5
- **Trung Binh**: Diem trung binh >= 5.0
- **Yeu**: Diem trung binh < 5.0

#### Khung Code Goi Y
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Student {
    string name;
    double toan, van, anh;
    double avg() const {
        return (toan + van + anh) / 3.0;
    }
    string rank() const {
        double a = avg();
        if (a >= 8.0 && toan >= 6.5 && van >= 6.5 && anh >= 6.5) return "Gioi";
        if (a >= 6.5) return "Kha";
        if (a >= 5.0) return "Trung Binh";
        return "Yeu";
    }
};

// Ham nhap danh sach
vector<Student> inputStudents(int n);

// Ham hien thi bang diem
void displayTable(const vector<Student>& students);

// Ham tim kiem (case-insensitive)
vector<Student> searchByName(const vector<Student>& students, const string& query);

// Ham sap xep theo diem giam dan
vector<Student> sortByAvg(vector<Student> students);

// Ham thong ke xep loai
void printStats(const vector<Student>& students);

int main() {
    int n;
    cout << "So sinh vien: "; cin >> n;
    cin.ignore();

    vector<Student> students = inputStudents(n);

    displayTable(students);

    string query;
    cout << "Tim kiem: "; getline(cin, query);
    auto results = searchByName(students, query);
    displayTable(results);

    auto sorted = sortByAvg(students);
    cout << "\nBang diem sap xep:\n";
    displayTable(sorted);

    printStats(students);
    return 0;
}
```

---

## Kiem Tra Kien Thuc Tuan 6

### Ly Thuyet (Tra Loi Ngan)
1. Tai sao `std::array` duoc uu tien hon raw array trong C++ hien dai?
2. Khi nao dung `vector`, khi nao dung `array`?
3. `string::npos` la gi? Dung khi nao?
4. Truyen `vector<int>` vao ham nen dung `const&`, tai sao khong truyen gia tri?
5. `s.substr(3)` va `s.substr(3, 2)` khac nhau the nao?

### Bai Tap Nang Cao (Chon 1)
- **Bai 1**: Viet ham kiem tra so Sudoku 9x9 co hop le khong
- **Bai 2**: Viet ham nhan 2 ma tran, kiem tra phep nhan co the thuc hien khong
- **Bai 3**: Xu ly chuoi: phan tich bieu thuc don gian (chi cong/tru so nguyen)

---

## Tai Nguyen Tham Khao

- [cppreference - std::string](https://en.cppreference.com/w/cpp/string/basic_string)
- [cppreference - std::array](https://en.cppreference.com/w/cpp/container/array)
- [cppreference - std::vector](https://en.cppreference.com/w/cpp/container/vector)
- Sach: "A Tour of C++" - Bjarne Stroustrup (Chuong 9-11)

---

## Checklist Hoan Thanh Tuan 6

- [ ] Hieu duoc su khac biet raw array, std::array, std::vector
- [ ] Su dung duoc it nhat 8 phuong thuc cua std::string
- [ ] Viet duoc ham truyen mang/vector bang tham chieu dung cach
- [ ] Lam viec duoc voi ma tran 2 chieu
- [ ] Hoan thanh du an Quan Ly Sinh Vien
- [ ] Code bien dich sach, khong warning
