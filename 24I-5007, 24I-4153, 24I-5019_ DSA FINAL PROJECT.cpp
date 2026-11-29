// DSA Project - Muhammad 24I-5007, Abdullah Bin Aamir 24I-4153, Muhammad Ali 24I-5019

#include <iostream>
#include <string>
using namespace std;

int bigger(int a, int b) { return (a > b) ? a : b; }

void printPad(string s, int width) {
    cout << s;
    int len = s.length();
    for (int i = len; i < width; i++) cout << " ";
}

struct Item {                       // Structure
    int id, price;
    string name;
};

void swapItems(Item &a, Item &b) {  // Pass by reference
    Item temp = a;
    a = b;
    b = temp;
}

struct Order {                      // Structure
    int oid, roll, prio, tableNo;
    string sname;
    Item food;                      // Nested structure

    void show() {                   // Member function
        cout << "  [Order #" << oid << "] " << sname << " (Roll: " << roll << ") -> "
             << food.name << " | Rs." << food.price << " | ";
        if (tableNo == 0) cout << "Takeaway";
        else cout << "Table #" << tableNo;
        cout << " | Priority: " << prio << endl;
    }
};

void swapOrders(Order &a, Order &b) {   // Pass by reference
    Order temp = a;
    a = b;
    b = temp;
}

void printSlip(Order o) {           // Pass by value
    cout << "\n  +------------------------------------------+" << endl;
    cout << "  |         UNIVERSITY CAFE ORDER SLIP       |" << endl;
    cout << "  +------------------------------------------+" << endl;
    cout << "   Order ID   : #" << o.oid << endl;
    cout << "   Student    : " << o.sname << " (Roll: " << o.roll << ")" << endl;
    cout << "   Item       : " << o.food.name << " - Rs." << o.food.price << endl;
    if (o.tableNo == 0)
        cout << "   Service    : Takeaway (Pickup Desk)" << endl;
    else
        cout << "   Service    : Dine-In (Table #" << o.tableNo << ")" << endl;
    cout << "   Order Type : " << (o.prio > 1 ? "URGENT VIP" : "Normal") << endl;
    cout << "  +------------------------------------------+\n" << endl;
}

void applyDiscount(Order &o, int d) {   // Pass by reference
    if (o.food.price > d) o.food.price -= d;
}

class HistoryStack {                // Stack (array based)
public:
    Order s[50];
    int top;
    HistoryStack() { top = -1; }
    void push(Order o) { if (top < 49) s[++top] = o; }     // Stack push
    bool empty() { return top == -1; }
    Order pop() { return s[top--]; }                       // Stack pop
    void show() {
        if (empty()) { cout << "  No orders served yet.\n"; return; }
        cout << "\n  --- Served Orders History (Latest First) ---\n";
        for (int i = top; i >= 0; i--) s[i].show();
    }
};

int totalRevenue(Order a[], int i) {    // Recursion
    if (i < 0) return 0;
    return a[i].food.price + totalRevenue(a, i - 1);       // Recursion
}

struct SNode { Order d; SNode* next; };     // Singly linked list node

class NormalQueue {                 // Queue (FIFO) using singly linked list
public:
    SNode* head;                    // Pointer
    NormalQueue() { head = NULL; }

    void add(Order o) {             // Enqueue (insert at rear)
        SNode* n = new SNode;
        n->d = o;
        n->next = NULL;
        if (head == NULL) head = n;
        else {
            SNode* t = head;
            while (t->next != NULL) t = t->next;
            t->next = n;
        }
    }
    bool serve(HistoryStack &hs) {  // Dequeue (remove from front)
        if (head == NULL) return false;
        SNode* t = head;
        cout << "\n  >> Now Serving Normal Order:\n";
        t->d.show();
        hs.push(t->d);
        head = head->next;
        delete t;
        return true;
    }
    void show() {
        if (head == NULL) { cout << "  (None waiting)\n"; return; }
        for (SNode* t = head; t != NULL; t = t->next) t->d.show();     // Linked list traversal
    }
};

struct DNode { Order d; DNode *prev, *next; };  // Doubly linked list node

class DoublyList {                  // Doubly linked list
public:
    DNode *head, *tail;
    DoublyList() { head = tail = NULL; }

