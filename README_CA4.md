# CAP455 CA 4: Community Newspaper Editorial Desk (Final Short & Easy Version)
### Unit VI: Integrate & Defend (Exceptions, Templates, STL, Full CRUD, Undo Stack & CSV Export)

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

## 🌟 CA 4 Highlights (~270 Lines Ultra-Simple Code)

Ye final code **sirf ~270 lines** ka hai — bilkul short, clean aur viva me har line aasani se explain karne layak — aur syllabus ke **100% requirements** poore karta hai:

1. **Full CRUD + Binary Persistence (`data/articles.dat`):** Create (News/Feature), Read (View All/Search), Safe Update (`y/n`), Safe Delete (`y/n`).
2. **Custom Exception Handling (`try / catch / throw` + Re-throw):** `EditorialException` invalid ID, duplicate ID, negative words, empty database, missing records, aur empty Undo stack handle karta hai.
3. **Function Template & Class Template:** `getLarger<T>(a, b)` function template aur `UndoStack<T>` class template.
4. **STL Containers & Algorithms:** `vector<Article*>`, `list<string>` (`activityLog`), aur algorithms `sort`, `find_if`, `count_if`.
5. **Advanced Features (`>= 1` Required):**
   - **Undo Last Delete Stack:** `UndoStack<Record>` delete hue article ko wapas restore karta hai.
   - **CSV Export:** `data/articles_export.csv` Excel file export karta hai.

---

## 📖 Short Line-by-Line Code Guide (Viva Ready)

### 1. Custom Exception Class (`EditorialException`)
```cpp
class EditorialException {
    string msg;
public:
    EditorialException(string m) : msg(m) {}
    const char* what() const { return msg.c_str(); }
};
```
- **Kya hai & Kyu likha:** User-defined exception class jo error message store karti hai. Jab galat input ya error aaye, code crash hone ki jagah `throw EditorialException("...")` karta hai jise `main()` ka `catch` block gracefully screen par dikha deta hai.

### 2. Function Template (`getLarger<T>`) & Class Template (`UndoStack<T>`)
```cpp
template <typename T>
T getLarger(T a, T b) { return (a > b) ? a : b; }

template <typename T>
class UndoStack {
    vector<T> items;
public:
    void push(T x) { items.push_back(x); }
    int size() const { return (int)items.size(); }
    T pop() {
        if (items.empty()) throw EditorialException("Undo stack is empty!");
        T top = items.back();
        items.pop_back();
        return top;
    }
};
```
- **`getLarger<T>`:** Generic function jo kisi bhi data type (`int`, `string`) me bada value return karti hai.
- **`UndoStack<T>`:** Generic stack class template jo delete kiye gaye `Record` objects ko LIFO order me store karti hai taaki Option 8 se restore kar sakein.

### 3. Abstract Base Class `Article` + Derived `NewsArticle` & `FeatureArticle`
- `Article`: Protected fields (`id`, `words`, `title`, `reporter`), **`virtual ~Article() {}`** (memory leak rokne ke liye), pure virtual `getType() = 0`, virtual `display()` / `input()`, **5 overloaded operators** (`==`, `<`, `+`, `<<`, `>>`), aur type conversion `operator int()`.
- `NewsArticle`: Local `location` add karta hai.
- `FeatureArticle`: Editorial `theme` add karta hai.

### 4. STL Containers & Algorithms
```cpp
vector<Article*> articles;       // Dynamic STL vector
list<string> activityLog;        // STL doubly-linked list
UndoStack<Record> deletedStack;  // Class template instance
```
- **`find_if`:** `findById(int id)` ke andar ID search karta hai.
- **`count_if`:** `viewAll()` ke andar total News articles aur `>= 500` words wale articles count karta hai.
- **`sort`:** `sortArticles()` ke andar overloaded `<` operator use karke word count ke ascending order me sort karta hai.

### 5. Exception-Safe CRUD, Re-throw & Undo/CSV
- **`addArticle()`:** Negative ID par inner `try/catch` me `throw;` (**re-throw**) karta hai, aur input fail hone par `delete a;` karke memory leak prevent karta hai.
- **`deleteArticle()`:** Confirmation `(y/n)` ke baad record ko `deletedStack.push(...)` me save karke pointer delete karta hai.
- **`undoDelete()`:** `deletedStack.pop()` se record wapas vector aur binary file me restore karta hai.
- **`exportCSV()`:** Excel-compatible `data/articles_export.csv` generate karta hai.

---

## 🚀 How to Run
- **1-Click:** [Run_CA4.bat](file:///c:/Users/Hiii/Desktop/Oops%20CA/Run_CA4.bat) par double-click karein.
- **VS Code:** `.cpp` file open karke **F5** dabayein.
- **Viva Demo:** Menu me **10** enter karke templates aur STL `list` log turant dikha sakte hain.

---
**Verified & Signed:**  
*Himanshu Gupta* | Roll 52 | Registration 12602516 | Section D1P2635
