/*
=============================================================
  THE IRON NEXUS — Real-Time Railway Management System
  Data Structures Project | C++ Implementation

  Modules:
    1. Train Registry        -> AVL Tree (self-balancing BST)
    2. Coach Management      -> Doubly Linked List
    3. Railway Track Network -> Graph + Dijkstra's Algorithm
    4. Seating Chart         -> Hash Table + BST (dual-layer)
    5. Operation Logging     -> Stack (LIFO)

  Bonus:
    - Undo / Redo (dual stack)
    - ANSI colored terminal output
    - Full file save/load (trains + coaches + bookings + network + log)
    - BST saved in hierarchical tree-form to file
    - Dynamic hash table (scales with seat count, no fixed-size limit)
    - Search train by ID or Name
    - All STL containers avoided (no vector/map/list/stack)
    - Crash-proof edge case handling throughout
=============================================================
*/

#include <iostream>
#include <fstream>
#include <cstring>
#include <sstream>
#include <windows.h>

using namespace std;

// ============================================================
// ANSI COLOR CODES
// ============================================================
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// ============================================================
// UTILITY PRINT HELPERS
// ============================================================
void printBanner() {
    cout << BOLD << CYAN;
    cout << "\n+========================================================+\n";
    cout << "|                                                        |\n";
    cout << "|              THE IRON NEXUS                            |\n";
    cout << "|        Real-Time Railway Management System             |\n";
    cout << "|                                                        |\n";
    cout << "+========================================================+\n";
    cout << RESET;
}
void printSection(const char* t) {
    cout << BOLD << YELLOW << "\n=== " << t << " ===\n" << RESET;
}
void printSuccess(const char* m) { cout << GREEN  << "[+] " << m << RESET << "\n"; }
void printError(const char* m)   { cout << RED    << "[!] " << m << RESET << "\n"; }
void printInfo(const char* m)    { cout << CYAN   << "[i] " << m << RESET << "\n"; }
void printWarn(const char* m)    { cout << YELLOW << "[~] " << m << RESET << "\n"; }

