# CA 4 Test Evidence & Verification Table

**Project:** Community Newspaper Editorial Desk  
**Student:** Himanshu Gupta | Roll 52 | Registration 12602516 | Section D1P2635  
**Course:** CAP455: Object Oriented Programming using C++ (Unit VI — Integrate & Defend)  
**Compiler:** MinGW GCC 6.3.0 (`-std=c++11 -Wall -Wextra -pedantic`)  

---

## Verification Test Matrix

| Test ID | Feature & Criterion | Input Sequence | Expected Outcome | Status |
| :---: | :--- | :--- | :--- | :---: |
| **TC-01** | Exception on Empty DB | Option `3` when DB is empty | Catches `EditorialException`: `"Database is empty! Add articles first."` | **PASS** |
| **TC-02** | Custom Exception & Re-throw | Option `1` -> ID `-5` | `validatePositiveId` re-throws `"Article ID must be positive!"` | **PASS** |
| **TC-03** | Exception-Safe Allocation | Option `1` -> ID `109`, Words `-20` | Throws `"Word count must be greater than 0!"`, frees temp pointer | **PASS** |
| **TC-04** | Add Derived 1 & 2 (`vector`) | Add ID `101` (News, 650w) & ID `102` (Feature, 420w) | Both stored dynamically in `vector<Article*>` and `articles.dat` | **PASS** |
| **TC-05** | Duplicate Key Exception | Option `1` -> ID `101` again | Throws `"Duplicate ID! Article already exists."` | **PASS** |
| **TC-06** | Search via STL `find_if` | Option `4` -> ID `102`, then ID `999` | Finds ID `102`; throws `"Article not found!"` for `999` | **PASS** |
| **TC-07** | Safe Update Confirmation | Option `5` -> ID `102`, Words `480`, `'y'` | Updates object in place, syncs `articles.dat`, logs event | **PASS** |
| **TC-08** | STL `sort` Algorithm | Option `7` | Sorts articles ascending by word count (`480`, `650`, `800`) | **PASS** |
| **TC-09** | STL `count_if` Stats | Option `3` | Accurately prints News count, Features count, and `>= 500` words | **PASS** |
| **TC-10** | Safe Delete + `UndoStack` Push | Option `6` -> ID `103` (`'n'`, then `'y'`) | Cancels on `'n'`; pushes to `UndoStack` & deletes on `'y'` | **PASS** |
| **TC-11** | Class Template `UndoStack` Pop | Option `8`, then Option `8` again | First restores ID `103`; second throws `"Undo Stack is empty!"` | **PASS** |
| **TC-12** | CSV Export & Binary Backup | Option `9` | Writes `articles_export.csv` and `articles_backup.dat` | **PASS** |
| **TC-13** | Function Template & `list` Log | Option `10` | Executes `getLarger<int>`, `getLarger<string>`, prints `list` log | **PASS** |
| **TC-14** | Persistence Across Restart | Exit (`0`), re-launch, Option `3` | Reloads sorted 3 articles cleanly from `data/articles.dat` | **PASS** |
