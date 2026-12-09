// CAP455 CA4 - Community Newspaper Editorial Desk (Final Integrated Version)
// Student: Himanshu Gupta | Roll: 52 | Reg: 12602516 | Section: D1P2635
// Units I-VI: Inheritance, Operators, Polymorphism, Custom Exception (try/catch/throw),
//             Function & Class Templates, STL (vector, list, sort, find_if, count_if),
//             Advanced Features (Undo Stack, CSV Export, Binary Backup)

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

const char* DATA_FILE   = "data/articles.dat";
const char* BACKUP_FILE = "data/articles_backup.dat";
const char* CSV_FILE    = "data/articles_export.csv";

// ============================================================
// 1. CUSTOM EXCEPTION CLASS (Unit VI)
// ============================================================
class EditorialException {
    string message;
public:
    EditorialException(const string& msg) : message(msg) {}
    const char* what() const { return message.c_str(); }
};

// ============================================================
// 2. FUNCTION TEMPLATE & CLASS TEMPLATE (Unit VI)
// ============================================================
// Function Template: Works with any comparable type (int, double, string)
template <typename T>
T getLarger(T a, T b) {
    return (a > b) ? a : b;
}

// Class Template: Generic Undo Stack built over STL vector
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

// Fixed-size structure for safe binary disk persistence
struct Record {
    int type;          // 1 = NewsArticle, 2 = FeatureArticle
    int id;
    char title[50];
    char reporter[30];
    int words;
    char extra[30];    // location (News) OR theme (Feature)
};

// ============================================================
// 3. ABSTRACT BASE CLASS & DERIVED CLASSES (Units III - V)
// ============================================================
class Article {
protected:
    int id;
    char title[50];
    char reporter[30];
    int words;

public:
    Article(int i = 0, const char* t = "", const char* r = "", int w = 0)
        : id(i), words(w) {
        strncpy(title, t, 49); title[49] = '\0';
        strncpy(reporter, r, 29); reporter[29] = '\0';
    }

    virtual ~Article() {} // Virtual Destructor for safe cleanup

    int getId() const { return id; }
    int getWords() const { return words; }
    const char* getTitle() const { return title; }
    const char* getReporter() const { return reporter; }

    virtual const char* getType() const = 0;  // Pure virtual
    virtual const char* getExtra() const = 0; // Pure virtual

    virtual void display(ostream& out) const {
        out << "\n[" << getType() << "] ID: " << id
            << " | Title: " << title
            << " | Reporter: " << reporter
            << " | Words: " << words;
    }

    virtual void input(istream& in) {
        cout << "Enter Title       : "; in.getline(title, 50);
        cout << "Enter Reporter    : "; in.getline(reporter, 30);
        cout << "Enter Word Count  : "; in >> words; in.ignore();
        if (words <= 0) {
            throw EditorialException("Word count must be greater than 0!");
        }
    }

    // Overloaded Operators (Unit IV)
    bool operator==(const Article& o) const { return id == o.id; }
    bool operator<(const Article& o) const { return words < o.words; }
    int operator+(const Article& o) const { return words + o.words; }
    operator int() const { return words; } // Class to basic conversion

    friend ostream& operator<<(ostream& out, const Article& a) {
        a.display(out);
        return out;
    }
    friend istream& operator>>(istream& in, Article& a) {
        a.input(in);
        return in;
    }
};

class NewsArticle : public Article {
    char location[30];
public:
    NewsArticle(int i = 0, const char* t = "", const char* r = "", int w = 0, const char* loc = "")
        : Article(i, t, r, w) {
        strncpy(location, loc, 29); location[29] = '\0';
    }
    const char* getType() const { return "News"; }
    const char* getExtra() const { return location; }
    void display(ostream& out) const {
        Article::display(out);
        out << " | Location: " << location;
    }
    void input(istream& in) {
        Article::input(in);
        cout << "Enter Location    : "; in.getline(location, 30);
    }
};