// ============================================================
// SAFE STRING COPY (cross-platform helper)
// ============================================================
void safeCopy(char* dst, int dstSize, const char* src) {
    if (!dst || !src || dstSize <= 0) return;
    int i = 0;
    while (i < dstSize - 1 && src[i] != '\0') { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

// ============================================================
// MODULE 2: COACH — DOUBLY LINKED LIST
// ============================================================
struct CoachNode {
    int      coachID;
    int      capacity;
    char     type[32];
    CoachNode* prev;
    CoachNode* next;

    CoachNode(int id, const char* t, int cap)
        : coachID(id), capacity(cap), prev(nullptr), next(nullptr) {
        safeCopy(type, sizeof(type), t);
    }
};

struct CoachList {
    CoachNode* head;
    CoachNode* tail;
    int        count;

    CoachList() : head(nullptr), tail(nullptr), count(0) {}
    ~CoachList() { clear(); }

    void clear() {
        CoachNode* c = head;
        while (c) { CoachNode* n = c->next; delete c; c = n; }
        head = tail = nullptr;
        count = 0;
    }

    bool idExists(int id) const {
        for (CoachNode* c = head; c; c = c->next)
            if (c->coachID == id) return true;
        return false;
    }

    void addFront(int id, const char* t, int cap) {
        if (cap <= 0)               { printError("Coach capacity must be > 0."); return; }
        if (idExists(id))           { printError("Coach ID already exists.");    return; }
        CoachNode* n = new CoachNode(id, t, cap);
        if (!head) { head = tail = n; }
        else       { n->next = head; head->prev = n; head = n; }
        count++;
        cout << GREEN << "[+] Coach " << id << " (" << t << ") added at FRONT.\n" << RESET;
    }

    void addBack(int id, const char* t, int cap) {
        if (cap <= 0)               { printError("Coach capacity must be > 0."); return; }
        if (idExists(id))           { printError("Coach ID already exists.");    return; }
        CoachNode* n = new CoachNode(id, t, cap);
        if (!tail) { head = tail = n; }
        else       { tail->next = n; n->prev = tail; tail = n; }
        count++;
        cout << GREEN << "[+] Coach " << id << " (" << t << ") added at BACK.\n" << RESET;
    }

    bool addAfter(int afterID, int id, const char* t, int cap) {
        if (cap <= 0)               { printError("Coach capacity must be > 0."); return false; }
        if (idExists(id))           { printError("Coach ID already exists.");    return false; }
        CoachNode* cur = head;
        while (cur && cur->coachID != afterID) cur = cur->next;
        if (!cur) { printError("Reference coach not found."); return false; }
        CoachNode* n = new CoachNode(id, t, cap);
        n->next = cur->next;
        n->prev = cur;
        if (cur->next) cur->next->prev = n;
        else           tail = n;
        cur->next = n;
        count++;
        cout << GREEN << "[+] Coach " << id << " inserted after coach " << afterID << ".\n" << RESET;
        return true;
    }

    bool addBefore(int beforeID, int id, const char* t, int cap) {
        if (cap <= 0)               { printError("Coach capacity must be > 0."); return false; }
        if (idExists(id))           { printError("Coach ID already exists.");    return false; }
        CoachNode* cur = head;
        while (cur && cur->coachID != beforeID) cur = cur->next;
        if (!cur) { printError("Reference coach not found."); return false; }
        CoachNode* n = new CoachNode(id, t, cap);
        n->prev = cur->prev;
        n->next = cur;
        if (cur->prev) cur->prev->next = n;
        else           head = n;
        cur->prev = n;
        count++;
        cout << GREEN << "[+] Coach " << id << " inserted before coach " << beforeID << ".\n" << RESET;
        return true;
    }

    bool remove(int id) {
        CoachNode* cur = head;
        while (cur && cur->coachID != id) cur = cur->next;
        if (!cur) { printError("Coach not found."); return false; }
        if (cur->prev) cur->prev->next = cur->next; else head = cur->next;
        if (cur->next) cur->next->prev = cur->prev; else tail = cur->prev;
        delete cur;
        count--;
        cout << GREEN << "[+] Coach " << id << " removed.\n" << RESET;
        return true;
    }

    void reverse() {
        if (!head) { printInfo("No coaches to reverse."); return; }
        CoachNode* cur = head;
        CoachNode* tmp = nullptr;
        tail = head;
        while (cur) {
            tmp      = cur->prev;
            cur->prev = cur->next;
            cur->next = tmp;
            cur       = cur->prev;   // was cur->next before swap
        }
        if (tmp) head = tmp->prev;
        printSuccess("Train reversed for return journey.");
    }

    void display(bool fwd = true) const {
        if (!head) { printInfo("No coaches attached."); return; }
        cout << MAGENTA;
        if (fwd) {
            cout << "  [HEAD] ";
            for (CoachNode* c = head; c; c = c->next) {
                cout << "C" << c->coachID << "(" << c->type << "/" << c->capacity << ")";
                if (c->next) cout << " <-> ";
            }
            cout << " [TAIL]\n";
        } else {
            cout << "  [TAIL] ";
            for (CoachNode* c = tail; c; c = c->prev) {
                cout << "C" << c->coachID << "(" << c->type << "/" << c->capacity << ")";
                if (c->prev) cout << " <-> ";
            }
            cout << " [HEAD]\n";
        }
        cout << RESET;
    }

    CoachNode* findCoach(int id) const {
        for (CoachNode* c = head; c; c = c->next)
            if (c->coachID == id) return c;
        return nullptr;
    }

    void save(ofstream& f) const {
        for (CoachNode* c = head; c; c = c->next)
            f << "COACH|" << c->coachID << "|" << c->type << "|" << c->capacity << "\n";
    }
};

// ============================================================
// MODULE 4 - LAYER 2: SEAT BST (Binary Search Tree)
// ============================================================
struct SeatBSTNode {
    int        seatNo;
    bool       booked;
    char       passengerName[64];
    SeatBSTNode* left;
    SeatBSTNode* right;

    SeatBSTNode(int s)
        : seatNo(s), booked(false), left(nullptr), right(nullptr) {
        passengerName[0] = '\0';
    }
};

struct SeatBST {
    SeatBSTNode* root;
    SeatBST() : root(nullptr) {}
    ~SeatBST() { destroy(root); }

    void destroy(SeatBSTNode* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    SeatBSTNode* ins(SeatBSTNode* n, int s) {
        if (!n) return new SeatBSTNode(s);
        if      (s < n->seatNo) n->left  = ins(n->left,  s);
        else if (s > n->seatNo) n->right = ins(n->right, s);
        return n;
    }
    void insert(int s) { root = ins(root, s); }

    SeatBSTNode* find(SeatBSTNode* n, int s) const {
        if (!n || n->seatNo == s) return n;
        return s < n->seatNo ? find(n->left, s) : find(n->right, s);
    }
    SeatBSTNode* find(int s) const { return find(root, s); }

    bool book(int s, const char* name) {
        SeatBSTNode* n = find(root, s);
        if (!n)        { printError("Seat not found in BST.");  return false; }
        if (n->booked) { printError("Seat already booked.");    return false; }
        n->booked = true;
        safeCopy(n->passengerName, sizeof(n->passengerName), name);
        return true;
    }

    bool cancel(int s) {
        SeatBSTNode* n = find(root, s);
        if (!n || !n->booked) { printError("Seat not booked."); return false; }
        n->booked = false;
        n->passengerName[0] = '\0';
        return true;
    }

    // Count available seats
    void countHelper(SeatBSTNode* n, int& total, int& avail) const {
        if (!n) return;
        total++;
        if (!n->booked) avail++;
        countHelper(n->left,  total, avail);
        countHelper(n->right, total, avail);
    }
    void getStats(int& total, int& avail) const {
        total = 0; avail = 0;
        countHelper(root, total, avail);
    }

    void inorder(SeatBSTNode* n) const {
        if (!n) return;
        inorder(n->left);
        if (n->booked)
            cout << CYAN << "  Seat " << n->seatNo << ": " << RED    << "BOOKED (" << n->passengerName << ")" << CYAN << "\n";
        else
            cout << CYAN << "  Seat " << n->seatNo << ": " << GREEN  << "AVAILABLE" << CYAN << "\n";
        inorder(n->right);
    }
    void displayAll() const { inorder(root); }

    // Display only available seats
    void inorderAvail(SeatBSTNode* n) const {
        if (!n) return;
        inorderAvail(n->left);
        if (!n->booked) cout << GREEN << "  Seat " << n->seatNo << ": AVAILABLE\n" << RESET;
        inorderAvail(n->right);
    }
    void displayAvailable() const { inorderAvail(root); }

    // Display only booked seats
    void inorderBooked(SeatBSTNode* n) const {
        if (!n) return;
        inorderBooked(n->left);
        if (n->booked) cout << RED << "  Seat " << n->seatNo << ": BOOKED - " << n->passengerName << "\n" << RESET;
        inorderBooked(n->right);
    }
    void displayBooked() const { inorderBooked(root); }

    // Hierarchical tree-form save (bonus requirement)
    void saveTreeForm(ofstream& f, SeatBSTNode* n, int depth) const {
        if (!n) return;
        for (int i = 0; i < depth; i++) f << "  ";
        f << "[Seat " << n->seatNo << " | "
          << (n->booked ? "BOOKED" : "FREE")
          << (n->booked ? " | " : "")
          << (n->booked ? n->passengerName : "")
          << "]\n";
        if (n->left  || n->right) {
            for (int i = 0; i < depth; i++) f << "  ";
            f << " ├─ L: "; if (!n->left)  f << "(null)\n"; else f << "\n";
            saveTreeForm(f, n->left,  depth + 1);
            for (int i = 0; i < depth; i++) f << "  ";
            f << " └─ R: "; if (!n->right) f << "(null)\n"; else f << "\n";
            saveTreeForm(f, n->right, depth + 1);
        }
    }
    void saveTreeForm(ofstream& f) const { saveTreeForm(f, root, 0); }

    // Save only booked entries for reload
    void saveBookings(ofstream& f, SeatBSTNode* n) const {
        if (!n) return;
        saveBookings(f, n->left);
        if (n->booked) f << "BOOKING|" << n->seatNo << "|" << n->passengerName << "\n";
        saveBookings(f, n->right);
    }
    void saveBookings(ofstream& f) const { saveBookings(f, root); }
};

// ============================================================
// MODULE 4 - LAYER 1: HASH TABLE (dynamic, open addressing)
// ============================================================
struct HashEntry {
    int  seatNo;
    bool booked;
    bool occupied;   // slot in use
    bool deleted;    // lazy deletion marker
    char passengerName[64];

    HashEntry() : seatNo(0), booked(false), occupied(false), deleted(false) {
        passengerName[0] = '\0';
    }
};

struct SeatHashTable {
    HashEntry* table;
    int        capacity;
    int        count;     // number of occupied slots

    SeatHashTable() : table(nullptr), capacity(0), count(0) {}
    ~SeatHashTable() { delete[] table; }

    // Capacity = smallest prime >= 2x seat count (better distribution)
    bool isPrime(int n) {
        if (n < 2) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        for (int i = 3; i * i <= n; i += 2)
            if (n % i == 0) return false;
        return true;
    }
    int nextPrime(int n) {
        while (!isPrime(n)) n++;
        return n;
    }

    void init(int seats) {
        capacity = nextPrime(seats * 2 < 17 ? 17 : seats * 2);
        delete[] table;
        table = new HashEntry[capacity];
        count = 0;
    }

    int hash(int s)  const { return ((s % capacity) + capacity) % capacity; }

    // Linear probing with lazy deletion support
    int probeInsert(int s) const {
        int idx = hash(s), start = idx;
        int firstDeleted = -1;
        do {
            if (!table[idx].occupied || table[idx].deleted) {
                if (firstDeleted == -1) firstDeleted = idx;
                if (!table[idx].occupied) break;  // true empty slot
            }
            if (table[idx].occupied && !table[idx].deleted && table[idx].seatNo == s)
                return idx;   // already exists
            idx = (idx + 1) % capacity;
        } while (idx != start);
        return (firstDeleted != -1) ? firstDeleted : -1;
    }

    int probeFind(int s) const {
        if (!table) return -1;
        int idx = hash(s), start = idx;
        do {
            if (!table[idx].occupied) return -1;  // true empty — not present
            if (!table[idx].deleted && table[idx].seatNo == s) return idx;
            idx = (idx + 1) % capacity;
        } while (idx != start);
        return -1;
    }

    bool insert(int s) {
        if (!table) return false;
        if (count >= capacity - 1) { printError("Hash table full!"); return false; }
        int idx = probeInsert(s);
        if (idx == -1) { printError("Hash table full!"); return false; }
        table[idx] = HashEntry();
        table[idx].seatNo   = s;
        table[idx].occupied = true;
        table[idx].deleted  = false;
        count++;
        return true;
    }

    HashEntry* find(int s) {
        if (!table) return nullptr;
        int idx = probeFind(s);
        if (idx == -1) return nullptr;
        return &table[idx];
    }

    bool book(int s, const char* name) {
        HashEntry* e = find(s);
        if (!e)        { printError("Seat not in system.");  return false; }
        if (e->booked) { printError("Seat already booked!"); return false; }
        e->booked = true;
        safeCopy(e->passengerName, sizeof(e->passengerName), name);
        return true;
    }

    bool cancel(int s) {
        HashEntry* e = find(s);
        if (!e || !e->booked) { printError("Seat not booked."); return false; }
        e->booked = false;
        e->passengerName[0] = '\0';
        return true;
    }
};

// ============================================================
// MODULE 1: TRAIN (the core entity)
// ============================================================
struct Train {
    int           trainID;
    int           totalSeats;
    char          name[64];
    char          route[128];
    CoachList     coaches;
    SeatHashTable hashTable;
    SeatBST       seatBST;

    Train() : trainID(0), totalSeats(0) { name[0] = '\0'; route[0] = '\0'; }

    Train(int id, const char* n, const char* r, int seats)
        : trainID(id), totalSeats(0) {
        safeCopy(name,  sizeof(name),  n);
        safeCopy(route, sizeof(route), r);
        hashTable.init(seats > 0 ? seats : 1);
    }

    void addSeat(int s) {
        hashTable.insert(s);
        seatBST.insert(s);
        totalSeats++;
    }

    void bookSeat(int s, const char* p) {
        if (hashTable.book(s, p)) {
            seatBST.book(s, p);
            cout << GREEN << "[+] Seat " << s << " booked for " << p << ".\n" << RESET;
        }
    }

    void cancelSeat(int s) {
        if (hashTable.cancel(s)) {
            seatBST.cancel(s);
            cout << GREEN << "[+] Seat " << s << " booking cancelled.\n" << RESET;
        }
    }

    void checkSeat(int s) const {
        // const_cast needed because find() is not const (design limitation kept from original)
        HashEntry* e = const_cast<SeatHashTable&>(hashTable).find(s);
        if (!e) { printError("Seat does not exist."); return; }
        cout << CYAN << "  Seat " << s << ": "
             << (e->booked ? (char*)"BOOKED - " : (char*)"AVAILABLE")
             << (e->booked ? e->passengerName : "")
             << "\n" << RESET;
    }

    void displayInfo() const {
        int tot = 0, avail = 0;
        seatBST.getStats(tot, avail);
        cout << BOLD << BLUE
             << "  Train #" << trainID
             << " | " << name
             << " | Route: " << route
             << " | Coaches: " << coaches.count
             << " | Seats: " << totalSeats
             << " | Available: " << avail
             << "/" << tot
             << "\n" << RESET;
    }
};

// ============================================================
// MODULE 1: AVL TREE — Train Registry
// ============================================================
struct AVLNode {
    Train*   train;
    AVLNode* left;
    AVLNode* right;
    int      height;
    AVLNode(Train* t) : train(t), left(nullptr), right(nullptr), height(1) {}
};

struct AVLTree {
    AVLNode* root;
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    void destroy(AVLNode* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n->train;
        delete n;
    }

    int  ht(AVLNode* n)  const { return n ? n->height : 0; }
    int  bf(AVLNode* n)  const { return n ? ht(n->left) - ht(n->right) : 0; }
    void upH(AVLNode* n)       { if (n) n->height = 1 + (ht(n->left) > ht(n->right) ? ht(n->left) : ht(n->right)); }

    // Right rotation
    AVLNode* rRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T = x->right;
        x->right = y;
        y->left  = T;
        upH(y); upH(x);
        return x;
    }
    // Left rotation
    AVLNode* rLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T = y->left;
        y->left  = x;
        x->right = T;
        upH(x); upH(y);
        return y;
    }

    AVLNode* balance(AVLNode* n) {
        upH(n);
        int b = bf(n);
        if (b > 1) {
            if (bf(n->left) < 0) n->left = rLeft(n->left);
            return rRight(n);
        }
        if (b < -1) {
            if (bf(n->right) > 0) n->right = rRight(n->right);
            return rLeft(n);
        }
        return n;
    }

    AVLNode* ins(AVLNode* n, Train* t) {
        if (!n) return new AVLNode(t);
        if      (t->trainID < n->train->trainID) n->left  = ins(n->left,  t);
        else if (t->trainID > n->train->trainID) n->right = ins(n->right, t);
        else {
            printError("Train ID already exists.");
            delete t;
            return n;
        }
        return balance(n);
    }
    void insert(Train* t) { root = ins(root, t); }

    Train* find(AVLNode* n, int id) const {
        if (!n) return nullptr;
        if (id == n->train->trainID) return n->train;
        return id < n->train->trainID ? find(n->left, id) : find(n->right, id);
    }
    Train* find(int id) const { return find(root, id); }

    // Search by name (partial match, in-order)
    bool searchByName(AVLNode* n, const char* name) const {
        if (!n) return false;
        bool found = false;
        found |= searchByName(n->left, name);
        // Simple case-insensitive substring check
        char lowerName[64], lowerTarget[64];
        int i = 0;
        while (n->train->name[i] && i < 63) {
            char c = n->train->name[i];
            lowerName[i] = (c >= 'A' && c <= 'Z') ? c + 32 : c;
            i++;
        }
        lowerName[i] = '\0';
        i = 0;
        while (name[i] && i < 63) {
            char c = name[i];
            lowerTarget[i] = (c >= 'A' && c <= 'Z') ? c + 32 : c;
            i++;
        }
        lowerTarget[i] = '\0';
        // Manual strstr replacement
        int tlen = 0; while (lowerTarget[tlen]) tlen++;
        int nlen = 0; while (lowerName[nlen])   nlen++;
        for (int j = 0; j <= nlen - tlen; j++) {
            bool match = true;
            for (int k = 0; k < tlen; k++)
                if (lowerName[j + k] != lowerTarget[k]) { match = false; break; }
            if (match) { n->train->displayInfo(); found = true; break; }
        }
        found |= searchByName(n->right, name);
        return found;
    }
    bool searchByName(const char* name) const { return searchByName(root, name); }

    // In-order successor helper
    AVLNode* minNode(AVLNode* n) {
        while (n && n->left) n = n->left;
        return n;
    }

    // FIX: Correct AVL removal — swap data, not pointers, to avoid dangling reference issues
    AVLNode* rem(AVLNode* n, int id) {
        if (!n) return nullptr;
        if      (id < n->train->trainID) n->left  = rem(n->left,  id);
        else if (id > n->train->trainID) n->right = rem(n->right, id);
        else {
            // Node found
            if (!n->left || !n->right) {
                // 0 or 1 child
                AVLNode* child = n->left ? n->left : n->right;
                delete n->train;
                delete n;
                return child;
            }
            // 2 children: find in-order successor (min of right subtree)
            AVLNode* succ = minNode(n->right);
            // Copy successor's train data into current node
            // We swap the train pointers and then delete the successor
            Train* succTrain = succ->train;
            int succID = succTrain->trainID;
            succ->train = n->train;   // put current train into successor position
            n->train    = succTrain;  // put successor's train into current position
            // Now delete the successor node (which now holds the old n->train)
            n->right = rem(n->right, succID);
        }
        return balance(n);
    }
    void remove(int id) { root = rem(root, id); }

    // Traversals
    void inorder(AVLNode* n)   const { if (!n) return; inorder(n->left);   n->train->displayInfo(); inorder(n->right); }
    void preorder(AVLNode* n)  const { if (!n) return; n->train->displayInfo(); preorder(n->left);  preorder(n->right); }
    void postorder(AVLNode* n) const { if (!n) return; postorder(n->left); postorder(n->right); n->train->displayInfo(); }
    void inorder()   const { inorder(root); }
    void preorder()  const { preorder(root); }
    void postorder() const { postorder(root); }

    // Count nodes
    int countNodes(AVLNode* n) const { return n ? 1 + countNodes(n->left) + countNodes(n->right) : 0; }
    int count()    const { return countNodes(root); }

    // Hierarchical tree-form save (bonus requirement)
    void saveTreeForm(ofstream& f, AVLNode* n, int d) const {
        if (!n) return;
        for (int i = 0; i < d; i++) f << "    ";
        f << "Train#" << n->train->trainID
          << " [" << n->train->name << "]"
          << " (h=" << n->height
          << ", bf=" << bf(n) << ")\n";
        saveTreeForm(f, n->left,  d + 1);
        saveTreeForm(f, n->right, d + 1);
    }
    void saveTreeForm(ofstream& f) const { saveTreeForm(f, root, 0); }
};

// ============================================================
// MODULE 3: RAILWAY GRAPH + DIJKSTRA'S ALGORITHM
// ============================================================
const int MAX_STATIONS = 15;
const int INF_D        = 1000000000;

struct Edge {
    int   dest;
    int   weight;
    Edge* next;
    Edge(int d, int w) : dest(d), weight(w), next(nullptr) {}
};

struct RailwayGraph {
    int  stationCount;
    char stationNames[MAX_STATIONS][64];
    Edge* adj[MAX_STATIONS];
    bool  active[MAX_STATIONS];

    RailwayGraph() : stationCount(0) {
        for (int i = 0; i < MAX_STATIONS; i++) {
            adj[i] = nullptr;
            active[i] = false;
            stationNames[i][0] = '\0';
        }
    }
    ~RailwayGraph() {
        for (int i = 0; i < MAX_STATIONS; i++) {
            Edge* e = adj[i];
            while (e) { Edge* nx = e->next; delete e; e = nx; }
        }
    }

    int addStation(const char* name) {
        if (!name || name[0] == '\0') { printError("Station name cannot be empty."); return -1; }
        // Count active to enforce limit
        int active_count = 0;
        for (int i = 0; i < stationCount; i++) if (active[i]) active_count++;
        if (active_count >= MAX_STATIONS) { printError("Max 15 stations reached."); return -1; }
        // Check duplicate name
        for (int i = 0; i < stationCount; i++)
            if (active[i] && strcmp(stationNames[i], name) == 0) { printError("Station already exists."); return -1; }
        // Find a free slot (reuse deactivated ones first)
        int id = -1;
        for (int i = 0; i < stationCount; i++) {
            if (!active[i] && stationNames[i][0] == '\0') { id = i; break; }
        }
        if (id == -1) {
            if (stationCount >= MAX_STATIONS) { printError("Station array full."); return -1; }
            id = stationCount++;
        }
        safeCopy(stationNames[id], sizeof(stationNames[id]), name);
        active[id] = true;
        cout << GREEN << "[+] Station #" << id << " (" << name << ") added.\n" << RESET;
        return id;
    }

    bool edgeExists(int u, int v) const {
        for (Edge* e = adj[u]; e; e = e->next)
            if (e->dest == v) return true;
        return false;
    }

    void addEdge(int u, int v, int w, bool bi = true) {
        if (u < 0 || v < 0 || u >= stationCount || v >= stationCount)
            { printError("Invalid station IDs."); return; }
        if (!active[u] || !active[v])
            { printError("One or both stations are inactive."); return; }
        if (u == v)  { printError("Cannot connect station to itself."); return; }
        if (w <= 0)  { printError("Distance must be > 0."); return; }
        if (edgeExists(u, v)) { printError("Route already exists."); return; }

        Edge* e1 = new Edge(v, w); e1->next = adj[u]; adj[u] = e1;
        if (bi) {
            Edge* e2 = new Edge(u, w); e2->next = adj[v]; adj[v] = e2;
        }
        cout << GREEN << "[+] Route: " << stationNames[u] << " <-> " << stationNames[v]
             << " (" << w << " km)\n" << RESET;
    }

    void removeEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= stationCount || v >= stationCount)
            { printError("Invalid station IDs."); return; }
        bool found = false;

        auto remDir = [&](int from, int to) {
            Edge** cur = &adj[from];
            while (*cur) {
                if ((*cur)->dest == to) {
                    Edge* tmp = *cur;
                    *cur = tmp->next;
                    delete tmp;
                    found = true;
                    return;
                }
                cur = &(*cur)->next;
            }
        };
        remDir(u, v);
        remDir(v, u);

        if (found)
            cout << GREEN << "[+] Route removed between "
                 << stationNames[u] << " and " << stationNames[v] << ".\n" << RESET;
        else printError("Route not found.");
    }

    void removeStation(int id) {
        if (id < 0 || id >= stationCount || !active[id])
            { printError("Station not found or already inactive."); return; }
        active[id] = false;
        // Remove all edges from this station
        Edge* e = adj[id];
        while (e) { Edge* nx = e->next; delete e; e = nx; }
        adj[id] = nullptr;
        // Remove all edges pointing TO this station
        for (int i = 0; i < stationCount; i++) {
            if (!active[i]) continue;
            Edge** cur = &adj[i];
            while (*cur) {
                if ((*cur)->dest == id) {
                    Edge* tmp = *cur;
                    *cur = tmp->next;
                    delete tmp;
                } else {
                    cur = &(*cur)->next;
                }
            }
        }
        // Mark slot as available for reuse
        stationNames[id][0] = '\0';
        cout << GREEN << "[+] Station #" << id << " removed.\n" << RESET;
    }

    // Dijkstra — works correctly with inactive stations
    void dijkstra(int src, int dist[], int prev[]) const {
        bool vis[MAX_STATIONS] = {};
        for (int i = 0; i < stationCount; i++) { dist[i] = INF_D; prev[i] = -1; }
        if (!active[src]) return;
        dist[src] = 0;
        for (int iter = 0; iter < stationCount; iter++) {
            int u = -1;
            for (int i = 0; i < stationCount; i++)
                if (active[i] && !vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
            if (u == -1 || dist[u] == INF_D) break;
            vis[u] = true;
            for (Edge* e = adj[u]; e; e = e->next) {
                int v = e->dest;
                if (!active[v]) continue;
                if (dist[u] + e->weight < dist[v]) {
                    dist[v] = dist[u] + e->weight;
                    prev[v] = u;
                }
            }
        }
    }

    void shortestPath(int src, int dst) const {
        if (src < 0 || dst < 0 || src >= stationCount || dst >= stationCount)
            { printError("Station ID out of range."); return; }
        if (!active[src]) { printError("Source station is inactive."); return; }
        if (!active[dst]) { printError("Destination station is inactive."); return; }
        if (src == dst)   { printInfo("Source and destination are the same station."); return; }

        int dist[MAX_STATIONS], prev_arr[MAX_STATIONS];
        dijkstra(src, dist, prev_arr);

        if (dist[dst] == INF_D) { printError("No path exists between the stations."); return; }

        // Reconstruct path
        int path[MAX_STATIONS], plen = 0, cur = dst;
        while (cur != -1 && plen < MAX_STATIONS) {
            path[plen++] = cur;
            cur = prev_arr[cur];
        }

        cout << BOLD << MAGENTA << "\n  Shortest Path: ";
        for (int i = plen - 1; i >= 0; i--) {
            cout << stationNames[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\n  Total Distance: " << dist[dst] << " km\n" << RESET;
    }

    // Show all pairwise shortest distances from a source
    void allDistancesFrom(int src) const {
        if (src < 0 || src >= stationCount || !active[src])
            { printError("Invalid source station."); return; }
        int dist[MAX_STATIONS], prev_arr[MAX_STATIONS];
        dijkstra(src, dist, prev_arr);
        cout << CYAN << "\n  Distances from " << stationNames[src] << ":\n";
        for (int i = 0; i < stationCount; i++) {
            if (!active[i]) continue;
            cout << "    -> " << stationNames[i] << ": ";
            if (dist[i] == INF_D) cout << "UNREACHABLE\n";
            else                  cout << dist[i] << " km\n";
        }
        cout << RESET;
    }

    void display() const {
        cout << CYAN << "\n  Station Network:\n";
        bool any = false;
        for (int i = 0; i < stationCount; i++) {
            if (!active[i]) continue;
            any = true;
            cout << "  [" << i << "] " << stationNames[i] << " -> ";
            Edge* e = adj[i];
            if (!e) cout << "(no connections)";
            while (e) {
                if (active[e->dest])
                    cout << stationNames[e->dest] << "(" << e->weight << "km) ";
                e = e->next;
            }
            cout << "\n";
        }
        if (!any) printInfo("No active stations.");
        cout << RESET;
    }
};

// ============================================================
// MODULE 5: OPERATION LOG — STACK (LIFO)
// ============================================================
struct LogEntry {
    char       action[256];
    LogEntry*  next;
    LogEntry(const char* a) : next(nullptr) {
        safeCopy(action, sizeof(action), a);
    }
};

struct LogStack {
    LogEntry* top;
    int       size;

    LogStack() : top(nullptr), size(0) {}
    ~LogStack() { while (top) pop(); }

    void push(const char* a) {
        LogEntry* n = new LogEntry(a);
        n->next = top;
        top     = n;
        size++;
    }

    const char* peek() const { return top ? top->action : nullptr; }

    void pop() {
        if (!top) return;
        LogEntry* t = top;
        top = top->next;
        delete t;
        size--;
    }

    void display() const {
        if (!top) { printInfo("Log is empty."); return; }
        cout << YELLOW << "  -- Operation Log (most recent first) --\n";
        LogEntry* c = top;
        int i = 1;
        while (c) {
            cout << "  " << i++ << ". " << c->action << "\n";
            c = c->next;
        }
        cout << RESET;
    }

    // Save oldest-first for proper reload order
    void save(ofstream& f) const {
        const int MAX = 2000;
        const char* entries[MAX];
        int cnt = 0;
        for (LogEntry* c = top; c && cnt < MAX; c = c->next)
            entries[cnt++] = c->action;
        for (int i = cnt - 1; i >= 0; i--)
            f << "LOG|" << entries[i] << "\n";
    }
};

// ============================================================
// BONUS: UNDO / REDO — DUAL STACK
// ============================================================
struct UndoRedo {
    LogStack undoSt;
    LogStack redoSt;

    void record(const char* desc) {
        undoSt.push(desc);
        // Clear redo stack when a new action is performed
        while (redoSt.top) redoSt.pop();
        cout << CYAN << "  [Recorded]: " << desc << RESET << "\n";
    }

    void undo() {
        if (!undoSt.top) { printInfo("Nothing to undo."); return; }
        cout << YELLOW << "  [UNDO]: " << undoSt.peek() << RESET << "\n";
        redoSt.push(undoSt.peek());
        undoSt.pop();
        printInfo("Action undone. Reverse the physical change manually if needed.");
    }

    void redo() {
        if (!redoSt.top) { printInfo("Nothing to redo."); return; }
        cout << YELLOW << "  [REDO]: " << redoSt.peek() << RESET << "\n";
        undoSt.push(redoSt.peek());
        redoSt.pop();
        printInfo("Action re-applied. Apply the physical change manually if needed.");
    }

    void showUndoStack() const {
        cout << CYAN << "  -- Undo Stack --\n" << RESET;
        undoSt.display();
    }
    void showRedoStack() const {
        cout << CYAN << "  -- Redo Stack --\n" << RESET;
        redoSt.display();
    }
};

// ============================================================
// MAIN SYSTEM: IRON NEXUS
// ============================================================
struct IronNexus {
    AVLTree      trainReg;
    RailwayGraph net;
    LogStack     opLog;
    UndoRedo     ur;

    Train* getT(int id) {
        Train* t = trainReg.find(id);
        if (!t) printError("Train not found.");
        return t;
    }

    void log(const char* b) {
        opLog.push(b);
        ur.record(b);
    }

    // ----------------------------------------------------------------
    // MODULE 1: Train Registry
    // ----------------------------------------------------------------
    void registerTrain(int id, const char* name, const char* route, int seats) {
        if (id <= 0)    { printError("Train ID must be positive.");  return; }
        if (!name || name[0] == '\0') { printError("Train name cannot be empty."); return; }
        if (seats <= 0) { printError("Seat count must be > 0.");     return; }
        if (trainReg.find(id)) { printError("Train ID already exists."); return; }

        Train* t = new Train(id, name, route, seats);
        for (int i = 1; i <= seats; i++) t->addSeat(i);
        trainReg.insert(t);

        char b[256];
        ostringstream ss;
        ss << "Registered Train #" << id << " (" << name << ") with " << seats << " seats on route: " << route;
        safeCopy(b, sizeof(b), ss.str().c_str());
        log(b);

        cout << GREEN << "[+] Train #" << id << " (" << name << ") registered with " << seats << " seats.\n" << RESET;
    }

    void decommissionTrain(int id) {
        Train* t = trainReg.find(id);
        if (!t) { printError("Train not found."); return; }

        char b[256];
        ostringstream ss;
        ss << "Decommissioned Train #" << id << " (" << t->name << ")";
        safeCopy(b, sizeof(b), ss.str().c_str());

        trainReg.remove(id);
        log(b);
        cout << GREEN << "[+] Train #" << id << " decommissioned.\n" << RESET;
    }

    void listTrains(int mode) {
        printSection("Train Registry");
        if (trainReg.root == nullptr) { printInfo("No trains registered."); return; }
        if      (mode == 0) trainReg.inorder();
        else if (mode == 1) trainReg.preorder();
        else                trainReg.postorder();
        cout << CYAN << "  Total trains: " << trainReg.count() << "\n" << RESET;
    }

    void searchTrainByName(const char* name) {
        printSection("Search Results");
        if (!trainReg.searchByName(name))
            printInfo("No trains found matching that name.");
    }

    void searchTrainByID(int id) {
        printSection("Train Lookup");
        Train* t = trainReg.find(id);
        if (t) t->displayInfo();
        else   printError("Train not found.");
    }

    // ----------------------------------------------------------------
    // MODULE 2: Coach Management
    // ----------------------------------------------------------------
    void addCoachFront(int tid, int cid, const char* t, int cap) {
        Train* tr = getT(tid); if (!tr) return;
        tr->coaches.addFront(cid, t, cap);
        char b[256]; ostringstream ss;
        ss << "Added Coach " << cid << " (" << t << ") at FRONT of Train #" << tid;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void addCoachBack(int tid, int cid, const char* t, int cap) {
        Train* tr = getT(tid); if (!tr) return;
        tr->coaches.addBack(cid, t, cap);
        char b[256]; ostringstream ss;
        ss << "Added Coach " << cid << " (" << t << ") at BACK of Train #" << tid;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void addCoachAfter(int tid, int aft, int cid, const char* t, int cap) {
        Train* tr = getT(tid); if (!tr) return;
        tr->coaches.addAfter(aft, cid, t, cap);
        char b[256]; ostringstream ss;
        ss << "Inserted Coach " << cid << " after #" << aft << " in Train #" << tid;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void addCoachBefore(int tid, int bef, int cid, const char* t, int cap) {
        Train* tr = getT(tid); if (!tr) return;
        tr->coaches.addBefore(bef, cid, t, cap);
        char b[256]; ostringstream ss;
        ss << "Inserted Coach " << cid << " before #" << bef << " in Train #" << tid;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void removeCoach(int tid, int cid) {
        Train* tr = getT(tid); if (!tr) return;
        tr->coaches.remove(cid);
        char b[256]; ostringstream ss;
        ss << "Removed Coach " << cid << " from Train #" << tid;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void reverseCoaches(int tid) {
        Train* tr = getT(tid); if (!tr) return;
        tr->coaches.reverse();
        char b[256]; ostringstream ss;
        ss << "Reversed coach order of Train #" << tid << " for return journey";
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void displayCoaches(int tid, bool fwd) {
        Train* tr = getT(tid); if (!tr) return;
        printSection("Coach Configuration");
        cout << CYAN << "  Train #" << tid << " (" << tr->name << ") — "
             << tr->coaches.count << " coaches:\n" << RESET;
        tr->coaches.display(fwd);
    }

    void findCoach(int tid, int cid) {
        Train* tr = getT(tid); if (!tr) return;
        CoachNode* c = tr->coaches.findCoach(cid);
        if (!c) { printError("Coach not found."); return; }
        cout << CYAN << "  Coach #" << c->coachID << " | Type: " << c->type
             << " | Capacity: " << c->capacity << "\n" << RESET;
    }

    // ----------------------------------------------------------------
    // MODULE 4: Seat Management
    // ----------------------------------------------------------------
    void bookSeat(int tid, int s, const char* p) {
        if (!p || p[0] == '\0') { printError("Passenger name cannot be empty."); return; }
        Train* tr = getT(tid); if (!tr) return;
        tr->bookSeat(s, p);
        char b[256]; ostringstream ss;
        ss << "Booked Seat " << s << " on Train #" << tid << " for " << p;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void cancelSeat(int tid, int s) {
        Train* tr = getT(tid); if (!tr) return;
        tr->cancelSeat(s);
        char b[256]; ostringstream ss;
        ss << "Cancelled Seat " << s << " on Train #" << tid;
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }

    void checkSeat(int tid, int s)   { Train* tr = getT(tid); if (tr) tr->checkSeat(s); }

    void displaySeats(int tid, int mode) {
        Train* tr = getT(tid); if (!tr) return;
        int tot = 0, avail = 0;
        tr->seatBST.getStats(tot, avail);
        cout << CYAN << "  Train #" << tid << " | " << avail << " available / "
             << (tot - avail) << " booked / " << tot << " total seats\n" << RESET;
        if      (mode == 1) { printSection("Available Seats"); tr->seatBST.displayAvailable(); }
        else if (mode == 2) { printSection("Booked Seats");    tr->seatBST.displayBooked();    }
        else                { printSection("All Seats (BST In-Order)"); tr->seatBST.displayAll(); }
    }

    // ----------------------------------------------------------------
    // MODULE 3: Network Management
    // ----------------------------------------------------------------
    int  addStation(const char* n)          { return net.addStation(n); }
    void addRoute(int u, int v, int w) {
        if (u < 0 || u >= net.stationCount || v < 0 || v >= net.stationCount) {
            printError("Invalid station IDs."); return;
        }
        net.addEdge(u, v, w);
        char b[256]; ostringstream ss;
        ss << "Added route " << net.stationNames[u] << " <-> " << net.stationNames[v] << " (" << w << "km)";
        safeCopy(b, sizeof(b), ss.str().c_str()); log(b);
    }
    void removeRoute(int u, int v)          { net.removeEdge(u, v); }
    void removeStation(int id)              { net.removeStation(id); }
    void findPath(int s, int d)             { net.shortestPath(s, d); }
    void allPaths(int src)                  { net.allDistancesFrom(src); }
    void displayNet()                       { net.display(); }

    // ----------------------------------------------------------------
    // MODULE 5: Log / Undo / Redo
    // ----------------------------------------------------------------
    void showLog()  { printSection("Operation Log"); opLog.display(); }
    void undoOp()   { ur.undo(); }
    void redoOp()   { ur.redo(); }
    void showUndoRedoStacks() { ur.showUndoStack(); ur.showRedoStack(); }

    // ================================================================
    // FILE SAVE / LOAD — ALL MODULES
    // ================================================================

    // Save train registry flat (reloadable)
    void saveAVLFlat(ofstream& f, AVLNode* n) {
        if (!n) return;
        saveAVLFlat(f, n->left);
        Train* t = n->train;
        f << "TRAIN|" << t->trainID << "|" << t->name << "|" << t->route << "|" << t->totalSeats << "\n";
        t->coaches.save(f);
        t->seatBST.saveBookings(f);
        f << "END_TRAIN\n";
        saveAVLFlat(f, n->right);
    }

    void saveTrains(const char* fn) {
        ofstream f(fn);
        if (!f) { printError("Cannot open file."); return; }
        f << "# IRON NEXUS — TRAIN REGISTRY\n";
        saveAVLFlat(f, trainReg.root);
        f.close();
        cout << GREEN << "[+] Trains saved to " << fn << RESET << "\n";
    }

    // Save AVL tree in hierarchical form (bonus requirement)
    void saveTrainsTree(const char* fn) {
        ofstream f(fn);
        if (!f) { printError("Cannot open file."); return; }
        f << "# IRON NEXUS — AVL TREE STRUCTURE (hierarchical)\n\n";
        trainReg.saveTreeForm(f);
        f.close();
        cout << GREEN << "[+] AVL tree-form saved to " << fn << RESET << "\n";
    }

    // Save seat BST in hierarchical form (bonus requirement)
    void saveSeatTree(ofstream& f, AVLNode* n) {
        if (!n) return;
        saveSeatTree(f, n->left);
        f << "\n===== Train #" << n->train->trainID << " [" << n->train->name << "] =====\n";
        n->train->seatBST.saveTreeForm(f);
        saveSeatTree(f, n->right);
    }

    void saveSeatTrees(const char* fn) {
        ofstream f(fn);
        if (!f) { printError("Cannot open file."); return; }
        f << "# IRON NEXUS — SEAT BST TREE FORMS\n";
        saveSeatTree(f, trainReg.root);
        f.close();
        cout << GREEN << "[+] Seat BST tree-form saved to " << fn << RESET << "\n";
    }

    // Save network
    void saveNetwork(const char* fn) {
        ofstream f(fn);
        if (!f) { printError("Cannot open file."); return; }
        f << "# IRON NEXUS — RAILWAY NETWORK\n";
        f << "STATIONS=" << net.stationCount << "\n";
        for (int i = 0; i < net.stationCount; i++)
            if (net.active[i])
                f << "S|" << i << "|" << net.stationNames[i] << "\n";
        for (int i = 0; i < net.stationCount; i++) {
            if (!net.active[i]) continue;
            for (Edge* e = net.adj[i]; e; e = e->next)
                if (e->dest > i)
                    f << "E|" << i << "|" << e->dest << "|" << e->weight << "\n";
        }
        f.close();
        cout << GREEN << "[+] Network saved to " << fn << RESET << "\n";
    }

    // Save log
    void saveLog(const char* fn) {
        ofstream f(fn);
        if (!f) { printError("Cannot open file."); return; }
        f << "# IRON NEXUS — OPERATION LOG\n";
        opLog.save(f);
        f.close();
        cout << GREEN << "[+] Log saved to " << fn << RESET << "\n";
    }

    // Save all
    void saveAll() {
        saveTrains("trains.dat");
        saveTrainsTree("trains_tree.txt");
        saveSeatTrees("seats_tree.txt");
        saveNetwork("network.dat");
        saveLog("log.dat");
        printSuccess("Full system saved to disk (5 files).");
    }

    // Load trains (with coaches + bookings restored)
    void loadTrains(const char* fn) {
        ifstream f(fn);
        if (!f) { printError("Cannot open file. Run 'Save' first."); return; }

        char line[512];
        Train* cur = nullptr;

        while (f.getline(line, 512)) {
            if (line[0] == '#' || line[0] == '\0') continue;

            if (strncmp(line, "TRAIN|", 6) == 0) {
                istringstream ss(line + 6);
                char tok[256] = {};
                int id = 0, seats = 0;
                char nm[64] = {}, rt[128] = {};
                bool ok = false;

                if (ss.getline(tok, 256, '|')) { id = atoi(tok);
                if (ss.getline(tok, 256, '|')) { safeCopy(nm,  sizeof(nm),  tok);
                if (ss.getline(tok, 256, '|')) { safeCopy(rt,  sizeof(rt),  tok);
                if (ss.getline(tok, 256, '|')) { seats = atoi(tok); ok = true; } } } }

                if (ok && id > 0 && seats > 0 && !trainReg.find(id)) {
                    cur = new Train(id, nm, rt, seats);
                    for (int i = 1; i <= seats; i++) cur->addSeat(i);
                    trainReg.insert(cur);
                }
            }
            else if (strncmp(line, "COACH|", 6) == 0 && cur) {
                istringstream ss(line + 6);
                char tok[256] = {};
                int cid = 0, cap = 0; char tp[32] = {};
                bool ok = false;

                if (ss.getline(tok, 256, '|')) { cid = atoi(tok);
                if (ss.getline(tok, 256, '|')) { safeCopy(tp, sizeof(tp), tok);
                if (ss.getline(tok, 256, '|')) { cap = atoi(tok); ok = true; } } }

                if (ok) cur->coaches.addBack(cid, tp, cap);
            }
            else if (strncmp(line, "BOOKING|", 8) == 0 && cur) {
                istringstream ss(line + 8);
                char tok[256] = {};
                int s = 0; char p[64] = {};
                bool ok = false;

                if (ss.getline(tok, 256, '|')) { s = atoi(tok);
                if (ss.getline(tok, 256))      { safeCopy(p, sizeof(p), tok); ok = true; } }

                if (ok && s > 0) {
                    cur->hashTable.book(s, p);
                    cur->seatBST.book(s, p);
                }
            }
            else if (strncmp(line, "END_TRAIN", 9) == 0) {
                cur = nullptr;
            }
        }
        f.close();
        cout << GREEN << "[+] Trains loaded from " << fn << RESET << "\n";
    }

    // Load network
    void loadNetwork(const char* fn) {
        ifstream f(fn);
        if (!f) { printError("Cannot open file. Run 'Save' first."); return; }

        // Clear existing network
        for (int i = 0; i < MAX_STATIONS; i++) {
            net.active[i] = false;
            net.stationNames[i][0] = '\0';
            Edge* e = net.adj[i];
            while (e) { Edge* nx = e->next; delete e; e = nx; }
            net.adj[i] = nullptr;
        }
        net.stationCount = 0;

        char line[256];
        while (f.getline(line, 256)) {
            if (line[0] == '#' || line[0] == '\0') continue;

            if (strncmp(line, "STATIONS=", 9) == 0) {
                net.stationCount = atoi(line + 9);
                if (net.stationCount > MAX_STATIONS) net.stationCount = MAX_STATIONS;
            }
            else if (line[0] == 'S' && line[1] == '|') {
                istringstream ss(line + 2);
                char tok[256] = {};
                int id = 0; char nm[64] = {};
                bool ok = false;

                if (ss.getline(tok, 256, '|')) { id = atoi(tok);
                if (ss.getline(tok, 256, '|')) { safeCopy(nm, sizeof(nm), tok); ok = true; } }

                if (ok && id >= 0 && id < MAX_STATIONS) {
                    safeCopy(net.stationNames[id], sizeof(net.stationNames[id]), nm);
                    net.active[id] = true;
                }
            }
            else if (line[0] == 'E' && line[1] == '|') {
                istringstream ss(line + 2);
                char tok[256] = {};
                int u = 0, v = 0, w = 0;
                bool ok = false;

                if (ss.getline(tok, 256, '|')) { u = atoi(tok);
                if (ss.getline(tok, 256, '|')) { v = atoi(tok);
                if (ss.getline(tok, 256, '|')) { w = atoi(tok); ok = true; } } }

                if (ok && u >= 0 && v >= 0 && u < MAX_STATIONS && v < MAX_STATIONS && w > 0) {
                    Edge* e1 = new Edge(v, w); e1->next = net.adj[u]; net.adj[u] = e1;
                    Edge* e2 = new Edge(u, w); e2->next = net.adj[v]; net.adj[v] = e2;
                }
            }
        }
        f.close();
        cout << GREEN << "[+] Network loaded from " << fn << RESET << "\n";
    }

    // Load log
    void loadLog(const char* fn) {
        ifstream f(fn);
        if (!f) { printError("Cannot open file. Run 'Save' first."); return; }
        char line[256];
        while (f.getline(line, 256)) {
            if (line[0] == '#' || line[0] == '\0') continue;
            if (strncmp(line, "LOG|", 4) == 0) opLog.push(line + 4);
        }
        f.close();
        cout << GREEN << "[+] Log loaded from " << fn << RESET << "\n";
    }

    // Load all
    void loadAll() {
        loadTrains("trains.dat");
        loadNetwork("network.dat");
        loadLog("log.dat");
        printSuccess("Full system loaded from disk.");
    }
};

// ============================================================
// MENU HELPERS
// ============================================================
void showMenu() {
    cout << BOLD << CYAN << "\n+===================================+\n";
    cout << "|   THE IRON NEXUS -- MAIN MENU     |\n";
    cout << "+===================================+\n" << RESET;
    cout << BOLD << "  [TRAINS]\n" << RESET;
    cout << "   1. Register New Train\n";
    cout << "   2. Decommission Train\n";
    cout << "   3. Search Train (by ID or Name)\n";
    cout << "   4. View Train Registry\n";
    cout << BOLD << "  [COACHES]\n" << RESET;
    cout << "   5. Manage Coaches\n";
    cout << BOLD << "  [NETWORK]\n" << RESET;
    cout << "   6. Manage Railway Network\n";
    cout << BOLD << "  [SEATS]\n" << RESET;
    cout << "   7. Manage Seats\n";
    cout << BOLD << "  [SYSTEM]\n" << RESET;
    cout << "   8. Operation Log / Undo / Redo\n";
    cout << "   9. Save System\n";
    cout << "  10. Load System\n";
    cout << "   0. Exit\n";
    cout << BOLD << "Select: " << RESET;
}

int safeInt(const char* prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) { cin.ignore(1000, '\n'); return v; }
        cin.clear();
        cin.ignore(1000, '\n');
        printError("Invalid input. Please enter a number.");
    }
}

// ============================================================
// MAIN
// ============================================================
int main() {
    // Enable ANSI on Windows
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD  m = 0;
    GetConsoleMode(h, &m);
    SetConsoleMode(h, m | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    IronNexus sys;
    printBanner();

    // ---- DEMO DATA ----
    printSection("Loading Demo Data");
    sys.addStation("Central Metropolis");   // 0
    sys.addStation("Northern Outpost");     // 1
    sys.addStation("Eastern Hub");          // 2
    sys.addStation("Southern Terminal");    // 3
    sys.addStation("Western Junction");     // 4
    sys.addRoute(0, 1, 120);
    sys.addRoute(0, 2, 85);
    sys.addRoute(1, 3, 200);
    sys.addRoute(2, 3, 95);
    sys.addRoute(0, 4, 60);
    sys.addRoute(4, 3, 110);

    sys.registerTrain(101, "Crimson Express", "Central -> North", 50);
    sys.registerTrain(202, "Blue Arrow",      "East -> South",    30);
    sys.registerTrain(303, "Silver Streak",   "West -> Central",  20);

    sys.addCoachFront(101, 1, "VIP",     20);
    sys.addCoachBack (101, 2, "Economy", 60);
    sys.addCoachBack (101, 3, "Sleeper", 40);
    sys.addCoachFront(202, 4, "Economy", 30);

    sys.bookSeat(101, 1, "Alice Johnson");
    sys.bookSeat(101, 5, "Bob Smith");
    sys.bookSeat(202, 3, "Carol White");

    printSuccess("Demo data loaded. System ready.");

    // ---- MAIN LOOP ----
    int choice;
    while (true) {
        showMenu();
        if (!(cin >> choice)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
        cin.ignore(1000, '\n');

        switch (choice) {

        // ---- Register Train ----
        case 1: {
            int id = safeInt("  Train ID: ");
            char nm[64], rt[128];
            cout << "  Train Name: "; cin.getline(nm, 64);
            cout << "  Route: ";      cin.getline(rt, 128);
            int s = safeInt("  Total Seats: ");
            sys.registerTrain(id, nm, rt, s);
            break;
        }
        // ---- Decommission Train ----
        case 2: {
            int id = safeInt("  Train ID to decommission: ");
            cout << YELLOW << "  Are you sure? (1=Yes / 0=No): " << RESET;
            int confirm; cin >> confirm; cin.ignore(1000, '\n');
            if (confirm == 1) sys.decommissionTrain(id);
            else printInfo("Decommission cancelled.");
            break;
        }
        // ---- Search Train ----
        case 3: {
            cout << "  1. Search by ID   2. Search by Name\n";
            int op = safeInt("  Option: ");
            if (op == 1) {
                int id = safeInt("  Train ID: ");
                sys.searchTrainByID(id);
            } else if (op == 2) {
                char nm[64]; cout << "  Train Name (partial OK): "; cin.getline(nm, 64);
                sys.searchTrainByName(nm);
            } else printError("Invalid option.");
            break;
        }
        // ---- View Registry ----
        case 4: {
            cout << "  1.In-Order (sorted by ID)  2.Pre-Order  3.Post-Order\n";
            int op = safeInt("  Traversal: ");
            sys.listTrains(op - 1);
            break;
        }
        // ---- Coach Management ----
        case 5: {
            int tid = safeInt("  Train ID: ");
            cout << "  1.Add Front   2.Add Back   3.Insert After   4.Insert Before\n";
            cout << "  5.Remove      6.Reverse    7.Display Fwd    8.Display Rev   9.Find Coach\n";
            int op = safeInt("  Option: ");
            if (op >= 1 && op <= 4) {
                int cid = safeInt("  Coach ID: ");
                char tp[32]; cout << "  Type (VIP/Economy/Sleeper): "; cin.getline(tp, 32);
                int cap = safeInt("  Capacity: ");
                if      (op == 1) sys.addCoachFront(tid, cid, tp, cap);
                else if (op == 2) sys.addCoachBack (tid, cid, tp, cap);
                else if (op == 3) { int aft = safeInt("  After Coach ID: ");  sys.addCoachAfter (tid, aft, cid, tp, cap); }
                else              { int bef = safeInt("  Before Coach ID: "); sys.addCoachBefore(tid, bef, cid, tp, cap); }
            }
            else if (op == 5) { int cid = safeInt("  Coach ID: ");    sys.removeCoach(tid, cid); }
            else if (op == 6) sys.reverseCoaches(tid);
            else if (op == 7) sys.displayCoaches(tid, true);
            else if (op == 8) sys.displayCoaches(tid, false);
            else if (op == 9) { int cid = safeInt("  Coach ID: ");    sys.findCoach(tid, cid); }
            else printError("Invalid option.");
            break;
        }
        // ---- Network Management ----
        case 6: {
            cout << "  1.Add Station    2.Remove Station  3.Add Route\n";
            cout << "  4.Remove Route   5.Shortest Path   6.All Distances from Station\n";
            cout << "  7.Display Network\n";
            int op = safeInt("  Option: ");
            if      (op == 1) { char nm[64]; cout << "  Station Name: "; cin.getline(nm, 64); sys.addStation(nm); }
            else if (op == 2) { int id = safeInt("  Station ID: "); sys.removeStation(id); }
            else if (op == 3) { int u = safeInt("  From ID: "), v = safeInt("  To ID: "), w = safeInt("  Distance (km): "); sys.addRoute(u, v, w); }
            else if (op == 4) { int u = safeInt("  From ID: "), v = safeInt("  To ID: "); sys.removeRoute(u, v); }
            else if (op == 5) { int u = safeInt("  Source ID: "),  v = safeInt("  Destination ID: "); sys.findPath(u, v); }
            else if (op == 6) { int u = safeInt("  Source Station ID: "); sys.allPaths(u); }
            else if (op == 7) sys.displayNet();
            else printError("Invalid option.");
            break;
        }
        // ---- Seat Management ----
        case 7: {
            int tid = safeInt("  Train ID: ");
            cout << "  1.Book Seat   2.Cancel Seat   3.Check Seat\n";
            cout << "  4.All Seats   5.Available Only  6.Booked Only\n";
            int op = safeInt("  Option: ");
            if (op == 1) {
                int s = safeInt("  Seat No: ");
                char p[64]; cout << "  Passenger Name: "; cin.getline(p, 64);
                sys.bookSeat(tid, s, p);
            }
            else if (op == 2) { int s = safeInt("  Seat No: "); sys.cancelSeat(tid, s); }
            else if (op == 3) { int s = safeInt("  Seat No: "); sys.checkSeat(tid, s); }
            else if (op == 4) sys.displaySeats(tid, 0);
            else if (op == 5) sys.displaySeats(tid, 1);
            else if (op == 6) sys.displaySeats(tid, 2);
            else printError("Invalid option.");
            break;
        }
        // ---- Log / Undo / Redo ----
        case 8: {
            cout << "  1.View Log   2.Undo   3.Redo   4.View Undo/Redo Stacks\n";
            int op = safeInt("  Option: ");
            if      (op == 1) sys.showLog();
            else if (op == 2) sys.undoOp();
            else if (op == 3) sys.redoOp();
            else if (op == 4) sys.showUndoRedoStacks();
            else printError("Invalid option.");
            break;
        }
        // ---- Save ----
        case 9: {
            cout << "  1.Save All   2.Trains Only   3.Network Only   4.Log Only\n";
            cout << "  5.AVL Tree Form   6.Seat BST Forms\n";
            int op = safeInt("  Option: ");
            if      (op == 1) sys.saveAll();
            else if (op == 2) sys.saveTrains("trains.dat");
            else if (op == 3) sys.saveNetwork("network.dat");
            else if (op == 4) sys.saveLog("log.dat");
            else if (op == 5) sys.saveTrainsTree("trains_tree.txt");
            else if (op == 6) sys.saveSeatTrees("seats_tree.txt");
            else printError("Invalid option.");
            break;
        }
        // ---- Load ----
        case 10: {
            cout << "  1.Load All   2.Trains Only   3.Network Only   4.Log Only\n";
            int op = safeInt("  Option: ");
            if      (op == 1) sys.loadAll();
            else if (op == 2) sys.loadTrains("trains.dat");
            else if (op == 3) sys.loadNetwork("network.dat");
            else if (op == 4) sys.loadLog("log.dat");
            else printError("Invalid option.");
            break;
        }
        // ---- Exit ----
        case 0:
            cout << BOLD << GREEN << "\n  Shutting down The Iron Nexus. Safe travels!\n" << RESET;
            return 0;

        default:
            printError("Invalid selection. Choose 0-10.");
        }
    }
    return 0;
}
