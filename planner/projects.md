# Danh Sach Bai Tap & Du An

## Bai Tap Theo Phase

### Phase 1 - Nen Tang
| # | Ten Bai | Kien Thuc | Do Kho |
|---|---------|-----------|--------|
| 1 | Quan ly diem sinh vien | Mang, ham, sort | De |
| 2 | May tinh don gian | Switch, ham, loop | De |
| 3 | Kiem tra so nguyen to, so hoan hao | Logic, loop | De |
| 4 | Xu ly chuoi: dem tu, dao nguoc | String | TB |
| 5 | Ma tran: nhan ma tran NxM | Mang 2D | TB |

### Phase 2 - OOP
| # | Ten Bai | Kien Thuc | Do Kho |
|---|---------|-----------|--------|
| 6 | He thong hinh hoc | OOP, ke thua, da hinh | TB |
| 7 | Quan ly cua hang | OOP, vector, file | TB |
| 8 | He thong ngan hang | OOP, exception | Kho |
| 9 | Game Tic-Tac-Toe | OOP, 2D array | Kho |
| 10 | Simulator thang may | OOP, state pattern | Kho |

### Phase 3 - Modern C++
| # | Ten Bai | Kien Thuc | Do Kho |
|---|---------|-----------|--------|
| 11 | Word frequency counter | Lambda, map | TB |
| 12 | Pipeline xu ly du lieu | Lambda, functional | TB |
| 13 | JSON parser don gian | Variant, optional | Kho |
| 14 | Event system | Function, observer | Kho |

### Phase 4 - STL & CTDL
| # | Ten Bai | Kien Thuc | Do Kho |
|---|---------|-----------|--------|
| 15 | Two Sum, Three Sum | unordered_map | TB |
| 16 | LRU Cache | list + unordered_map | Kho |
| 17 | Dijkstra shortest path | priority_queue, map | Kho |
| 18 | Autocomplete system | Trie (implement) | Kho |
| 19 | Top K elements | priority_queue | TB |

### Phase 5 - Memory
| # | Ten Bai | Kien Thuc | Do Kho |
|---|---------|-----------|--------|
| 20 | Custom allocator don gian | Memory management | Kho |
| 21 | Memory pool | RAII, raw memory | Kho |
| 22 | SafeArray voi bounds check | RAII, exceptions | TB |

### Phase 6 - Nang Cao
| # | Ten Bai | Kien Thuc | Do Kho |
|---|---------|-----------|--------|
| 23 | Generic container (Stack, Queue) | Templates | TB |
| 24 | Thread-safe queue | Concurrency | Kho |
| 25 | Thread pool | Advanced concurrency | Rat kho |
| 26 | Command pattern: text editor undo/redo | Design patterns | Kho |
| 27 | Plugin system | Abstract factory | Rat kho |

---

## Du An Lon (Cuoi Moi Phase)

### Du An 1 (Cuoi Phase 2): Student Management System
**Mo ta:** He thong quan ly sinh vien day du
- CRUD: them, xoa, sua, tim kiem sinh vien
- Tinh diem trung binh, xep hang
- Loc theo khoa, nam hoc
- Xuat bao cao ra console

**Stack:** OOP, vector, map, file I/O
**Thoi gian:** 1 tuan

---

### Du An 2 (Cuoi Phase 3): CLI Task Manager
**Mo ta:** Ung dung quan ly cong viec tren terminal
- Them/xoa/sua task
- Priority levels, deadline
- Filter & sort theo nhieu tieu chi
- Luu tru vao file (JSON-like format)

**Stack:** Modern C++, STL, file I/O
**Thoi gian:** 1 tuan

---

### Du An 3 (Cuoi Phase 4): Mini Search Engine
**Mo ta:** Indexer va searcher cho tap van ban
- Index: doc files, xay dung inverted index
- Search: tim kiem theo tu khoa, xep hang ket qua
- TF-IDF scoring don gian
- Cache ket qua tim kiem

**Stack:** STL containers, algorithms, file I/O
**Thoi gian:** 1-2 tuan

---

### Du An 4 (Cuoi Phase 6): Library Management System
**Mo ta:** He thong quan ly thu vien hoan chinh
- Quan ly sach, thanh vien, muon/tra
- File persistence
- Multi-threading cho bao cao
- Unit tests voi GoogleTest

**Stack:** Toan bo kien thuc da hoc
**Thoi gian:** 2 tuan

---

## Bai Tap Phong Van (Interview Practice)

### LeetCode-style Problems (C++)
1. Two Sum (Easy)
2. Merge Sorted Arrays (Easy)
3. Valid Parentheses (Easy)
4. Implement Stack using Queue (Medium)
5. LRU Cache (Medium)
6. Copy List with Random Pointer (Medium)
7. Binary Tree Level Order Traversal (Medium)
8. Median of Two Sorted Arrays (Hard)

### System Design (Level Nang Cao)
1. Thiet ke HashMap tu dau
2. Thiet ke thread-safe Singleton
3. Thiet ke Memory Pool Allocator
4. Thiet ke Observer Pattern thread-safe

---

## Ghi Chu Gia Su

### Khi Sinh Vien Mac Ket
1. **Goi y theo tang bac:** Hint nho truoc, giai thich sau
2. **Trac nghiem hieu biet:** Hoi "Em hieu doan code nay lam gi khong?" truoc khi giai thich
3. **Debug cung nhau:** Dung GDB hoac add cout statements

### Dau Hieu Sinh Vien Sap San Sang Len Phase Tiep Theo
- Lam duoc 80% bai tap cua phase hien tai
- Giai thich duoc code cua minh viet
- Tu debug duoc loi don gian
- Viet duoc du an cuoi phase
