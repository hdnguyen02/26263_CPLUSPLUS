# Phase 4: Cau Truc Du Lieu & STL (4-6 tuan)

## Muc Tieu
- Su dung thanh thao STL containers va algorithms
- Hieu complexity (Big-O) de chon container phu hop
- Implement cau truc du lieu co ban tu dau

---

## Tuan 19: STL Containers - Sequential

### Kien Thuc
- [ ] `vector<T>`: mang dong, truy cap O(1), them cuoi O(1) amortized
- [ ] `deque<T>`: them 2 dau O(1)
- [ ] `list<T>`: danh sach lien ket doi, chen/xoa O(1)
- [ ] `forward_list<T>`: danh sach lien ket don
- [ ] `array<T, N>`: mang tinh, an toan hon C array
- [ ] `string` - container dac biet

### Khi Nao Dung Cai Nao
```
vector    -> Mac dinh, truy cap ngau nhien, them cuoi
deque     -> Them/xoa ca 2 dau
list      -> Chen/xoa o GIUA nhieu, khong can truy cap ngau nhien
array     -> Kich thuoc biet truoc, stack allocation
```

### Vi Du
```cpp
// vector operations
vector<int> v = {3, 1, 4, 1, 5};
v.push_back(9);
v.insert(v.begin() + 2, 100);  // chen vao vi tri 2
v.erase(v.begin());            // xoa phan tu dau
v.reserve(100);                 // cap phat truoc tranh reallocate

// Iterators
auto it = v.begin();
advance(it, 3);          // di chuyen iterator
cout << *it;

// Pho bien: chuyen tu vector sang set de loai tru trung lap
vector<int> dup = {1, 2, 2, 3, 3, 3};
sort(dup.begin(), dup.end());
dup.erase(unique(dup.begin(), dup.end()), dup.end());
```

### Bai Tap
1. So sanh hieu nang: vector vs list cho 1 million insertions
2. Implement polynomial dung vector (cong, tru, nhan da thuc)
3. Ung dung deque: simulate hang doi in tai lieu

---

## Tuan 20: STL Containers - Associative

### Kien Thuc
- [ ] `set<T>`: tap hop sap xep, khong trung lap, O(log n)
- [ ] `multiset<T>`: cho phep trung lap
- [ ] `map<K, V>`: bang anh xa sap xep, O(log n)
- [ ] `multimap<K, V>`: nhieu gia tri cho 1 key
- [ ] `unordered_set<T>`: hash set, O(1) trung binh
- [ ] `unordered_map<K, V>`: hash map, O(1) trung binh
- [ ] Custom comparator va hash function

### Khi Nao Dung
```
set/map           -> Can thu tu, range query, O(log n)
unordered_set/map -> Chi can lookup nhanh, O(1) avg
```

### Vi Du
```cpp
// map - dem tan suat tu
string text = "the quick brown fox jumps over the lazy dog";
map<string, int> freq;
istringstream iss(text);
string word;
while (iss >> word) freq[word]++;

for (auto& [w, count] : freq) {
    cout << w << ": " << count << endl;
}

// unordered_map - tim kiem nhanh
unordered_map<string, Student> studentDB;
studentDB["SV001"] = Student("Nguyen Van A", 3.5);
auto it = studentDB.find("SV001");
if (it != studentDB.end()) {
    cout << it->second.getName();
}

// set cho bai toan phan tu duy nhat
vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
set<int> unique_nums(nums.begin(), nums.end());
```

### Bai Tap
1. Word frequency counter doc tu file
2. Two Sum problem (dung unordered_map cho O(n))
3. Graph don gian: bieu dien bang map<string, set<string>>

---

## Tuan 21: STL Algorithms

### Kien Thuc
- [ ] Sorting: `sort`, `stable_sort`, `partial_sort`, `nth_element`
- [ ] Searching: `find`, `find_if`, `binary_search`, `lower_bound`, `upper_bound`
- [ ] Transformation: `transform`, `copy`, `copy_if`, `replace`
- [ ] Aggregation: `accumulate`, `count`, `count_if`, `min_element`, `max_element`
- [ ] Set operations: `set_union`, `set_intersection`, `set_difference`
- [ ] `std::execution::par` (C++17): parallel algorithms