class FeatureArticle : public Article {
    char theme[30];
public:
    FeatureArticle(int i = 0, const char* t = "", const char* r = "", int w = 0, const char* thm = "")
        : Article(i, t, r, w) {
        strncpy(theme, thm, 29); theme[29] = '\0';
    }
    const char* getType() const { return "Feature"; }
    const char* getExtra() const { return theme; }
    void display(ostream& out) const {
        Article::display(out);
        out << " | Theme: " << theme;
    }
    void input(istream& in) {
        Article::input(in);
        cout << "Enter Theme       : "; in.getline(theme, 30);
    }
};

// ============================================================
// 4. STL REPOSITORY, UNDO STACK & PERSISTENCE (Unit VI)
// ============================================================
vector<Article*> articles;        // STL Container 1: vector
list<string> activityLog;         // STL Container 2: list
UndoStack<Record> deletedStack;   // Class Template instance

void addLog(const string& entry) {
    activityLog.push_back(entry);
}

Record toRecord(const Article* a) {
    Record r;
    r.type = (strcmp(a->getType(), "News") == 0) ? 1 : 2;
    r.id = a->getId();
    strncpy(r.title, a->getTitle(), 49); r.title[49] = '\0';
    strncpy(r.reporter, a->getReporter(), 29); r.reporter[29] = '\0';
    r.words = a->getWords();
    strncpy(r.extra, a->getExtra(), 29); r.extra[29] = '\0';
    return r;
}

Article* fromRecord(const Record& r) {
    if (r.type == 1)
        return new NewsArticle(r.id, r.title, r.reporter, r.words, r.extra);
    return new FeatureArticle(r.id, r.title, r.reporter, r.words, r.extra);
}

void saveToFile(const char* filename = DATA_FILE) {
    ofstream f(filename, ios::binary | ios::trunc);
    if (!f) throw EditorialException(string("Cannot write to file: ") + filename);
    for (size_t i = 0; i < articles.size(); i++) {
        Record r = toRecord(articles[i]);
        f.write((char*)&r, sizeof(Record));
    }
}

void loadFromFile() {
    ifstream f(DATA_FILE, ios::binary);
    if (!f) return;
    Record r;
    while (f.read((char*)&r, sizeof(Record))) {
        articles.push_back(fromRecord(r));
    }
}

// STL find_if algorithm helper
vector<Article*>::iterator findArticleIt(int id) {
    return find_if(articles.begin(), articles.end(), [id](Article* a) {
        return a->getId() == id;
    });
}

// Re-throw demonstration helper
void validatePositiveId(int id) {
    try {
        if (id <= 0) throw EditorialException("Article ID must be positive!");
    } catch (EditorialException&) {
        throw; // Re-throwing exception to caller
    }
}

// ============================================================
// 5. FULL CRUD & ADVANCED FEATURES MENU HANDLERS
// ============================================================
void addArticle(int type) {
    int id;
    cout << "\nEnter Article ID: ";
    if (!(cin >> id)) {
        cin.clear(); cin.ignore(1000, '\n');
        throw EditorialException("Invalid numeric input for Article ID!");
    }
    cin.ignore();

    validatePositiveId(id); // May re-throw EditorialException
    if (findArticleIt(id) != articles.end()) {
        throw EditorialException("Duplicate ID! Article already exists.");
    }

    Article* a = (type == 1) ? (Article*)new NewsArticle(id) : (Article*)new FeatureArticle(id);
    try {
        cin >> *a; // Throws if word count <= 0
    } catch (...) {
        delete a;  // Prevent memory leak if input throws!
        throw;
    }

    articles.push_back(a);
    saveToFile();
    addLog("Added " + string(a->getType()) + " ID " + to_string(id));
    cout << "\n[SUCCESS] Article " << id << " added and saved to disk!\n";
}

