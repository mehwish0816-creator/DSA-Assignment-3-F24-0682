// DSA Assignment 3 - Service Management System
// Linked queue, priority queue, deque, linear search, binary search
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ===== EDIT THESE TWO LINES =====
const string FULL_NAME   = "Mehwish";
const string ROLL_NUMBER = "F24-0682";
// ================================

struct Record {
    string id, name, detail;
    int priority;
};

int RR, T, U, N;
Record records[12];          
string rrText;

const string SYSTEMS[10] = {
    "Hospital OPD Token System", "Bank Counter Service System",
    "University Laboratory Printer Queue", "Food Delivery Order Management",
    "IT Helpdesk Ticket Management", "Airport Check-in Counter",
    "Ride-Hailing Dispatch System", "Pharmacy Service Counter",
    "Library Book Request System", "Emergency Ambulance Dispatch System"};

const string LABELS[10] = {"Complaint", "Service", "Print job", "Order", "Issue",
    "Flight", "Trip", "Medicine", "Book", "Emergency"};

const string DETAILS[10][4] = {
    {"Fever", "Chest pain", "Skin allergy", "Back pain"},
    {"Cash deposit", "Cheque clearance", "Account opening", "Bill payment"},
    {"DSA report", "Lab manual", "Project poster", "Assignment sheet"},
    {"Chicken biryani", "Zinger burger", "Large pizza", "Chicken karahi"},
    {"Wi-Fi not working", "Password reset", "Printer error", "Software install"},
    {"PK-301 Karachi", "PK-650 Islamabad", "PA-410 Dubai", "SV-723 Jeddah"},
    {"Bazaar to University", "Bus Stand to Hospital", "TIP to Bazaar", "Station to Campus"},
    {"Paracetamol", "Insulin", "Antibiotic course", "Inhaler"},
    {"Data Structures", "Operating Systems", "Database Concepts", "Computer Networks"},
    {"Road accident", "Cardiac arrest", "Breathing problem", "Fracture"}};

const string NAMES[11] = {"Ali Raza", "Ayesha Khan", "Bilal Ahmed", "Fatima Noor",
    "Hamza Tariq", "Hira Malik", "Usman Shah", "Sana Iqbal", "Zain Abbas",
    "Maryam Javed", "Saad Mehmood"};

// ---------- helpers ----------
string two(int x) { return (x < 10 ? "0" : "") + to_string(x); }

string readLine(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) { cout << "\nInput closed. Exiting.\n"; exit(0); }
    return s;
}

int readInt(const string &prompt, int lo, int hi) {
    while (true) {
        string s = readLine(prompt);
        bool ok = !s.empty() && s.size() <= 4;
        int v = 0;
        for (size_t i = 0; ok && i < s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') ok = false;
            else v = v * 10 + (s[i] - '0');
        }
        if (ok && v >= lo && v <= hi) return v;
        cout << "Enter a number from " << lo << " to " << hi << ".\n";
    }
}

void show(const Record &r) {
    cout << "  ID " << r.id << " | " << r.name << " | " << LABELS[U] << ": "
         << r.detail << " | Priority " << r.priority << "\n";
}

Record readRecord() {
    Record r;
    r.id = readLine("Record ID: ");
    r.name = readLine("Name: ");
    r.detail = readLine(LABELS[U] + ": ");
    r.priority = readInt("Priority (1-3): ", 1, 3);
    return r;
}

struct Node {
    Record data;
    Node *prev, *next;
    Node(const Record &r) : data(r), prev(NULL), next(NULL) {}
};