### Vi Du
```cpp
vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};

// sort voi custom comparator
sort(v.begin(), v.end(), greater<int>());  // giam dan

// transform: nhan doi moi phan tu
vector<int> doubled;
transform(v.begin(), v.end(), back_inserter(doubled),
    [](int x) { return x * 2; });

// accumulate: tinh tong
int sum = accumulate(v.begin(), v.end(), 0);

// count_if: dem phan tu toa dieu kien
int evens = count_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; });

// binary_search (phai sort truoc)
sort(v.begin(), v.end());
bool found = binary_search(v.begin(), v.end(), 5);

// lower_bound: vi tri dau tien >= value
auto lb = lower_bound(v.begin(), v.end(), 4);
```

### Bai Tap
1. Viet ham thong ke: min, max, median, mode, stddev dung STL algorithms
2. Merge 2 sorted vector (dung merge algorithm)
3. Viet mini search engine: indexing va tim kiem tu khoa

---

## Tuan 22: Stack, Queue, Priority Queue

### Kien Thuc
- [ ] `stack<T>`: LIFO, `push`, `pop`, `top`
- [ ] `queue<T>`: FIFO, `push`, `pop`, `front`, `back`
- [ ] `priority_queue<T>`: max-heap mac dinh
- [ ] Min-heap: `priority_queue<T, vector<T>, greater<T>>`
- [ ] Cac bai toan kinh dien dung stack/queue

### Vi Du
```cpp
// Stack: kiem tra ngoac hop le
bool isBalanced(string s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) return false;
        }
    }
    return st.empty();
}

// Priority queue: Top K
priority_queue<int, vector<int>, greater<int>> minHeap;
vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6};
int K = 3;
for (int n : nums) {
    minHeap.push(n);
    if (minHeap.size() > K) minHeap.pop();
}
```

### Bai Tap
1. Evaluate math expression (infix -> postfix -> evaluate)
2. BFS graph traversal dung queue
3. Task scheduler: priority queue cho job scheduling

---

## Tuan 23: Implement Cau Truc Du Lieu

### Kien Thuc
- [ ] Linked List: insert, delete, reverse, detect cycle
- [ ] Binary Search Tree: insert, search, delete, traversal
- [ ] Hash Table: chaining vs open addressing
- [ ] Min Heap: heapify, insert, extract-min

### Vi Du: Linked List
```cpp
template<typename T>
class LinkedList {
    struct Node {
        T data;
        unique_ptr<Node> next;
        Node(T val) : data(val), next(nullptr) {}
    };

    unique_ptr<Node> head;
    size_t _size = 0;

public:
    void pushFront(T val) {
        auto node = make_unique<Node>(val);
        node->next = move(head);
        head = move(node);
        ++_size;
    }

    // Dao nguoc danh sach
    void reverse() {
        Node* prev = nullptr;
        Node* curr = head.get();
        while (curr) {
            Node* next = curr->next.get();
            // ... (implement)
        }
    }
};
```

### Bai Tap
1. Implement BST day du: insert, search, delete, 3 loai traversal
2. Implement HashMap don gian voi chaining
3. So sanh your HashMap vs unordered_map ve performance

---

## Tuan 24: Kiem Tra Phase 4

### Du An: Mini Database Engine

Implement mot he thong luu tru don gian:
- `Table`: luu tru records (dung vector<map<string,string>>)
- `Index`: BTree don gian (dung map) cho primary key
- `Query`: filter, sort, project records
- `Join`: inner join 2 tables

**Yeu Cau:**
- [ ] Su dung dung container phu hop cho moi phan
- [ ] Big-O complexity cho moi operation phai hop ly
- [ ] Test voi dataset lon (>10,000 records)
- [ ] So sanh performance co/khong co index