void viewAll() {
    if (articles.empty()) throw EditorialException("Database is empty! Add articles first.");

    cout << "\n================ ALL ARTICLES (" << articles.size() << " SAVED) ================";
    for (size_t i = 0; i < articles.size(); i++) {
        cout << *articles[i];
    }

    // STL count_if algorithm for live analytics
    int newsCount = count_if(articles.begin(), articles.end(), [](Article* a) {
        return strcmp(a->getType(), "News") == 0;
    });
    int longCount = count_if(articles.begin(), articles.end(), [](Article* a) {
        return a->getWords() >= 500;
    });

    cout << "\n----------------------------------------------------------"
         << "\n[STL count_if Stats] News: " << newsCount
         << " | Features: " << (articles.size() - newsCount)
         << " | Long (>=500 words): " << longCount
         << "\n==========================================================\n";
}

void searchById() {
    int id;
    cout << "\nEnter Article ID to search: ";
    cin >> id; cin.ignore();
    auto it = findArticleIt(id); // Uses STL find_if
    if (it == articles.end()) throw EditorialException("Article not found!");
    cout << "\n[FOUND via STL find_if]" << **it << "\n";
}

void updateArticle() {
    int id;
    cout << "\nEnter Article ID to update: ";
    cin >> id; cin.ignore();
    auto it = findArticleIt(id);
    if (it == articles.end()) throw EditorialException("Article ID not found for update!");

    cout << "\nCurrent Details:" << **it << "\n";
    int type = (strcmp((*it)->getType(), "News") == 0) ? 1 : 2;
    Article* temp = (type == 1) ? (Article*)new NewsArticle(id) : (Article*)new FeatureArticle(id);

    try {
        cout << "\nEnter New Details:\n";
        cin >> *temp;
    } catch (...) {
        delete temp;
        throw;
    }

    cout << "\nSave changes permanently? (y/n): ";
    char c; cin >> c; cin.ignore();
    if (c == 'y' || c == 'Y') {
        delete *it;
        *it = temp;
        saveToFile();
        addLog("Updated ID " + to_string(id));
        cout << "\n[CONFIRMED] Article " << id << " updated!\n";
    } else {
        delete temp;
        cout << "\n[CANCELLED] Changes discarded.\n";
    }
}

void deleteArticle() {
    int id;
    cout << "\nEnter Article ID to delete: ";
    cin >> id; cin.ignore();
    auto it = findArticleIt(id);
    if (it == articles.end()) throw EditorialException("Article ID not found for deletion!");

    cout << "\nArticle to delete:" << **it << "\n";
    cout << "\n[WARNING] Permanently delete Article " << id << "? (y/n): ";
    char c; cin >> c; cin.ignore();

    if (c == 'y' || c == 'Y') {
        deletedStack.push(toRecord(*it)); // Save to Template UndoStack before deleting!
        delete *it;
        articles.erase(it);
        saveToFile();
        addLog("Deleted ID " + to_string(id) + " (Pushed to UndoStack)");
        cout << "\n[SUCCESS] Article " << id << " deleted! (Use Option 8 to Undo)\n";
    } else {
        cout << "\n[CANCELLED] Article preserved.\n";
    }
}

// STL sort algorithm on vector<Article*>
void sortArticlesByWords() {
    if (articles.size() < 2) throw EditorialException("Need at least 2 articles to sort!");
    sort(articles.begin(), articles.end(), [](Article* a, Article* b) {
        return *a < *b; // Uses overloaded < operator!
    });
    saveToFile();
    addLog("Sorted articles by Word Count");
    cout << "\n[STL sort] Articles sorted from shortest to longest word count!\n";
    viewAll();
}

// Advanced Feature 1: Undo Last Delete via Class Template UndoStack
void undoDelete() {
    Record r = deletedStack.pop(); // Throws if stack empty!
    if (findArticleIt(r.id) != articles.end()) {
        throw EditorialException("Cannot restore: ID already exists in database!");
    }
    articles.push_back(fromRecord(r));
    saveToFile();
    addLog("Restored deleted ID " + to_string(r.id) + " from UndoStack");
    cout << "\n[UNDO SUCCESS] Restored Article ID " << r.id << " (" << r.title << ")!\n";
}