// ---------- Part 1: queue (singly linked list) ----------
class Queue {
    Node *head, *tail;
    int count;
public:
    Queue() : head(NULL), tail(NULL), count(0) {}
    ~Queue() { Record r; while (!isEmpty()) dequeue(r); }
    bool isEmpty() const { return head == NULL; }
    void enqueue(const Record &r) {
        Node *n = new Node(r);
        if (isEmpty()) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }
    bool dequeue(Record &out) {
        if (isEmpty()) return false;
        Node *old = head;
        out = old->data;
        head = head->next;
        if (head == NULL) tail = NULL;
        delete old;
        count--;
        return true;
    }
    void front() const {
        if (isEmpty()) cout << "Front: (queue is empty)\n";
        else { cout << "Front:"; show(head->data); }
    }
    void status() const {
        front();
        if (isEmpty()) cout << "Rear : (queue is empty)\n";
        else { cout << "Rear :"; show(tail->data); }
        cout << "Current size: " << count << "\n";
    }
    void display() const {
        cout << "Queue (front -> rear), size " << count << ":\n";
        if (isEmpty()) cout << "  (empty)\n";
        for (Node *p = head; p; p = p->next) show(p->data);
    }
};

// ---------- Part 2: priority queue (sorted singly linked list) ----------
class PriorityQueue {
    Node *head;
public:
    PriorityQueue() : head(NULL) {}
    ~PriorityQueue() { Record r; while (serve(r)) {} }
    void insert(const Record &r) {
        Node *n = new Node(r);
        if (!head || r.priority < head->data.priority) {
            n->next = head;
            head = n;
            return;
        }
        Node *p = head;
        // "<=" walks past equal priorities, so earlier arrivals stay ahead (FIFO)
        while (p->next && p->next->data.priority <= r.priority) p = p->next;
        n->next = p->next;
        p->next = n;
    }
    bool serve(Record &out) {
        if (!head) return false;
        Node *old = head;
        out = old->data;
        head = head->next;
        delete old;
        return true;
    }
    void display() const {
        if (!head) cout << "  (empty)\n";
        for (Node *p = head; p; p = p->next) show(p->data);
    }
};

// ---------- Part 3: deque (doubly linked list) ----------
class Deque {
    Node *head, *tail;
public:
    Deque() : head(NULL), tail(NULL) {}
    ~Deque() { Record r; while (deleteFront(r)) {} }
    void insertFront(const Record &r) {
        Node *n = new Node(r);
        if (!head) head = tail = n;
        else { n->next = head; head->prev = n; head = n; }
    }
    void insertRear(const Record &r) {
        Node *n = new Node(r);
        if (!tail) head = tail = n;
        else { n->prev = tail; tail->next = n; tail = n; }
    }
    bool deleteFront(Record &out) {
        if (!head) return false;
        Node *old = head;
        out = old->data;
        head = head->next;
        if (head) head->prev = NULL; else tail = NULL;
        delete old;
        return true;
    }
    bool deleteRear(Record &out) {
        if (!tail) return false;
        Node *old = tail;
        out = old->data;
        tail = tail->prev;
        if (tail) tail->next = NULL; else head = NULL;
        delete old;
        return true;
    }
    void display() const {
        cout << "Deque (front <-> rear):\n";
        if (!head) cout << "  (empty)\n";
        for (Node *p = head; p; p = p->next) show(p->data);
    }
};

// ---------- Part 4: searching ----------
int linearSearch(const Record a[], int n, const string &key, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (a[i].id == key) return i;
    }
    return -1;
}

void sortById(Record a[], int n) {          // insertion sort
    for (int i = 1; i < n; i++) {
        Record x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].id > x.id) { a[j + 1] = a[j]; j--; }
        a[j + 1] = x;
    }
}

