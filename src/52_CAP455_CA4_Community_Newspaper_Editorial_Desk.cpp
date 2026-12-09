// CAP455 CA4 - Community Newspaper Editorial Desk (Simple Integrated Version)
// Himanshu Gupta | Roll: 52 | Reg: 12602516 | Section: D1P2635
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

const char* DATA_FILE = "data/articles.dat";
const char* CSV_FILE  = "data/articles_export.csv";

// 1. Custom Exception Class (Unit VI)
class EditorialException {
    string msg;
public:
    EditorialException(string m) : msg(m) {}
    const char* what() const { return msg.c_str(); }
};

// 2. Function Template & Class Template (Unit VI)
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

// Fixed-size binary record for disk storage
struct Record {
    int type, id, words;
    char title[50], reporter[30], extra[30];
};

// 3. Base Class (Abstract) + 2 Derived Classes (Units III-V)
class Article {
protected:
    int id, words;
    char title[50], reporter[30];
public:
    Article(int i = 0, const char* t = "", const char* r = "", int w = 0) : id(i), words(w) {
        strncpy(title, t, 49); title[49] = '\0';
        strncpy(reporter, r, 29); reporter[29] = '\0';
    }
    virtual ~Article() {} // Virtual destructor prevents memory leak

    int getId() const { return id; }
    int getWords() const { return words; }
    const char* getTitle() const { return title; }
    const char* getReporter() const { return reporter; }

    virtual const char* getType() const = 0;  // Pure virtual
    virtual const char* getExtra() const = 0; // Pure virtual

    virtual void display(ostream& out) const {
        out << "\n[" << getType() << "] ID: " << id << " | Title: " << title
            << " | Reporter: " << reporter << " | Words: " << words;
    }
    virtual void input(istream& in) {
        cout << "Enter Title       : "; in.getline(title, 50);
        cout << "Enter Reporter    : "; in.getline(reporter, 30);
        cout << "Enter Word Count  : "; in >> words; in.ignore();
        if (words <= 0) throw EditorialException("Word count must be > 0!");
    }

    // 5 Overloaded Operators + 1 Type Conversion (Unit IV)
    bool operator==(const Article& o) const { return id == o.id; }
    bool operator<(const Article& o)  const { return words < o.words; }
    int  operator+(const Article& o)  const { return words + o.words; }
    operator int() const { return words; }
    friend ostream& operator<<(ostream& out, const Article& a) { a.display(out); return out; }
    friend istream& operator>>(istream& in, Article& a)        { a.input(in); return in; }
};

class NewsArticle : public Article {
    char location[30];
public:
    NewsArticle(int i = 0, const char* t = "", const char* r = "", int w = 0, const char* l = "")
        : Article(i, t, r, w) { strncpy(location, l, 29); location[29] = '\0'; }
    const char* getType() const { return "News"; }
    const char* getExtra() const { return location; }
    void display(ostream& out) const { Article::display(out); out << " | Location: " << location; }
    void input(istream& in) { Article::input(in); cout << "Enter Location    : "; in.getline(location, 30); }
};

class FeatureArticle : public Article {
    char theme[30];
public:
    FeatureArticle(int i = 0, const char* t = "", const char* r = "", int w = 0, const char* th = "")
        : Article(i, t, r, w) { strncpy(theme, th, 29); theme[29] = '\0'; }
    const char* getType() const { return "Feature"; }
    const char* getExtra() const { return theme; }
    void display(ostream& out) const { Article::display(out); out << " | Theme: " << theme; }
    void input(istream& in) { Article::input(in); cout << "Enter Theme       : "; in.getline(theme, 30); }
};

// 4. STL Containers & Persistence Helpers (Unit VI)
vector<Article*> articles;       // Dynamic STL vector
list<string> activityLog;        // STL doubly-linked list
UndoStack<Record> deletedStack;  // Class template instance

Record makeRecord(Article* a) {
    Record r;
    r.type = (strcmp(a->getType(), "News") == 0) ? 1 : 2;
    r.id = a->getId(); r.words = a->getWords();
    strcpy(r.title, a->getTitle()); strcpy(r.reporter, a->getReporter()); strcpy(r.extra, a->getExtra());
    return r;
}

Article* makeArticle(const Record& r) {
    if (r.type == 1) return new NewsArticle(r.id, r.title, r.reporter, r.words, r.extra);
    return new FeatureArticle(r.id, r.title, r.reporter, r.words, r.extra);
}

void saveToFile() {
    ofstream f(DATA_FILE, ios::binary | ios::trunc);
    if (!f) throw EditorialException("Cannot open data file for saving!");
    for (Article* a : articles) { Record r = makeRecord(a); f.write((char*)&r, sizeof(r)); }
}

void loadFromFile() {
    ifstream f(DATA_FILE, ios::binary);
    Record r;
    while (f && f.read((char*)&r, sizeof(r))) articles.push_back(makeArticle(r));
}

vector<Article*>::iterator findById(int id) {
    return find_if(articles.begin(), articles.end(), [id](Article* a) { return a->getId() == id; });
}

// 5. CRUD, Templates, STL Algorithms & Advanced Features
void addArticle(int type) {
    int id;
    cout << "\nEnter Article ID: "; cin >> id; cin.ignore();
    try { if (id <= 0) throw EditorialException("Article ID must be positive!"); }
    catch (...) { throw; } // Re-throw demonstration

    if (findById(id) != articles.end()) throw EditorialException("Duplicate ID! Already exists.");
    Article* a = (type == 1) ? (Article*)new NewsArticle(id) : (Article*)new FeatureArticle(id);
    try { cin >> *a; } catch (...) { delete a; throw; } // Exception-safe cleanup

    articles.push_back(a);
    saveToFile();
    activityLog.push_back("Added ID " + to_string(id));
    cout << "[SUCCESS] Article " << id << " saved!\n";
}

