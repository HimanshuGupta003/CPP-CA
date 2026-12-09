# CAP455 CA 4: Community Newspaper Editorial Desk (Final Integrated Version)
### Unit VI: Integrate & Defend (Exceptions, Templates, STL, Full CRUD, Undo Stack, CSV Export & Backup)

---

## 📌 Student & Project Details
- **Student Name:** Himanshu Gupta
- **Roll Number:** 52
- **Registration Number:** 12602516
- **Section:** D1P2635
- **Course Code:** CAP455 (Session 2026-27)
- **Allocated Theme:** Community Newspaper Editorial Desk
- **GitHub Repository:** [https://github.com/HimanshuGupta003/CPP-CA](https://github.com/HimanshuGupta003/CPP-CA)

---

## 🌟 CA 4 Syllabus Coverage (Units I – VI Integrated)

CA 4 poore semester ke **Units I se VI** ko ek clean, short (474 lines with comments), aur viva-ready application me integrate karta hai:

1. **Full CRUD Menu + Binary Persistence (`data/articles.dat`):**
   - Create (`NewsArticle`, `FeatureArticle`), Read (`View All`, `Search`), Update (Safe `y/n`), Delete (Safe `y/n`).
2. **Exception Handling (`try / catch / throw` + Re-throw + Custom Exception Class):**
   - Custom class `EditorialException` invalid IDs, duplicate keys, invalid word counts, empty database, not-found searches, empty Undo Stack, aur invalid menu choices par errors throw karti hai.
3. **Function Template & Class Template:**
   - **Function Template:** `template <typename T> T getLarger(T a, T b)` kisi bhi data type (`int`, `double`, `string`) me larger value compare karta hai.
   - **Class Template:** `template <typename T> class UndoStack` deleted records ko LIFO stack me store karta hai taaki galti se delete hua article restore ho sake.
4. **STL Containers & Algorithms:**
   - **`vector<Article*>`:** Dynamic polymorphic collection (fixed size 50 ki limit khatam!).
   - **`list<string>`:** Session Activity Log track karta hai.
   - **`std::sort`:** Articles ko word count (`<` operator) ke hisaab se sort karta hai.
   - **`std::find_if`:** ID ke basis par article locate karta hai.
   - **`std::count_if`:** Live stats nikalta hai (Kitne News articles, kitne Feature articles, aur kitne `>= 500` words ke long articles hain).
5. **Advanced Features (`>= 1` Required — Humne 3 Diye Hain!):**
   - **Undo Last Delete Stack:** `UndoStack<Record>` delete kiye hue record ko wapas database me restore karta hai.
   - **CSV Export:** `data/articles_export.csv` file generate karta hai jise Microsoft Excel me directly open kar sakte hain.
   - **Binary Backup:** `data/articles_backup.dat` safety copy banata hai.

---

## 📖 Line-by-Line Code Explanation (Har Section Ka Matlab Aur Kyu Likha Gaya)

### 1. Header Files & File Paths (Lines 7 - 18)
```cpp
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;
```
- `<vector>` aur `<list>`: STL containers (`vector` dynamic array ke liye aur `list` activity log ke liye).
- `<algorithm>`: STL algorithms `sort`, `find_if`, aur `count_if` use karne ke liye.
- `<string>`: Custom exception messages aur activity log strings store karne ke liye.
- `DATA_FILE`, `BACKUP_FILE`, `CSV_FILE`: Main binary data, backup binary data, aur Excel CSV file ke paths.

---

### 2. Custom Exception Class (`EditorialException`) (Lines 23 - 27)
```cpp
class EditorialException {
    string message;
public:
    EditorialException(const string& msg) : message(msg) {}
    const char* what() const { return message.c_str(); }
};
```
- **Kya hai:** User-defined exception class.
- **Kyu banaya:** Program me jab bhi koi galat input ya unexpected situation aaye (jaise negative ID, duplicate ID, file error, ya empty Undo stack), program crash hone ki jagah `throw EditorialException("...")` karta hai, jise `main()` ka `catch` block gracefully screen par dikha deta hai.

---

### 3. Function Template & Class Template (Lines 32 - 53)
```cpp
template <typename T>
T getLarger(T a, T b) {
    return (a > b) ? a : b;
}
```
- **Function Template (`getLarger`):** Ek hi function jo `int`, `double`, ya `string` sabke saath kaam karta hai (Generic Programming).

```cpp
template <typename T>
class UndoStack {
    vector<T> items;
public:
    void push(const T& item) { items.push_back(item); }
    bool isEmpty() const { return items.empty(); }
    int size() const { return (int)items.size(); }

    T pop() {
        if (items.empty()) {
            throw EditorialException("Undo Stack is empty! Nothing to restore.");
        }
        T topItem = items.back();
        items.pop_back();
        return topItem;
    }
};
```
- **Class Template (`UndoStack<T>`):** Generic LIFO (Last-In, First-Out) Stack class.
- **Kyu banaya:** Delete kiye gaye `Record` objects ko stack me `push()` karne ke liye. Agar user Option 8 (**Undo Last Delete**) chalaye, to `pop()` aakhri deleted record wapas nikal deta hai — aur stack khali hone par custom exception throw karta hai!

---

### 4. Polymorphic Hierarchy (Units III - V Preserved) (Lines 68 - 147)
- **`Article` (Abstract Base Class):** `id`, `title`, `reporter`, `words`, `virtual ~Article()`, pure virtual `getType() = 0` & `getExtra() = 0`, 5 overloaded operators (`<<`, `>>`, `==`, `<`, `+`), aur type conversion `operator int()`.
- **Validation inside `input()`:** Agar `words <= 0` enter kiya jaye to turant `throw EditorialException("Word count must be greater than 0!");` trigger hota hai.
- **`NewsArticle` & `FeatureArticle`:** Public inheritance ke through `location` aur `theme` add karte hain.

---

### 5. STL Containers, `find_if`, `Re-throw` & File Persistence (Lines 152 - 210)
```cpp
vector<Article*> articles;        // STL Container 1: vector
list<string> activityLog;         // STL Container 2: list
UndoStack<Record> deletedStack;   // Class Template instance
```
- **`articles` (`vector<Article*>`):** CA3 me fixed array `[50]` tha, CA4 me STL `vector` banaya taaki unlimited articles store ho sakein aur STL algorithms (`sort`, `find_if`, `count_if`) chal sakein.
- **`activityLog` (`list<string>`):** Har operation (`Added`, `Updated`, `Deleted`, `Sorted`, `Restored`, `Exported`) ko doubly-linked list me record karta hai.
- **`findArticleIt(int id)`:** STL `find_if` algorithm aur lambda expression `[id](Article* a) { return a->getId() == id; }` se ID dhoondhta hai.
- **`validatePositiveId(int id)`:** Exception **re-throwing (`throw;`)** demonstrate karta hai — function pehle `EditorialException` catch karta hai aur phir caller ko re-throw kar deta hai.

---

### 6. Exception-Safe Allocation, `count_if`, `sort`, Undo & CSV Export (Lines 215 - 320)
- **`addArticle()` & `updateArticle()`:** Input ke waqt agar `words <= 0` par exception aaye, to `catch (...)` me `delete a;` karke memory leak rokte hain aur exception ko `main()` tak pass kar dete hain (`throw;`).
- **`viewAll()`:** STL **`count_if`** use karke total News articles aur `>= 500` words wale Long articles count karta hai.
- **`sortArticlesByWords()`:** STL **`sort`** aur overloaded `<` operator use karke articles ko word count ke ascending order me sort karta hai.
- **`deleteArticle()`:** Safe `(y/n)` confirmation ke baad pehle `deletedStack.push(toRecord(*it))` karta hai, phir `delete *it` (virtual destructor) aur `articles.erase(it)` karta hai.
- **`undoDelete()`:** `deletedStack.pop()` se last deleted record wapas `articles` vector me add karta hai aur binary file save kar deta hai.
- **`exportCsvAndBackup()`:** `data/articles_export.csv` (Excel compatible CSV) aur `data/articles_backup.dat` generate karta hai.

---

## 🚀 How to Run CA 4

### Option 1: 1-Click Batch Runner
Root folder me [Run_CA4.bat](file:///c:/Users/Hiii/Desktop/Oops%20CA/Run_CA4.bat) par double-click karein:
```cmd
.\Run_CA4.bat
```

### Option 2: VS Code (F5 / Play Button)
`src/52_CAP455_CA4_Community_Newspaper_Editorial_Desk.cpp` khol kar **F5** ya **Run** button dabayein.

### Option 3: Manual Command Line
```powershell
cd "CAP455_CA4_Community_Newspaper_Editorial_Desk"
g++ -std=c++11 -Wall -Wextra src/52_CAP455_CA4_Community_Newspaper_Editorial_Desk.cpp -o build/newspaper_ca4.exe
.\build\newspaper_ca4.exe
```

---
**Verified & Signed:**  
*Himanshu Gupta* | Roll 52 | Registration 12602516 | Section D1P2635