    void add(Order o) {             // Insert at tail
        DNode* n = new DNode;
        n->d = o;
        n->next = NULL;
        n->prev = tail;
        if (head == NULL) head = tail = n;
        else { tail->next = n; tail = n; }
    }
    void showForward() {            // Forward traversal
        if (head == NULL) { cout << "  No orders recorded yet.\n"; return; }
        cout << "\n  --- All Cafe Orders (Oldest -> Newest) ---\n";
        for (DNode* t = head; t != NULL; t = t->next) t->d.show();
    }
    void showBackward() {           // Backward traversal
        if (tail == NULL) { cout << "  No orders recorded yet.\n"; return; }
        cout << "\n  --- All Cafe Orders (Newest -> Oldest) ---\n";
        for (DNode* t = tail; t != NULL; t = t->prev) t->d.show();
    }
};

class UrgentHeap {                  // Max-Heap / Priority Queue (array based)
public:
    Order h[50];
    int sz;
    UrgentHeap() { sz = 0; }

    void add(Order o) {             // Heap insert (heapify up)
        int i = sz;
        sz++;
        h[i] = o;
        while (i > 0 && h[i].prio > h[(i - 1) / 2].prio) {
            swapOrders(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    bool serve(HistoryStack &hs) {  // Heap extract max (heapify down)
        if (sz == 0) return false;
        cout << "\n  >> Now Serving Highest-Priority VIP Order:\n";
        h[0].show();
        hs.push(h[0]);
        sz--;
        h[0] = h[sz];
        int i = 0;
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, big = i;
            if (left < sz && h[left].prio > h[big].prio) big = left;
            if (right < sz && h[right].prio > h[big].prio) big = right;
            if (big == i) break;
            swapOrders(h[i], h[big]);
            i = big;
        }
        return true;
    }
    void show() {
        if (sz == 0) { cout << "  (None waiting)\n"; return; }
        for (int i = 0; i < sz; i++) h[i].show();
    }
};

struct BST { int roll, pts; string name; BST *L, *R; };    // Binary Search Tree node

BST* addBST(BST* r, int roll, string name, int pts) {      // BST insertion (Recursion)
    if (r == NULL) {
        BST* n = new BST;
        n->roll = roll; n->name = name; n->pts = pts;
        n->L = NULL; n->R = NULL;
        return n;
    }
    if (roll < r->roll) r->L = addBST(r->L, roll, name, pts);
    else if (roll > r->roll) r->R = addBST(r->R, roll, name, pts);
    else r->pts += pts;
    return r;
}
void showBST(BST* r) {              // BST inorder traversal (Recursion)
    if (r == NULL) return;
    showBST(r->L);
    cout << "  Roll No: " << r->roll << " | Student: " << r->name
         << " | Loyalty Points: " << r->pts << endl;
    showBST(r->R);
}

struct AVL { int id, h; string item; AVL *L, *R; };        // AVL Tree node

int height(AVL* n) { return (n == NULL) ? 0 : n->h; }      // AVL height

AVL* rotateRight(AVL* y) {          // AVL right rotation
    AVL* x = y->L;
    y->L = x->R;
    x->R = y;
    y->h = bigger(height(y->L), height(y->R)) + 1;
    x->h = bigger(height(x->L), height(x->R)) + 1;
    return x;
}
AVL* rotateLeft(AVL* x) {           // AVL left rotation
    AVL* y = x->R;
    x->R = y->L;
    y->L = x;
    x->h = bigger(height(x->L), height(x->R)) + 1;
    y->h = bigger(height(y->L), height(y->R)) + 1;
    return y;
}
AVL* addAVL(AVL* n, int id, string item) {                 // AVL insertion (Recursion)
    if (n == NULL) {
        AVL* t = new AVL;
        t->id = id; t->item = item; t->h = 1;
        t->L = NULL; t->R = NULL;
        return t;
    }
    if (id < n->id) n->L = addAVL(n->L, id, item);
    else if (id > n->id) n->R = addAVL(n->R, id, item);

    n->h = 1 + bigger(height(n->L), height(n->R));
    int balance = height(n->L) - height(n->R);             // AVL balance factor

    if (balance > 1 && id < n->L->id) return rotateRight(n);                              // Left-Left case
    if (balance < -1 && id > n->R->id) return rotateLeft(n);                              // Right-Right case
    if (balance > 1 && id > n->L->id) { n->L = rotateLeft(n->L); return rotateRight(n); } // Left-Right case
    if (balance < -1 && id < n->R->id) { n->R = rotateRight(n->R); return rotateLeft(n); }// Right-Left case
    return n;
}
void showAVL(AVL* n) {              // AVL inorder traversal (Recursion)
    if (n == NULL) return;
    showAVL(n->L);
    cout << "  Order #" << n->id << " (" << n->item << ") | Node Height: " << n->h << endl;
    showAVL(n->R);
}

string station[5] = {"Entrance", "Order Counter", "Kitchen", "Pickup Desk", "Dining Hall"};
int g[5][5] = {                     // Graph (Adjacency Matrix)
    {0, 15,  0, 25, 30},
    {15, 0, 12, 10, 22},
    {0, 12,  0, 14, 28},
    {25, 10, 14, 0, 18},
    {30, 22, 28, 18, 0}
};

void showCafeShortestPath(int dest) {   // Dijkstra's shortest path
    int d[5] = {0, 9999, 9999, 9999, 9999};
    int parent[5] = {-1, -1, -1, -1, -1};
    bool visited[5] = {false, false, false, false, false};

    for (int c = 0; c < 5; c++) {
        int u = -1;
        for (int i = 0; i < 5; i++)
            if (!visited[i] && (u == -1 || d[i] < d[u])) u = i;
        visited[u] = true;

        for (int j = 0; j < 5; j++) {
            if (g[u][j] != 0 && !visited[j] && d[u] + g[u][j] < d[j]) {
                d[j] = d[u] + g[u][j];
                parent[j] = u;
            }
        }
    }

    cout << "  Fastest Path from Entrance to " << station[dest]
         << " (" << d[dest] << " ft): ";
    int path[5], k = 0, cur = dest;
    while (cur != -1) { path[k++] = cur; cur = parent[cur]; }
    for (int i = k - 1; i >= 0; i--) {
        cout << station[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
}

void runCafeFloorGraph() {
    bool seen[5] = {false, false, false, false, false};    // BFS (Queue)
    int q[10], front = 0, rear = 0;
    seen[0] = true;
    q[rear++] = 0;
    cout << "\n  BFS Cafe Station Scan : ";
    while (front < rear) {
        int u = q[front++];
        cout << station[u] << ", ";
        for (int i = 0; i < 5; i++)
            if (g[u][i] != 0 && !seen[i]) { seen[i] = true; q[rear++] = i; }
    }

    bool seen2[5] = {false, false, false, false, false};   // DFS (Stack)
    int st[10], top = -1;
    st[++top] = 0;
    cout << "\n  DFS Cafe Flow Check   : ";
    while (top >= 0) {
        int u = st[top--];
        if (!seen2[u]) {
            seen2[u] = true;
            cout << station[u] << ", ";
            for (int i = 4; i >= 0; i--)
                if (g[u][i] != 0 && !seen2[i]) st[++top] = i;
        }
    }

    int key[5] = {0, 9999, 9999, 9999, 9999};              // Prim's Minimum Spanning Tree
    bool inTree[5] = {false, false, false, false, false};
    int mstCost = 0;
    for (int c = 0; c < 5; c++) {
        int u = -1;
        for (int i = 0; i < 5; i++)
            if (!inTree[i] && (u == -1 || key[i] < key[u])) u = i;
        inTree[u] = true;
        mstCost += key[u];
        for (int j = 0; j < 5; j++)
            if (g[u][j] != 0 && !inTree[j] && g[u][j] < key[j]) key[j] = g[u][j];
    }
    cout << "\n  Prim's MST - Minimum POS/Wi-Fi Wiring Length: " << mstCost << " feet\n";
}

int linearSearch(Item a[], int n, int id) {     // Linear search
    for (int i = 0; i < n; i++)
        if (a[i].id == id) return i;
    return -1;
}

int binarySearch(Item a[], int n, int id) {     // Binary search
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (a[mid].id == id) return mid;
        if (a[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int bubbleSteps = 0;                // Benchmarking (comparison counter)
int quickSteps = 0;                 // Benchmarking (comparison counter)

void bubbleSort(Item a[], int n) {  // Bubble sort
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            bubbleSteps++;
            if (a[j].price > a[j + 1].price) swapItems(a[j], a[j + 1]);
        }
}

void quickSort(Item a[], int low, int high) {   // Quick sort (Recursion)
    if (low >= high) return;
    int pivot = a[high].price, i = low;
    for (int j = low; j < high; j++) {
        quickSteps++;
        if (a[j].price < pivot) {
            swapItems(a[i], a[j]);
            i++;
        }
    }
    swapItems(a[i], a[high]);
    quickSort(a, low, i - 1);
    quickSort(a, i + 1, high);
}

void displayMenu(Item* menu) {      // Pointer to array
    cout << "\n  +----+----------------------+-----------+" << endl;
    cout << "  | ID | Item                 | Price     |" << endl;
    cout << "  +----+----------------------+-----------+" << endl;
    for (int i = 0; i < 10; i++) {
        cout << "  | ";
        if ((menu + i)->id < 10) cout << " ";
        cout << (menu + i)->id << " | ";                   // Pointer arithmetic
        printPad((menu + i)->name, 20);
        cout << " | Rs." << (menu + i)->price << endl;
    }
    cout << "  +----+----------------------+-----------+" << endl;
}

int main() {
    Item* menu = new Item[10];      // Dynamic array of structures
    string names[10] = {"Zinger Burger", "Chicken Biryani", "Chicken Shawarma", "Club Sandwich", "Loaded Fries",
                        "Chicken Chow Mein", "Pizza Slice", "Doodh Patti Chai", "Cold Coffee", "Mint Margarita"};
    int prices[10] = {320, 250, 200, 280, 180, 300, 220, 80, 190, 150};
    for (int i = 0; i < 10; i++) {
        menu[i].id = i + 1;
        menu[i].name = names[i];
        menu[i].price = prices[i];
    }

    NormalQueue nq;                 // Queue (singly linked list)
    UrgentHeap uq;                  // Max-Heap / Priority Queue
    HistoryStack hs;                // Stack
    DoublyList dl;                  // Doubly linked list
    BST* bst = NULL;                // Binary Search Tree
    AVL* avl = NULL;                // AVL Tree
    int ch, nextId = 101;

    do {
        cout << "\n====================================================" << endl;
        cout << "           UNIVERSITY CAFETERIA SYSTEM" << endl;
        cout << "====================================================" << endl;
        cout << "  1. View 10-Item Cafe Menu" << endl;
        cout << "  2. Place New Order (Dine-In / Takeaway)" << endl;
        cout << "  3. Serve Next Order (VIP First)" << endl;
        cout << "  4. Waiting Queue, Served History & Undo" << endl;
        cout << "  5. Student Loyalty (BST) & Order Index (AVL)" << endl;
        cout << "  6. Cafe Floor Layout & Shortest Path (Graph)" << endl;
        cout << "  7. Menu Search, Price Sort & Revenue Report" << endl;
        cout << "  0. Exit" << endl;
        cout << "----------------------------------------------------" << endl;
        cout << "  Enter choice (0-7): ";
        cin >> ch;

        if (ch == 1) {
            displayMenu(menu);
        }
        else if (ch == 2) {
            displayMenu(menu);
            Order o;
            int itemNo, type;
            o.oid = nextId;
            nextId++;

            cout << "  Step 1 - Enter Student Roll No          : ";
            cin >> o.roll;
            cout << "  Step 2 - Enter Student First Name       : ";
            cin >> o.sname;
            cout << "  Step 3 - Choose Item ID (1 to 10)       : ";
            cin >> itemNo;
            if (itemNo < 1 || itemNo > 10) {
                cout << "  [!] Invalid Item ID. Returning to main menu.\n";
                nextId--;
                continue;
            }
            o.food = *(menu + itemNo - 1);                 // Pointer dereference

            cout << "  Step 4 - Table No (1-10) or 0=Takeaway  : ";
            cin >> o.tableNo;
            if (o.tableNo < 0 || o.tableNo > 10) o.tableNo = 0;

            cout << "  Step 5 - Order Type (1=Normal, 2=VIP)   : ";
            cin >> type;
            if (type == 2) {
                cout << "           Enter VIP Priority (2 to 10)   : ";
                cin >> o.prio;
                if (o.prio < 2) o.prio = 2;
                if (o.prio > 10) o.prio = 10;
                applyDiscount(o, 20);
                cout << "           [VIP Bonus] Rs.20 discount applied!\n";
                uq.add(o);                                 // Max-Heap insert
            } else {
                o.prio = 1;
                nq.add(o);                                 // Queue enqueue
            }

            dl.add(o);                                     // Doubly linked list insert
            bst = addBST(bst, o.roll, o.sname, o.food.price / 10);     // BST insert
            avl = addAVL(avl, o.oid, o.food.name);                     // AVL insert
            printSlip(o);
        }
        else if (ch == 3) {
            if (!uq.serve(hs)) {                           // Max-Heap extract max
                if (!nq.serve(hs)) {                       // Queue dequeue
                    cout << "\n  [i] All caught up! No pending orders in the cafe.\n";
                }
            }
        }
        else if (ch == 4) {
            int sub;
            cout << "\n  1. Waiting Orders  2. Served History  3. Undo Last Served  4. All Orders Log: ";
            cin >> sub;
            if (sub == 1) {
                cout << "\n  --- Waiting Urgent VIP Orders (Max-Heap) ---\n";
                uq.show();
                cout << "\n  --- Waiting Normal Orders (FIFO Queue) ---\n";
                nq.show();
            } else if (sub == 2) {
                hs.show();
            } else if (sub == 3) {
                if (hs.empty()) cout << "  [!] Nothing to undo.\n";
                else {
                    Order x = hs.pop();                    // Stack pop (undo)
                    cout << "  [Undo] Restored Order #" << x.oid << " back to waiting list!\n";
                    if (x.prio > 1) uq.add(x);
                    else nq.add(x);
                }
            } else if (sub == 4) {
                dl.showForward();                          // Doubly linked list forward
                dl.showBackward();                         // Doubly linked list backward
            }
        }
        else if (ch == 5) {
            cout << "\n  --- Student Loyalty Points (BST Sorted by Roll No) ---\n";
            if (bst == NULL) cout << "  No records yet.\n";
            else showBST(bst);                             // BST inorder traversal
            cout << "\n  --- Balanced Order Index (AVL Tree) ---\n";
            if (avl == NULL) cout << "  No records yet.\n";
            else showAVL(avl);                             // AVL inorder traversal
        }
        else if (ch == 6) {
            int dest;
            cout << "\n  Find Shortest Path to (1=Counter, 2=Kitchen, 3=Pickup Desk, 4=Dining Hall): ";
            cin >> dest;
            if (dest >= 1 && dest <= 4) showCafeShortestPath(dest);    // Dijkstra
            else cout << "  [!] Invalid choice.\n";
            runCafeFloorGraph();                           // BFS, DFS, Prim's MST
        }
        else if (ch == 7) {
            int id;
            cout << "\n  Enter Item ID to Search (1-10): ";
            cin >> id;
            int lin = linearSearch(menu, 10, id);          // Linear search
            int bin = binarySearch(menu, 10, id);          // Binary search
            if (bin != -1) {
                cout << "  Linear Search Index: " << lin << " | Binary Search Index: " << bin
                     << " -> " << menu[bin].name << " (Rs." << menu[bin].price << ")\n";
            } else {
                cout << "  Item not found.\n";
            }

            Item sorted[10];
            for (int i = 0; i < 10; i++) sorted[i] = menu[i];
            quickSort(sorted, 0, 9);                       // Quick sort
            cout << "\n  --- Cafe Menu Sorted by Price (Low to High) ---\n";
            for (int i = 0; i < 10; i++)
                cout << "  Rs." << sorted[i].price << " - " << sorted[i].name << endl;

            Item test1[100], test2[100];
            for (int i = 0; i < 100; i++) {
                test1[i].price = (i * 37 + 11) % 1000;
                test2[i].price = test1[i].price;
            }
            bubbleSteps = 0;
            quickSteps = 0;
            bubbleSort(test1, 100);                        // Bubble sort (Benchmarking)
            quickSort(test2, 0, 99);                       // Quick sort (Benchmarking)
            cout << "\n  Sort Benchmark on 100 items (number of comparisons):\n";
            cout << "    Bubble Sort : " << bubbleSteps << endl;
            cout << "    Quick Sort  : " << quickSteps << endl;

            cout << "\n  Total Revenue of Served Orders (Recursive): Rs."
                 << totalRevenue(hs.s, hs.top) << endl;    // Recursion
        }
    } while (ch != 0);

    delete[] menu;                  // Dynamic memory deallocation
    cout << "\n  Goodbye! University Cafe system closed.\n";
    return 0;
}