void viewAll() {
    if (articles.empty()) throw EditorialException("Database is empty!");
    cout << "\n======= ALL ARTICLES (" << articles.size() << ") =======";
    for (Article* a : articles) cout << *a;
    int newsCnt = count_if(articles.begin(), articles.end(), [](Article* a){ return strcmp(a->getType(),"News")==0; });
    int longCnt = count_if(articles.begin(), articles.end(), [](Article* a){ return a->getWords() >= 500; });
    cout << "\n[STL count_if] News: " << newsCnt << " | Features: " << (articles.size() - newsCnt)
         << " | Long (>=500w): " << longCnt << "\n====================================\n";
}

void searchArticle() {
    int id; cout << "\nEnter ID to search: "; cin >> id; cin.ignore();
    auto it = findById(id); // Uses STL find_if
    if (it == articles.end()) throw EditorialException("Article not found!");
    cout << "[FOUND]" << **it << "\n";
}

void updateArticle() {
    int id; cout << "\nEnter ID to update: "; cin >> id; cin.ignore();
    auto it = findById(id);
    if (it == articles.end()) throw EditorialException("Article not found!");

    cout << "Current:" << **it << "\nEnter New Details:\n";
    Article* temp = (strcmp((*it)->getType(),"News")==0) ? (Article*)new NewsArticle(id) : (Article*)new FeatureArticle(id);
    try { cin >> *temp; } catch (...) { delete temp; throw; }

    cout << "Save changes? (y/n): "; char c; cin >> c; cin.ignore();
    if (c == 'y' || c == 'Y') {
        delete *it; *it = temp; saveToFile();
        activityLog.push_back("Updated ID " + to_string(id));
        cout << "[CONFIRMED] Updated!\n";
    } else { delete temp; cout << "[CANCELLED] No changes saved.\n"; }
}

void deleteArticle() {
    int id; cout << "\nEnter ID to delete: "; cin >> id; cin.ignore();
    auto it = findById(id);
    if (it == articles.end()) throw EditorialException("Article not found!");

    cout << "Delete:" << **it << "\nAre you sure? (y/n): "; char c; cin >> c; cin.ignore();
    if (c == 'y' || c == 'Y') {
        deletedStack.push(makeRecord(*it)); // Push to UndoStack template
        delete *it; articles.erase(it); saveToFile();
        activityLog.push_back("Deleted ID " + to_string(id));
        cout << "[DELETED] Saved in Undo stack (Use Option 8 to restore).\n";
    } else cout << "[CANCELLED] Preserved.\n";
}

void sortArticles() {
    if (articles.size() < 2) throw EditorialException("Need 2+ articles to sort!");
    sort(articles.begin(), articles.end(), [](Article* a, Article* b){ return *a < *b; });
    saveToFile();
    activityLog.push_back("Sorted by Word Count");
    cout << "[STL sort] Sorted by Word Count!\n"; viewAll();
}

void undoDelete() {
    Record r = deletedStack.pop();
    if (findById(r.id) != articles.end()) throw EditorialException("ID already exists!");
    articles.push_back(makeArticle(r)); saveToFile();
    activityLog.push_back("Restored ID " + to_string(r.id));
    cout << "[UNDO SUCCESS] Restored Article ID " << r.id << "!\n";
}

void exportCSV() {
    if (articles.empty()) throw EditorialException("No articles to export!");
    ofstream csv(CSV_FILE);
    csv << "ID,Type,Title,Reporter,Words,Extra\n";
    for (Article* a : articles)
        csv << a->getId() << "," << a->getType() << ",\"" << a->getTitle() << "\",\""
            << a->getReporter() << "\"," << a->getWords() << ",\"" << a->getExtra() << "\"\n";
    activityLog.push_back("Exported CSV");
    cout << "[EXPORTED] Saved to " << CSV_FILE << "\n";
}

void vivaDemo() {
    cout << "\n--- CA 4 VIVA DEMO ---\n"
         << "Function Template getLarger<int>(420, 650) = " << getLarger(420, 650) << "\n"
         << "Class Template UndoStack size = " << deletedStack.size() << "\n"
         << "STL list<string> Activity Log:\n";
    for (const string& s : activityLog) cout << " -> " << s << "\n";
}

int main() {
    loadFromFile();
    activityLog.push_back("Loaded " + to_string(articles.size()) + " articles");
    cout << "=== COMMUNITY NEWSPAPER EDITORIAL DESK (CA 4) ===\n";

    int ch;
    while (true) {
        cout << "\n1.Add News  2.Add Feature  3.View All  4.Search  5.Update\n"
             << "6.Delete    7.Sort Words   8.Undo Del  9.CSV     10.Demo  0.Exit\nChoice: ";
        if (!(cin >> ch)) break;
        cin.ignore();
        try {
            if (ch == 1) addArticle(1);
            else if (ch == 2) addArticle(2);
            else if (ch == 3) viewAll();
            else if (ch == 4) searchArticle();
            else if (ch == 5) updateArticle();
            else if (ch == 6) deleteArticle();
            else if (ch == 7) sortArticles();
            else if (ch == 8) undoDelete();
            else if (ch == 9) exportCSV();
            else if (ch == 10) vivaDemo();
            else if (ch == 0) { saveToFile(); for (Article* a : articles) delete a; return 0; }
            else throw EditorialException("Invalid choice (0-10)!");
        } catch (EditorialException& e) { cout << "[EXCEPTION] " << e.what() << "\n"; }
          catch (...) { cout << "[ERROR] Unknown error!\n"; }
    }
    for (Article* a : articles) delete a;
    return 0;
}