// One comparison is counted for each middle element examined (3-way compare)
int binarySearch(const Record a[], int n, const string &key, int &comparisons) {
    int low = 0, high = n - 1, step = 1;
    comparisons = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "  Iteration " << step++ << ": low=" << low << " mid=" << mid
             << " high=" << high << " (ID at mid = " << a[mid].id << ")\n";
        if (a[mid].id == key) return mid;
        if (a[mid].id < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void runLinear(const Record a[], const string &key) {
    int c, pos = linearSearch(a, N, key, c);
    cout << "Linear search for " << key << ": ";
    if (pos >= 0) { cout << "FOUND at index " << pos << "\n"; show(a[pos]); }
    else cout << "NOT FOUND\n";
    cout << "Comparisons: " << c << "\n\n";
}

void runBinary(const Record a[], const string &key) {
    cout << "Binary search for " << key << ":\n";
    int c, pos = binarySearch(a, N, key, c);
    if (pos >= 0) { cout << "FOUND at index " << pos << "\n"; show(a[pos]); }
    else cout << "NOT FOUND\n";
    cout << "Comparisons: " << c << "\n\n";
}

// ---------- setup ----------
void setup() {
    int found = 0, place = 1;
    RR = 0;
    for (int i = (int)ROLL_NUMBER.size() - 1; i >= 0 && found < 2; i--) {
        if (ROLL_NUMBER[i] >= '0' && ROLL_NUMBER[i] <= '9') {
            RR += (ROLL_NUMBER[i] - '0') * place;
            place *= 10;
            found++;
        } else if (found > 0) break;
    }
    T = RR / 10;
    U = RR % 10;
    N = 8 + RR % 5;
    rrText = two(RR);
    for (int k = 1; k <= N; k++) {
        Record &r = records[k - 1];
        r.id = rrText + two(k);
        r.name = (k == 1) ? FULL_NAME : NAMES[k - 2];
        r.detail = DETAILS[U][(k - 1) % 4];
        r.priority = ((k * (U + 2) + T) % 3) + 1;
    }
}

void banner() {
    time_t now = time(NULL);
    tm *t = localtime(&now);
    char date[32], clk[32];
    strftime(date, sizeof(date), "%d-%m-%Y", t);
    strftime(clk, sizeof(clk), "%H:%M:%S", t);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 3\n"
         << "Student Name : " << FULL_NAME << "\n"
         << "Roll Number  : " << ROLL_NUMBER << "\n"
         << "Date         : " << date << "\n"
         << "Time         : " << clk << "\n"
         << "========================================================\n";
}

void parameters() {
    cout << "\n--- Personalized parameters ---\n"
         << "RR = " << rrText << ", T = " << T << ", U = " << U << "\n"
         << "System   : " << SYSTEMS[U] << "\n"
         << "N        = 8 + (" << RR << " mod 5) = " << N << "\n"
         << "Priority = ((k x (" << U << " + 2) + " << T << ") mod 3) + 1\n"
         << "VIP ID   = " << rrText << "99\n"
         << "SearchID = " << rrText << two(RR % N + 1) << "\n"
         << "MissingID= " << rrText << "00\n\nGenerated records:\n";
    for (int i = 0; i < N; i++) show(records[i]);
}

// ---------- menus ----------
void queueMenu() {
    Queue q;
    while (true) {
        cout << "\n[QUEUE] 1.Run required demo 2.Enqueue 3.Dequeue 4.Front 5.isEmpty 6.Display 0.Back\n";
        int c = readInt("Choice: ", 0, 6);
        Record r;
        if (c == 0) return;
        if (c == 1) {
            while (q.dequeue(r)) {}
            cout << "\nEnqueueing " << N << " records:\n";
            for (int i = 0; i < N; i++) q.enqueue(records[i]);
            q.display();
            for (int i = 1; i <= 3; i++) {
                readLine("\nPress Enter for dequeue " + to_string(i) + "...");
                q.dequeue(r);
                cout << "Dequeued:"; show(r);
                q.status();
            }
            readLine("\nPress Enter to empty the queue...");
            while (q.dequeue(r)) { cout << "Dequeued:"; show(r); }
            cout << "isEmpty(): " << (q.isEmpty() ? "true" : "false") << "\n";
            cout << "Dequeue on empty queue: "
                 << (q.dequeue(r) ? "removed" : "UNDERFLOW - queue is empty, nothing removed") << "\n";
            q.status();
        } else if (c == 2) { q.enqueue(readRecord()); q.display(); }
        else if (c == 3) {
            if (q.dequeue(r)) { cout << "Dequeued:"; show(r); q.status(); }
            else cout << "UNDERFLOW - queue is empty.\n";
        } else if (c == 4) q.front();
        else if (c == 5) cout << (q.isEmpty() ? "Queue is empty\n" : "Queue is not empty\n");
        else q.display();
    }
}

void priorityMenu() {
    PriorityQueue pq;
    while (true) {
        cout << "\n[PRIORITY QUEUE] 1.Run required demo 2.Insert 3.Serve one 4.Display 0.Back\n";
        int c = readInt("Choice: ", 0, 4);
        Record r;
        if (c == 0) return;
        if (c == 1) {
            while (pq.serve(r)) {}
            for (int i = 0; i < N; i++) {
                cout << "\nInsert:"; show(records[i]);
                pq.insert(records[i]);
                cout << "Priority queue now:\n";
                pq.display();
            }
            readLine("\nPress Enter to serve all records...");
            cout << "Serving order:\n";
            for (int i = 1; pq.serve(r); i++) { cout << i << "."; show(r); }
            cout << "Priority queue is now empty.\n";
        } else if (c == 2) { pq.insert(readRecord()); pq.display(); }
        else if (c == 3) {
            if (pq.serve(r)) { cout << "Served:"; show(r); }
            else cout << "Priority queue is empty.\n";
        } else pq.display();
    }
}

void dequeMenu() {
    Deque d;
    Record vip;
    vip.id = rrText + "99";
    vip.name = "Dr. Kamran Yousaf (VIP)";
    vip.detail = DETAILS[U][1];
    vip.priority = 1;
    while (true) {
        cout << "\n[DEQUE] 1.Run required demo 2.InsertFront 3.InsertRear 4.DeleteFront 5.DeleteRear 6.Display 0.Back\n";
        int c = readInt("Choice: ", 0, 6);
        Record r;
        if (c == 0) return;
        if (c == 1) {
            while (d.deleteFront(r)) {}
            for (int i = 0; i < N; i++) {
                cout << "\ninsertRear(" << records[i].id << ")\n";
                d.insertRear(records[i]);
                d.display();
            }
            readLine("\nPress Enter to insert the VIP at the front...");
            cout << "insertFront(" << vip.id << ")\n";
            d.insertFront(vip);
            d.display();
            readLine("\nPress Enter to delete the latest original record from the rear...");
            d.deleteRear(r);
            cout << "deleteRear() removed:"; show(r);
            d.display();
            readLine("\nPress Enter to delete from the front...");
            d.deleteFront(r);
            cout << "deleteFront() removed:"; show(r);
            d.display();
        } else if (c == 2) { d.insertFront(readRecord()); d.display(); }
        else if (c == 3) { d.insertRear(readRecord()); d.display(); }
        else if (c == 4 || c == 5) {
            bool ok = (c == 4) ? d.deleteFront(r) : d.deleteRear(r);
            if (ok) { cout << "Removed:"; show(r); d.display(); }
            else cout << "UNDERFLOW - deque is empty.\n";
        } else d.display();
    }
}

void searchMenu() {
    Record a[12];
    for (int i = 0; i < N; i++) a[i] = records[i];
    string existing = rrText + two(RR % N + 1), missing = rrText + "00";
    while (true) {
        cout << "\n[SEARCH] 1.Linear demo 2.Binary demo 3.Linear (your ID) 4.Binary (your ID) 0.Back\n";
        int c = readInt("Choice: ", 0, 4);
        if (c == 0) return;
        if (c == 2 || c == 4) {
            sortById(a, N);
            cout << "Sorted array:\n";
            for (int i = 0; i < N; i++) { cout << "[" << i << "]"; show(a[i]); }
        }
        if (c == 1) { runLinear(a, existing); runLinear(a, missing); }
        else if (c == 2) { runBinary(a, existing); runBinary(a, missing); }
        else if (c == 3) runLinear(a, readLine("ID to search: "));
        else runBinary(a, readLine("ID to search: "));
    }
}

int main() {
    setup();
    banner();
    cout << "System: " << SYSTEMS[U] << "\n";
    while (true) {
        cout << "\n===== MAIN MENU =====\n1. Parameters and records\n2. Queue (linked list)\n"
             << "3. Priority queue (sorted list)\n4. Deque\n5. Linear and binary search\n0. Exit\n";
        int c = readInt("Choice: ", 0, 5);
        if (c == 0) break;
        if (c == 1) parameters();
        else if (c == 2) queueMenu();
        else if (c == 3) priorityMenu();
        else if (c == 4) dequeMenu();
        else searchMenu();
    }
    return 0;
}