// Advanced Feature 2: Export CSV & Create Binary Backup
void exportCsvAndBackup() {
    if (articles.empty()) throw EditorialException("No articles to export!");
    ofstream csv(CSV_FILE);
    if (!csv) throw EditorialException("Failed to create CSV export file!");

    csv << "ID,Type,Title,Reporter,Words,Location_Or_Theme\n";
    for (size_t i = 0; i < articles.size(); i++) {
        csv << articles[i]->getId() << ","
            << articles[i]->getType() << ",\""
            << articles[i]->getTitle() << "\",\""
            << articles[i]->getReporter() << "\","
            << articles[i]->getWords() << ",\""
            << articles[i]->getExtra() << "\"\n";
    }
    saveToFile(BACKUP_FILE);
    addLog("Exported CSV & Created Binary Backup");
    cout << "\n[EXPORTED] CSV saved to " << CSV_FILE
         << "\n[BACKUP]   Binary backup saved to " << BACKUP_FILE << "\n";
}

// Viva Quick Demo: Function Template, Activity Log (STL list), & Operators
void demoUnitVI() {
    cout << "\n================ CA 4 VIVA DEMO (UNIT VI) ================";
    cout << "\n1. Function Template getLarger<int>(420, 650) = " << getLarger(420, 650);
    cout << "\n2. Function Template getLarger<string>(\"Arts\", \"News\") = "
         << getLarger(string("Arts"), string("News"));
    cout << "\n3. Class Template UndoStack<Record> size = " << deletedStack.size();
    cout << "\n4. STL list<string> Activity Log (" << activityLog.size() << " events):";
    if (activityLog.empty()) {
        cout << "\n   (No events logged yet in this session)";
    } else {
        for (const string& s : activityLog) {
            cout << "\n   -> " << s;
        }
    }
    cout << "\n==========================================================\n";
}

void cleanup() {
    for (size_t i = 0; i < articles.size(); i++) delete articles[i];
    articles.clear();
}

// ============================================================
// MAIN FUNCTION
// ============================================================
int main() {
    loadFromFile();
    addLog("Program Started (Loaded " + to_string(articles.size()) + " articles)");

    cout << "==========================================================\n"
         << " COMMUNITY NEWSPAPER EDITORIAL DESK - CA 4 (FINAL)\n"
         << " Himanshu Gupta | Roll 52 | Unit VI: Exceptions, Templates & STL\n"
         << "==========================================================\n";

    int choice;
    while (true) {
        cout << "\n------------------ MENU ------------------\n"
             << "1.  Add News Article (Derived 1)\n"
             << "2.  Add Feature Article (Derived 2)\n"
             << "3.  View All Articles & Stats (STL count_if)\n"
             << "4.  Search Article by ID (STL find_if)\n"
             << "5.  Update Article (Confirmed Safe Update)\n"
             << "6.  Delete Article (Safe Delete -> UndoStack)\n"
             << "7.  Sort Articles by Word Count (STL sort)\n"
             << "8.  Undo Last Delete (Class Template)\n"
             << "9.  Export to CSV & Binary Backup\n"
             << "10. Viva Quick Demo (Templates & STL list Log)\n"
             << "0.  Exit\n"
             << "------------------------------------------\n"
             << "Enter choice (0-10): ";

        if (!(cin >> choice)) break;
        cin.ignore();

        try {
            switch (choice) {
                case 1: addArticle(1); break;
                case 2: addArticle(2); break;
                case 3: viewAll(); break;
                case 4: searchById(); break;
                case 5: updateArticle(); break;
                case 6: deleteArticle(); break;
                case 7: sortArticlesByWords(); break;
                case 8: undoDelete(); break;
                case 9: exportCsvAndBackup(); break;
                case 10: demoUnitVI(); break;
                case 0:
                    saveToFile();
                    cleanup();
                    cout << "\nProgram closed safely. Data saved in " << DATA_FILE << ".\n";
                    return 0;
                default:
                    throw EditorialException("Invalid menu choice! Please enter 0 to 10.");
            }
        } catch (EditorialException& e) {
            cout << "\n[EXCEPTION CAUGHT] " << e.what() << "\n";
        } catch (...) {
            cout << "\n[ERROR] Unexpected error occurred!\n";
        }
    }
    cleanup();
    return 0;
}
