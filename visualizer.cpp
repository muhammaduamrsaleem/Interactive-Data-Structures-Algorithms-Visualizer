#define NOMINMAX            // windows.h max/min macros would break avl::max in ds_manual.cpp
#include <windows.h>
#include <iostream>         // every standard header ds_manual.cpp needs is included
#include <cstring>          // BEFORE any macro tricks, so the macros cannot break them
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <sstream>
#include <fstream>
#include <list>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

#define class struct
#define private public
#define main ds_manual_unused_main
#include "ds_manual.cpp"
#undef main
#undef private
#undef class
#include "gfx.h"
enum DSMode {
    MODE_HOME = 0, MODE_SLL, MODE_DLL, MODE_STACK, MODE_QUEUE,
    MODE_SORT, MODE_BST, MODE_AVL, MODE_GRAPH, MODE_HASH
};
const int NUM_ACTIONS = 10;                   // action buttons 200..209
const int NO_KEY = -999999;

const COLORREF C_NORM  = RGB(135, 206, 250);  // normal node  (gfx.h maps these to black & white tones)
const COLORREF C_VIS   = RGB(144, 238, 144);  // visited / front
const COLORREF C_HI    = RGB(255, 215, 0);    // highlighted / active
const COLORREF C_EMPTY = RGB(240, 244, 248);  // empty slot

DSMode currentMode = MODE_HOME;
HWND hEditVal, hEditVal2, hLbl2, hLblHint, hLblSpeed, hLblStep, hBtnPlay;
HWND hActionBtns[NUM_ACTIONS];
int highlightedKey = NO_KEY;
int lastAct = 0;                              // last action pressed -> picks the code snippet
std::string statusMsg = "Pick a data structure on the left.";

// Playback State
bool isPlaying = false;
int speedIdx = 2;
const float speeds[] = { 0.5f, 0.75f, 1.0f, 1.5f, 2.0f };
const int timerDelays[] = { 1200, 800, 550, 350, 200 };
int currentStep = 0;
int totalSteps = 1;

// Order in which the BACKEND visited nodes (BFS / DFS / inorder / preorder / postorder)
std::vector<int> travOrder;
std::string travLabel;

// ---------------- backend objects (all types come from ds_manual.cpp) ----------------
singly_list::LinkedList sllObj;
doubly_list::Node* dllHead = NULL;

bool stackUseLL = false;                      // stack_ds::arr  or  stack_ds::ll
bool queueUseLL = true;                       // queue_ds::Queue  or  queue_ds::ll
queue_ds::Queue arrQ(15);

bst::node* bstRoot = NULL;
avl::Node* avlRoot = NULL;

const int GRAPH_V = 8;
graph_algo::graph    graphObj(GRAPH_V);       // adjacency list  (drawing + printing)
graph_algo::GraphBFS gbfs(GRAPH_V);
graph_algo::GraphDFS gdfs(GRAPH_V);
graph_algo::GraphM   gmat(GRAPH_V);           // adjacency matrix DFS

const int HASH_SIZE = 11;
hashing::HashMapTable hChain(HASH_SIZE);      // separate chaining
hashing::OpenHash hLin(HASH_SIZE), hQuad(HASH_SIZE), hDbl(HASH_SIZE);

std::vector<int> sortArr = { 65, 25, 85, 15, 50, 40, 95, 30 };   // input data of the sorting page
int sortAlgo = 0;                             // 0 bubble 1 insertion 2 selection 3 merge 4 quick

struct SortFrame { std::vector<int> a; int i, j; };
std::vector<SortFrame> sortFrames;
int sortN = 0;
void OnSortStep(const int* a, int i, int j) { sortFrames.push_back({ std::vector<int>(a, a + sortN), i, j }); }

// ==================== BACKEND OUTPUT CAPTURE ====================
struct Capture {
    std::ostringstream ss;
    std::streambuf* old;
    Capture() { old = std::cout.rdbuf(ss.rdbuf()); }
    ~Capture() { std::cout.rdbuf(old); }
    std::string raw() const { return ss.str(); }
    std::string text() const {                // one clean line for the status bar
        std::string s = ss.str(), o;
        bool sp = true;
        for (char ch : s) {
            if (ch == '\n' || ch == '\t' || ch == ' ') { if (!sp) o += ' '; sp = true; }
            else { o += ch; sp = false; }
        }
        while (!o.empty() && o.back() == ' ') o.pop_back();
        return o;
    }
};
// numbers printed by a backend traversal ("1 -> 3 -> 6 ->" or "0 1 2 3") -> vector
std::vector<int> ParseInts(const std::string& s) {
    std::vector<int> r;
    for (size_t i = 0; i < s.size();) {
        bool neg = s[i] == '-' && i + 1 < s.size() && isdigit((unsigned char)s[i + 1]);
        if (isdigit((unsigned char)s[i]) || neg) {
            size_t j = i + (neg ? 1 : 0);
            long v = 0;
            while (j < s.size() && isdigit((unsigned char)s[j])) v = v * 10 + (s[j++] - '0');
            r.push_back((int)(neg ? -v : v));
            i = j;
        } else i++;
    }
    return r;
}
std::string N(int v) { return std::to_string(v); }

// ==================== DRAWING HELPERS ====================
void Txt(int x, int y, const std::string& s) { TextOutA(NULL, x, y, s.c_str(), (int)s.size()); }
void CapTxt(int l, int t, int r, int b, const std::string& s) { RECT rc = { l, t, r, b }; DrawTextA(NULL, s.c_str(), -1, &rc, 0); }
void Box(int l, int t, int r, int b, COLORREF col, const std::string& s, bool round = false) {
    HBRUSH br = CreateSolidBrush(col);
    HBRUSH old = (HBRUSH)SelectObject(NULL, br);
    if (round) Ellipse(NULL, l, t, r, b); else Rectangle(NULL, l, t, r, b);
    SelectObject(NULL, old);
    DeleteObject(br);
    RECT rc = { l, t, r, b };
    DrawTextA(NULL, s.c_str(), -1, &rc, 0);
}
void Seg(int x1, int y1, int x2, int y2) { MoveToEx(NULL, x1, y1, NULL); LineTo(NULL, x2, y2); }
void DrawArrow(int x1, int y1, int x2, int y2, bool doubleHead = false) {
    Seg(x1, y1, x2, y2);
    double angle = atan2((double)(y2 - y1), (double)(x2 - x1));
    int len = 8;
    Seg(x2, y2, x2 - (int)(len * cos(angle - 0.45)), y2 - (int)(len * sin(angle - 0.45)));
    Seg(x2, y2, x2 - (int)(len * cos(angle + 0.45)), y2 - (int)(len * sin(angle + 0.45)));
    if (doubleHead) {
        Seg(x1, y1, x1 + (int)(len * cos(angle - 0.45)), y1 + (int)(len * sin(angle - 0.45)));
        Seg(x1, y1, x1 + (int)(len * cos(angle + 0.45)), y1 + (int)(len * sin(angle + 0.45)));
    }
}

// ---- singly / doubly linked list: values are read from the backend lists, drawn 6 per row ----
void DrawNodeRow(const std::vector<int>& vals, bool dbl, const char* what) {
    const int perRow = 6, x0 = 215, y0 = 190, pitchX = 105, pitchY = 120, w = 60, h = 40, maxDraw = 18;
    if (vals.empty()) { Txt(380, 340, std::string(what) + " is empty. Insert a value."); return; }
    Txt(x0, y0 - 45, "HEAD");
    DrawArrow(x0 + 20, y0 - 28, x0 + 20, y0 - 2);
    int shown = (int)std::min<size_t>(vals.size(), maxDraw);
    for (int k = 0; k < shown; k++) {
        int row = k / perRow, col = k % perRow;
        int x = x0 + col * pitchX, y = y0 + row * pitchY;
        Box(x, y, x + w, y + h, vals[k] == highlightedKey ? C_HI : (dbl ? C_VIS : C_NORM), N(vals[k]));
        bool last = (k == (int)vals.size() - 1);
        if (last) { Txt(x + w + 6, y + 12, "-> NULL"); continue; }
        if (k == shown - 1) { Txt(x + w + 6, y + 12, "..."); continue; }
        if (col < perRow - 1) DrawArrow(x + w, y + h / 2, x + pitchX - 5, y + h / 2, dbl);
        else {                                       // wrap to the next row
            Seg(x + w / 2, y + h, x + w / 2, y + 80);
            Seg(x + w / 2, y + 80, x0 + w / 2, y + 80);
            DrawArrow(x0 + w / 2, y + 80, x0 + w / 2, y + pitchY - 4, dbl);
        }
    }
    if ((int)vals.size() > shown) Txt(x0, 580, "(+" + N((int)vals.size() - shown) + " more nodes not drawn)");
}
void DrawSinglyList() {
    std::vector<int> v;
    for (singly_list::Node* t = sllObj.head; t; t = t->next) v.push_back(t->data);
    DrawNodeRow(v, false, "Singly Linked List");
    if (!v.empty()) Txt(215, 595, "size() = " + N(sllObj.size()) + "   front() = " + N(sllObj.front()) + "   back() = " + N(sllObj.back()));
}
void DrawDoublyList() {
    std::vector<int> v;
    for (doubly_list::Node* t = dllHead; t; t = t->next) v.push_back(t->data);
    DrawNodeRow(v, true, "Doubly Linked List");
}

// ---- stack ----
void DrawStack() {
    std::vector<int> v;                              // bottom -> top
    int cap;
    if (!stackUseLL) {
        cap = stack_ds::arr::capacity;
        for (int i = 0; i <= stack_ds::arr::top; i++) v.push_back(stack_ds::arr::A[i]);
    } else {
        cap = stack_ds::ll::size;
        for (stack_ds::ll::Node* p = stack_ds::ll::top; p; p = p->next) v.push_back(p->data);
        std::reverse(v.begin(), v.end());
    }
    const int bx = 470, by = 590, slot = 30;
    int topY = by - cap * slot - 4;
    Txt(215, 150, stackUseLL ? "stack_ds::ll  (linked list)" : "stack_ds::arr  (array)");
    Txt(215, 176, "size " + N((int)v.size()) + " / capacity " + N(cap));
    Seg(bx, topY, bx, by); Seg(bx, by, bx + 110, by); Seg(bx + 110, by, bx + 110, topY);
    if (v.empty()) { Txt(bx + 15, by - 30, "Stack Empty"); return; }
    for (int i = 0; i < (int)v.size(); i++) {
        int yTop = by - (i + 1) * slot;
        bool top = i == (int)v.size() - 1;
        Box(bx + 5, yTop + 1, bx + 105, yTop + slot - 2, top ? C_HI : C_NORM, N(v[i]));
        if (top) Txt(bx + 120, yTop + 5, "<-- TOP");
    }
}

// ---- queue ----
void DrawQueue() {
    const int x0 = 215, y = 330, h = 44;
    if (queueUseLL) {
        std::vector<int> v;
        for (queue_ds::ll::node* p = queue_ds::ll::front; p; p = p->next) v.push_back(p->data);
        int cap = queue_ds::ll::size;
        Txt(x0, 150, "queue_ds::ll  (linked list)");
        Txt(x0, 176, "size " + N((int)v.size()) + " / capacity " + N(cap));
        if (v.empty()) { Txt(380, 340, "Queue is Empty. Enqueue a value."); return; }
        int w = std::min(54, 630 / std::max(1, cap)), pitch = w + 4;
        for (int k = 0; k < (int)v.size(); k++) {
            int x = x0 + k * pitch;
            Box(x, y, x + w, y + h, k == 0 ? C_VIS : C_NORM, N(v[k]));
            if (k == 0) Txt(x, y - 24, "FRONT");
            if (k == (int)v.size() - 1) Txt(x, y + h + 8, "REAR");
        }
    } else {
        int cap = arrQ.capacity;
        Txt(x0, 150, "queue_ds::Queue  (array, linear)");
        Txt(x0, 176, "front = " + N(arrQ.front) + "   rear = " + N(arrQ.rear) + "   capacity " + N(cap));
        int w = std::min(54, 630 / std::max(1, cap)), pitch = w + 4;
        for (int i = 0; i < cap; i++) {
            int x = x0 + i * pitch;
            bool occ = arrQ.front != -1 && i >= arrQ.front && i <= arrQ.rear;
            Box(x, y, x + w, y + h, occ ? (i == arrQ.front ? C_VIS : C_NORM) : C_EMPTY, occ ? N(arrQ.myqueue[i]) : "");
            CapTxt(x, y + h + 4, x + w, y + h + 22, "[" + N(i) + "]");
            if (i == arrQ.front) Txt(x, y - 24, "FRONT");
            if (i == arrQ.rear) Txt(x, y + h + 28, "REAR");
        }
    }
}

// ---- sorting (frames recorded from the backend's own sort functions) ----
void DrawSorting() {
    const std::vector<int>* arrp = &sortArr;
    int hi = -1, hj = -1;
    bool finished = false;
    if (!sortFrames.empty()) {
        int k = currentStep < (int)sortFrames.size() ? currentStep : (int)sortFrames.size() - 1;
        arrp = &sortFrames[k].a; hi = sortFrames[k].i; hj = sortFrames[k].j;
        finished = (k == (int)sortFrames.size() - 1);
    }
    const std::vector<int>& arr = *arrp;
    if (arr.empty()) { Txt(380, 340, "Array is empty. Add values or press Randomize."); return; }
    int n = (int)arr.size();
    int pitch = std::min(54, 640 / n), barW = pitch * 4 / 5, startX = 215, baseY = 560;
    int maxV = 1;
    for (int v : arr) maxV = std::max(maxV, v);
    for (int i = 0; i < n; i++) {
        int h = arr[i] > 0 ? std::max(6, (int)((long long)arr[i] * 340 / maxV)) : 6;
        COLORREF c = finished ? C_VIS : (i == hi || i == hj) ? C_HI : C_NORM;
        int x = startX + i * pitch;
        Box(x, baseY - h, x + barW, baseY, c, "");
        CapTxt(x - 4, baseY + 5, x + barW + 4, baseY + 25, N(arr[i]));
    }
    static const char* names[] = { "bubbleSort", "insertionSort", "selectionSort", "mergeSort", "quickSort" };
    if (!sortFrames.empty()) Txt(215, 150, std::string("sorting_") + (sortAlgo < 3 ? "basic::" : "advanced::") + names[sortAlgo]);
    else Txt(215, 150, "Input array (pick a sort to animate the backend function)");
}

// ---- BST / AVL: positions are computed from the backend tree (in-order index = x, depth = y) ----
struct TNode { int key, ix, depth, l, r, bf; };
int BF(avl::Node* n) { return avl::getBalanceFactor(n); }
int BF(bst::node*) { return 0; }
template <class T> int BuildT(T* n, int d, int& ix, std::vector<TNode>& v) {
    if (!n) return -1;
    int l = BuildT(n->left, d + 1, ix, v);
    TNode t; t.key = n->key; t.ix = ix++; t.depth = d; t.l = l; t.r = -1; t.bf = BF(n);
    int me = (int)v.size();
    v.push_back(t);
    int r = BuildT(n->right, d + 1, ix, v);
    v[me].r = r;
    return me;
}
COLORREF TreeColor(int key) {
    if (key == highlightedKey) return C_HI;
    if (currentMode == MODE_BST && !travOrder.empty()) {
        int k = std::min(currentStep, (int)travOrder.size() - 1);
        if (travOrder[k] == key) return C_HI;
        for (int i = 0; i <= k; i++) if (travOrder[i] == key) return C_VIS;
    }
    return C_NORM;
}
void DrawTree(const std::vector<TNode>& v, int cnt, bool showBF, const char* title) {
    Txt(215, 150, title);
    if (v.empty()) { Txt(400, 340, "Tree is empty. Insert a value."); return; }
    int maxD = 0;
    for (auto& t : v) maxD = std::max(maxD, t.depth);
    float dx = cnt > 1 ? std::min(62.f, 600.f / (cnt - 1)) : 0.f;
    int rad = (int)std::max(11.f, std::min(22.f, dx * 0.46f));
    if (cnt == 1) rad = 22;
    int dy = std::min(70, 380 / (maxD + 1));
    float x0 = 195 + (665 - dx * (cnt - 1)) / 2;
    std::vector<POINT> p(v.size());
    for (size_t i = 0; i < v.size(); i++) { p[i].x = (LONG)(x0 + v[i].ix * dx); p[i].y = 195 + v[i].depth * dy; }
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].l >= 0) Seg(p[i].x, p[i].y, p[v[i].l].x, p[v[i].l].y);
        if (v[i].r >= 0) Seg(p[i].x, p[i].y, p[v[i].r].x, p[v[i].r].y);
    }
    for (size_t i = 0; i < v.size(); i++) {
        Box(p[i].x - rad, p[i].y - rad, p[i].x + rad, p[i].y + rad, TreeColor(v[i].key), N(v[i].key), true);
        if (showBF) {
            std::string s = "bf=" + (v[i].bf > 0 ? "+" + N(v[i].bf) : N(v[i].bf));
            CapTxt(p[i].x - 32, p[i].y + rad + 1, p[i].x + 32, p[i].y + rad + 17, s);
        }
    }
}
void DrawBST() { std::vector<TNode> v; int ix = 0; BuildT(bstRoot, 0, ix, v); DrawTree(v, ix, false, "bst::node  (binary search tree)"); }
void DrawAVL() { std::vector<TNode> v; int ix = 0; BuildT(avlRoot, 0, ix, v); DrawTree(v, ix, true, "avl::Node  (balance factor shown under each node)"); }

// ---- graph ----
const POINT gpos[GRAPH_V] = { {520, 190}, {380, 270}, {660, 270}, {300, 380}, {450, 380}, {590, 380}, {740, 380}, {520, 490} };
void DrawGraph() {
    for (int u = 0; u < GRAPH_V; u++)
        for (int v : graphObj.adjlist[u])
            if (u < v) Seg(gpos[u].x, gpos[u].y, gpos[v].x, gpos[v].y);
    for (int i = 0; i < GRAPH_V; i++) {
        bool visited = false, active = false;
        for (int k = 0; k <= currentStep && k < (int)travOrder.size(); k++)
            if (travOrder[k] == i) { visited = true; if (k == currentStep) active = true; }
        Box(gpos[i].x - 22, gpos[i].y - 22, gpos[i].x + 22, gpos[i].y + 22, active ? C_HI : (visited ? C_VIS : C_NORM), N(i), true);
    }
    if (!travOrder.empty()) {
        std::string seq = travLabel + ": ";
        for (int k = 0; k <= currentStep && k < (int)travOrder.size(); k++) seq += N(travOrder[k]) + " ";
        Txt(215, 565, seq);
    }
}

// ---- hashing: four backend tables side by side ----
void DrawOpenTable(hashing::OpenHash& h, int y0, const char* title) {
    const int x0 = 215, w = 50, hh = 34;
    Txt(x0, y0, title);
    for (int i = 0; i < h.n; i++) {
        int x = x0 + i * (w + 4);
        CapTxt(x, y0 + 22, x + w, y0 + 38, "[" + N(i) + "]");
        bool occ = h.t[i] != -1;
        Box(x, y0 + 40, x + w, y0 + 40 + hh, occ ? (h.t[i] == highlightedKey ? C_HI : C_NORM) : C_EMPTY, occ ? N(h.t[i]) : "-");
    }
}
void DrawHashTable() {
    DrawOpenTable(hLin,  135, "OpenHash::linearInsert    (key + 1) % n");
    DrawOpenTable(hQuad, 222, "OpenHash::quadraticInsert (h + i*i) % n");
    DrawOpenTable(hDbl,  309, "OpenHash::doubleInsert     (h1 + i*h2) % n");
    const int x0 = 215, w = 50, y0 = 396;
    Txt(x0, y0, "HashMapTable  (separate chaining, key % n)");
    for (int i = 0; i < hChain.table_size; i++) {
        int x = x0 + i * (w + 4);
        CapTxt(x, y0 + 22, x + w, y0 + 38, "[" + N(i) + "]");
        int k = 0;
        for (int key : hChain.table[i]) {
            if (k == 4) { CapTxt(x, y0 + 40 + k * 28, x + w, y0 + 62 + k * 28, "..."); break; }
            Box(x, y0 + 40 + k * 28, x + w, y0 + 62 + k * 28, key == highlightedKey ? C_HI : C_NORM, N(key));
            k++;
        }
        if (k == 0) Box(x, y0 + 40, x + w, y0 + 62, C_EMPTY, "-");
    }
}

// ---- code panel: the backend function behind the last button pressed ----
void GetSnippet(const char*& title, std::vector<const char*>& lines) {
    int a = lastAct;
    switch (currentMode) {
    case MODE_SLL:
        if (a == 1) { title = "LinkedList::push_front(val)"; lines = { "Node *n = new Node(val);", "n->next = head;", "head = n;" }; }
        else if (a == 2) { title = "LinkedList::insertion(prevNode, newNode)"; lines = { "newNode->next = prevNode->next;", "prevNode->next = newNode;" }; }
        else if (a == 3) { title = "LinkedList::removeValue(value)"; lines = { "if (head->data == value) { pop_front(); }", "prev = node before 'value'", "deletion(prev, target);   // unlink", "delete target;" }; }
        else if (a == 4) { title = "LinkedList::pop_front()"; lines = { "Node *t = head;", "head = head->next;", "delete t;" }; }
        else if (a == 5) { title = "LinkedList::pop_back()"; lines = { "Node *t = head;", "while (t->next->next) t = t->next;", "delete t->next;", "t->next = nullptr;" }; }
        else if (a == 6) { title = "LinkedList::search(key)"; lines = { "Node *itr = head;", "while (itr != nullptr) {", "  if (itr->data == key) return true;", "  itr = itr->next;", "}", "return false;" }; }
        else { title = "LinkedList::push_back(val)"; lines = { "Node *n = new Node(val);", "if (!head) { head = n; return; }", "Node *t = head;", "while (t->next) t = t->next;", "t->next = n;" }; }
        break;
    case MODE_DLL:
        if (a == 1) { title = "doubly_list::insertFront(&head, data)"; lines = { "newNode->next = (*head);", "newNode->prev = NULL;", "if ((*head) != NULL) (*head)->prev = newNode;", "(*head) = newNode;" }; }
        else if (a == 2) { title = "doubly_list::insertAfter(prev_node, data)"; lines = { "newNode->next = prev_node->next;", "prev_node->next = newNode;", "newNode->prev = prev_node;", "if (newNode->next != NULL)", "  newNode->next->prev = newNode;" }; }
        else if (a == 3) { title = "doubly_list::deleteNode(&head, del_node)"; lines = { "if (*head == del_node) *head = del_node->next;", "if (del_node->next != NULL)", "  del_node->next->prev = del_node->prev;", "if (del_node->prev != NULL)", "  del_node->prev->next = del_node->next;", "free(del_node);" }; }
        else if (a == 4) { title = "doubly_list::findNode(head, key)"; lines = { "struct Node *t = head;", "while (t != NULL && t->data != key)", "  t = t->next;", "return t;" }; }
        else { title = "doubly_list::insertEnd(&head, data)"; lines = { "Node *newNode = new Node;", "newNode->data = data; newNode->next = NULL;", "if (*head == NULL) { *head = newNode; return; }", "while (temp->next != NULL) temp = temp->next;", "temp->next = newNode; newNode->prev = temp;" }; }
        break;
    case MODE_STACK:
        if (!stackUseLL) {
            if (a == 1) { title = "stack_ds::arr::pop()"; lines = { "if (isempty()) cout << \"Stack is empty!\";", "else top--;" }; }
            else if (a == 2) { title = "stack_ds::arr::show_top()"; lines = { "if (isempty()) cout << \"Stack is empty!\";", "else cout << A[top];" }; }
            else { title = "stack_ds::arr::push(value)"; lines = { "if (top == capacity - 1)", "  cout << \"Stack Overflow!\";", "else { top++; A[top] = value; }" }; }
        } else {
            if (a == 1) { title = "stack_ds::ll::pop()"; lines = { "if (top == NULL) cout << \"Underflow\";", "Node *t = top;", "top = top->next;", "delete t; count--;" }; }
            else if (a == 2) { title = "stack_ds::ll::show_top()"; lines = { "if (top == NULL) cout << \"Stack is empty!\";", "else cout << top->data;" }; }
            else { title = "stack_ds::ll::push(val)"; lines = { "if (count == size) cout << \"Overflow\";", "newnode->data = val;", "newnode->next = top;", "top = newnode; count++;" }; }
        }
        break;
    case MODE_QUEUE:
        if (!queueUseLL) {
            if (a == 1) { title = "queue_ds::Queue::deQueue()"; lines = { "value = myqueue[front];", "if (front >= rear) front = rear = -1;", "else front++;" }; }
            else { title = "queue_ds::Queue::enQueue(value)"; lines = { "if (isFull()) cout << \"Overflow\";", "if (front == -1) front = 0;", "rear++;", "myqueue[rear] = value;" }; }
        } else {
            if (a == 1) { title = "queue_ds::ll::Delete()"; lines = { "temp = front;", "temp = temp->next;", "delete front;", "front = temp; count--;" }; }
            else { title = "queue_ds::ll::Insert(val)"; lines = { "if (count == size) cout << \"Overflow\";", "temp = new node; temp->data = val;", "rear->next = temp; rear = temp;", "count++;" }; }
        }
        break;
    case MODE_SORT:
        if (sortAlgo == 1) { title = "sorting_basic::insertionSort"; lines = { "for (int step = 1; step < size; step++) {", "  int key = array[step]; int j = step - 1;", "  while (j >= 0 && key < array[j])", "    { array[j + 1] = array[j]; --j; }", "  array[j + 1] = key;", "}" }; }
        else if (sortAlgo == 2) { title = "sorting_basic::selectionSort"; lines = { "for (int step = 0; step < size - 1; step++) {", "  int min_idx = step;", "  for (int i = step + 1; i < size; i++)", "    if (array[i] < array[min_idx]) min_idx = i;", "  swapInts(&array[min_idx], &array[step]);", "}" }; }
        else if (sortAlgo == 3) { title = "sorting_advanced::mergeSort"; lines = { "if (begin >= end) return;", "int mid = (begin + end) / 2;", "mergeSort(array, begin, mid);", "mergeSort(array, mid + 1, end);", "merge(array, begin, mid, end);" }; }
        else if (sortAlgo == 4) { title = "sorting_advanced::quickSort / partition"; lines = { "pivot = arr[high];  i = low - 1;", "for (j = low; j <= high - 1; j++)", "  if (arr[j] < pivot) swap(arr[++i], arr[j]);", "swap(arr[i + 1], arr[high]);", "quickSort(arr, low, pi - 1);", "quickSort(arr, pi + 1, high);" }; }
        else { title = "sorting_basic::bubbleSort"; lines = { "for (int step = 0; step < size - 1; ++step)", "  for (int i = 0; i < size - step - 1; ++i)", "    if (array[i] > array[i + 1])", "      swap(array[i], array[i + 1]);" }; }
        break;
    case MODE_BST:
        if (a == 1) { title = "bst::deleteNode(root, key)"; lines = { "if (key < root->key) go left", "else if (key > root->key) go right", "else if one child missing: free + return child", "else: copy minValueNode(root->right),", "      delete that node from the right subtree" }; }
        else if (a == 2) { title = "bst::search(root, number)"; lines = { "if (root == NULL) return NULL;", "if (number == root->key) return root;", "if (number < root->key)", "  return search(root->left, number);", "return search(root->right, number);" }; }
        else if (a == 3) { title = "bst::inorder(root)   Left Root Right"; lines = { "if (root != NULL) {", "  inorder(root->left);", "  cout << root->key;", "  inorder(root->right);", "}" }; }
        else if (a == 4) { title = "bst::preorder(root)   Root Left Right"; lines = { "if (root != NULL) {", "  cout << root->key;", "  preorder(root->left);", "  preorder(root->right);", "}" }; }
        else if (a == 5) { title = "bst::postorder(root)   Left Right Root"; lines = { "if (root != NULL) {", "  postorder(root->left);", "  postorder(root->right);", "  cout << root->key;", "}" }; }
        else { title = "bst::insert(node, key)"; lines = { "if (node == NULL) return newNode(key);", "if (key < node->key)", "  node->left = insert(node->left, key);", "else", "  node->right = insert(node->right, key);", "return node;" }; }
        break;
    case MODE_AVL:
        if (a == 1) { title = "avl::deleteNode(root, key)"; lines = { "BST delete, then:", "root->height = 1 + max(h(left), h(right));", "bf = getBalanceFactor(root);", "bf > 1  : rightRotate (or left+right)", "bf < -1 : leftRotate  (or right+left)" }; }
        else if (a == 2) { title = "avl::search(root, key)"; lines = { "Node *cur = root;", "while (cur != NULL && cur->key != key)", "  cur = key < cur->key ? cur->left : cur->right;", "return cur;" }; }
        else if (a == 3) { title = "avl::leftRotate(x)"; lines = { "Node *y = x->right;", "Node *T2 = y->left;", "y->left = x;", "x->right = T2;", "update heights of x, then y", "return y;" }; }
        else if (a == 4) { title = "avl::rightRotate(y)"; lines = { "Node *x = y->left;", "Node *T2 = x->right;", "x->right = y;", "y->left = T2;", "update heights of y, then x", "return x;" }; }
        else { title = "avl::insertNode(node, key)"; lines = { "if (node == NULL) return newNode(key);", "BST insert left / right (ignore duplicates)", "node->height = 1 + max(h(left), h(right));", "int bf = getBalanceFactor(node);", "bf > 1  : LL -> rightRotate, LR -> left+right", "bf < -1 : RR -> leftRotate,  RL -> right+left", "return node;" }; }
        break;
    case MODE_GRAPH:
        if (a == 1) { title = "GraphBFS::BFS(s)"; lines = { "visited[s] = true; queue.push_back(s);", "while (!queue.empty()) {", "  s = queue.front(); cout << s;", "  queue.pop_front();", "  for each neighbour i of s:", "    if (!visited[i]) { visited[i] = true;", "                       queue.push_back(i); }", "}" }; }
        else if (a == 2) { title = "GraphDFS::dfs_util(s, visited)"; lines = { "visited[s] = true; cout << s;", "for (itr = adj[s].begin(); ...)", "  if (!visited[*itr])", "    dfs_util(*itr, visited);" }; }
        else if (a == 3) { title = "GraphM::DFSUtil(s, dfs, visited)"; lines = { "visited[s] = true; dfs.push_back(s);", "for (int i = 0; i < v; i++)", "  if (adj[s][i] && !visited[i])", "    DFSUtil(i, dfs, visited);" }; }
        else { title = "graph::addedge(u, v, bi)"; lines = { "adjlist[u].push_back(v);", "if (bi) adjlist[v].push_back(u);" }; }
        break;
    case MODE_HASH:
        if (a == 1) { title = "HashMapTable::insertElement(key)"; lines = { "int index = hashFunction(key);   // key % size", "table[index].push_back(key);" }; }
        else if (a == 3) { title = "OpenHash::quadraticInsert(data)"; lines = { "int h = data % n;", "for (int i = 0; i < n; i++) {", "  int idx = (h + i * i) % n;", "  if (t[idx] == -1) { t[idx] = data; return; }", "}" }; }
        else if (a == 4) { title = "OpenHash::doubleInsert(k)"; lines = { "int h1 = k % n, h2 = 1 + (k % 5);", "for (int i = 0; i < n; i++) {", "  int idx = (h1 + i * h2) % n;", "  if (t[idx] == -1) { t[idx] = k; return; }", "}" }; }
        else if (a == 5) { title = "HashMapTable::deleteElement(key)"; lines = { "int index = hashFunction(key);", "find key in table[index]", "if found: table[index].erase(i);" }; }
        else if (a == 6) { title = "OpenHash::linearSearch(data)"; lines = { "int key = data % n;", "for (int i = 0; i < n; i++) {", "  if (t[key] == data) return key;", "  if (t[key] == -1) return -1;", "  key = (key + 1) % n;", "}" }; }
        else { title = "OpenHash::linearInsert(data)"; lines = { "int key = data % n;", "for (int i = 0; i < n; i++) {", "  if (t[key] == -1) { t[key] = data; return; }", "  key = (key + 1) % n;", "}" }; }
        break;
    default: break;
    }
}
void DrawCodePanel(RECT panelRect) {
    HBRUSH bgBrush = CreateSolidBrush(RGB(245, 245, 245));
    FillRect(NULL, &panelRect, bgBrush);
    DeleteObject(bgBrush);
    const char* title = "";
    std::vector<const char*> lines;
    GetSnippet(title, lines);
    int y = panelRect.top + 15;
    Txt(panelRect.left + 15, y, title);
    for (size_t i = 0; i < lines.size(); i++) Txt(panelRect.left + 15, panelRect.top + 48 + (int)(i * 22), lines[i]);
    if (currentMode == MODE_GRAPH) {                       // adjacency list printed by graph::print()
        Capture c;
        graphObj.print();
        std::istringstream in(c.raw());
        std::string ln;
        int row = 0;
        Txt(panelRect.left + 15, panelRect.top + 260, "graph::print()  (adjacency list)");
        while (std::getline(in, ln)) Txt(panelRect.left + 15, panelRect.top + 290 + 20 * row++, ln);
    }
}

// ==================== HOME PAGE ====================
void DrawHome() {
    RECT box = { 440, 150, 1000, 540 };
    Panel(&box);
    const float L = 450, R = 990;
    Para("Data Structures & Algorithms", L, 168, R, 218, 0, 1.f, true);
    g->DrawLine(D2D1::Point2F(520, 262), D2D1::Point2F(920, 262), Ink(0, .3f), 1);

    Para("Muhammad Umar Saleem", L, 282, R, 306, 2, 1.f, true);
    Para("BSAI, GIKI  |  Reg 2025646", L, 312, R, 336, 1, .85f, true);
    Para("Instructor: Sir Qasim Riaz", L, 346, R, 370, 1, .85f, true);
    Para("Lab instructors:", L, 380, R, 404, 1, .85f, true);
    Para("Muhammad Naeem", L, 406, R, 430, 1, .85f, true);
    Para("Asadullah Amin", L, 432, R, 456, 1, .85f, true);

    g->DrawLine(D2D1::Point2F(520, 476), D2D1::Point2F(920, 476), Ink(0, .3f), 1);
    Para("Space: play/pause     < / > : step     Enter: first operation     Esc: exit", L, 492, R, 514, 3, .6f, true);
}

// ==================== UI SYNC HELPERS ====================
bool Needs2nd() { return currentMode == MODE_SLL || currentMode == MODE_DLL || currentMode == MODE_GRAPH; }

// hide the operation / playback controls on the home page, show them elsewhere
BOOL CALLBACK ShowHideEnum(HWND h, LPARAM show) {
    int id = GetDlgCtrlID(h);
    if (id >= 100 && id <= 109) return TRUE;   // menu buttons always stay
    if (show && id >= 200 && id < 200 + NUM_ACTIONS) {  // unused "-" buttons stay hidden
        char t[16]; GetWindowTextA(h, t, 16);
        if (t[0] == '-' && t[1] == 0) { ShowWindow(h, SW_HIDE); return TRUE; }
    }
    if (h == hEditVal2 || h == hLbl2) show = show && Needs2nd();   // 2nd value only where the backend needs two
    ShowWindow(h, show ? SW_SHOW : SW_HIDE);
    return TRUE;
}
void ApplyHomeVisibility(HWND hwnd) { EnumChildWindows(hwnd, ShowHideEnum, currentMode != MODE_HOME); }

void UpdatePlaybackLabels() {
    char sBuf[32];
    sprintf(sBuf, "%.2gx", speeds[speedIdx]);
    SetWindowTextA(hLblSpeed, sBuf);
    char stBuf[64];
    sprintf(stBuf, "Step %d / %d", (totalSteps > 0 ? currentStep + 1 : 0), (totalSteps > 0 ? totalSteps : 1));
    SetWindowTextA(hLblStep, stBuf);
    SetWindowTextA(hBtnPlay, isPlaying ? "Pause" : "Play");
}

void UpdateActionButtonsForMode() {
    const char* L[NUM_ACTIONS];
    for (int i = 0; i < NUM_ACTIONS; i++) L[i] = "-";
    const char* hint = "";
    auto set = [&](std::initializer_list<const char*> l) { int i = 0; for (auto s : l) L[i++] = s; };
    switch (currentMode) {
    case MODE_SLL:   set({ "Push Back", "Push Front", "Insert After", "Delete", "Pop Front", "Pop Back", "Search", "Random", "Clear" });
                     hint = "Value = number.   2nd = 'after' value (Insert After only)"; break;
    case MODE_DLL:   set({ "Insert End", "Insert Front", "Insert After", "Delete", "Search", "Random", "Clear" });
                     hint = "Value = number.   2nd = 'after' value (Insert After only)"; break;
    case MODE_STACK: set({ "Push", "Pop", "Peek", "Random", "Clear", stackUseLL ? "Impl: List" : "Impl: Array" });
                     hint = "Switch Impl to compare stack_ds::arr and stack_ds::ll (capacity 15)"; break;
    case MODE_QUEUE: set({ "Enqueue", "Dequeue", "Random", "Clear", queueUseLL ? "Impl: List" : "Impl: Array" });
                     hint = "Switch Impl to compare queue_ds::ll and queue_ds::Queue (capacity 15)"; break;
    case MODE_SORT:  set({ "Add Val", "Bubble", "Insertion", "Selection", "Merge", "Quick", "Randomize", "Clear" });
                     hint = "Add Val appends to the input array (max 12); a sort animates the backend function"; break;
    case MODE_BST:   set({ "Insert", "Delete", "Search", "Inorder", "Preorder", "Postorder", "Example", "Random", "Clear" });
                     hint = "Traversals replay the order printed by bst::inorder / preorder / postorder"; break;
    case MODE_AVL:   set({ "Insert", "Delete", "Search", "Rotate Left", "Rotate Right", "Example", "Random", "Clear" });
                     hint = "Rotate: Value = node to rotate about (avl::leftRotate / rightRotate)"; break;
    case MODE_GRAPH: set({ "Add Edge", "BFS", "DFS (list)", "DFS (matrix)", "Reset Graph", "Clear" });
                     hint = "Value = start vertex for BFS/DFS (0-7).  Add Edge: Value and 2nd"; break;
    case MODE_HASH:  set({ "Insert All", "Chaining", "Linear", "Quadratic", "Double", "Delete (chain)", "Search", "Random", "Clear" });
                     hint = "Table size 11, keys >= 0.  Open addressing has no delete in the backend"; break;
    default: break;
    }
    for (int i = 0; i < NUM_ACTIONS; i++) {
        SetWindowTextA(hActionBtns[i], L[i]);
        bool unused = (L[i][0] == '-' && L[i][1] == 0);
        ShowWindow(hActionBtns[i], (unused || currentMode == MODE_HOME) ? SW_HIDE : SW_SHOW);
        InvalidateRect(hActionBtns[i], NULL, TRUE);
    }
    SetWindowTextA(hLblHint, hint);
}

void StartPlayback(HWND hwnd, int steps) {
    currentStep = 0;
    totalSteps = steps < 1 ? 1 : steps;
    isPlaying = totalSteps > 1;
    if (isPlaying) SetTimer(hwnd, 1, timerDelays[speedIdx], NULL); else KillTimer(hwnd, 1);
    UpdatePlaybackLabels();
}
void ResetPlayback(HWND hwnd) {
    travOrder.clear(); sortFrames.clear();
    isPlaying = false; KillTimer(hwnd, 1);
    currentStep = 0; totalSteps = 1;
}
void Report(const Capture& c, const std::string& ok) { std::string t = c.text(); statusMsg = t.empty() ? ok : t; }
bool Need(bool has) { if (!has) statusMsg = "Enter a value in the Value box first."; return has; }
int Rnd() { return rand() % 99 + 1; }

struct Args { int v1, v2; bool h1, h2; };

// ==================== ACTIONS: every one of them is a call into ds_manual.cpp ====================
void ActSLL(int act, const Args& a) {
    switch (act) {
    case 0: if (!Need(a.h1)) return; sllObj.push_back(a.v1); highlightedKey = a.v1; statusMsg = "push_back(" + N(a.v1) + ")"; break;
    case 1: if (!Need(a.h1)) return; sllObj.push_front(a.v1); highlightedKey = a.v1; statusMsg = "push_front(" + N(a.v1) + ")"; break;
    case 2: {
        if (!Need(a.h1)) return;
        if (!a.h2) { statusMsg = "Enter the node to insert after in the 2nd box."; return; }
        singly_list::Node* prev = sllObj.findNode(a.v2);
        if (!prev) { statusMsg = "Value " + N(a.v2) + " not found"; return; }
        sllObj.insertion(prev, new singly_list::Node(a.v1));
        highlightedKey = a.v1; statusMsg = "insertion(): " + N(a.v1) + " inserted after " + N(a.v2); break; }
    case 3: if (!Need(a.h1)) return;
        statusMsg = sllObj.removeValue(a.v1) ? "Deleted " + N(a.v1) : "Value " + N(a.v1) + " not found"; highlightedKey = NO_KEY; break;
    case 4: if (sllObj.empty()) { statusMsg = "List is empty"; return; } sllObj.pop_front(); statusMsg = "pop_front()"; break;
    case 5: if (sllObj.empty()) { statusMsg = "List is empty"; return; } sllObj.pop_back(); statusMsg = "pop_back()"; break;
    case 6: if (!Need(a.h1)) return;
        if (sllObj.search(a.v1)) { highlightedKey = a.v1; statusMsg = "search(" + N(a.v1) + ") -> found"; }
        else { highlightedKey = NO_KEY; statusMsg = "search(" + N(a.v1) + ") -> not found"; } break;
    case 7: { int r = Rnd(); sllObj.push_back(r); highlightedKey = r; statusMsg = "push_back(" + N(r) + ")"; break; }
    case 8: sllObj.clear(); highlightedKey = NO_KEY; statusMsg = "List cleared"; break;
    }
}
void ActDLL(int act, const Args& a) {
    switch (act) {
    case 0: if (!Need(a.h1)) return; doubly_list::insertEnd(&dllHead, a.v1); highlightedKey = a.v1; statusMsg = "insertEnd(" + N(a.v1) + ")"; break;
    case 1: if (!Need(a.h1)) return; doubly_list::insertFront(&dllHead, a.v1); highlightedKey = a.v1; statusMsg = "insertFront(" + N(a.v1) + ")"; break;
    case 2: {
        if (!Need(a.h1)) return;
        if (!a.h2) { statusMsg = "Enter the node to insert after in the 2nd box."; return; }
        doubly_list::Node* t = doubly_list::findNode(dllHead, a.v2);
        if (!t) { statusMsg = "Value " + N(a.v2) + " not found"; return; }
        doubly_list::insertAfter(t, a.v1);
        highlightedKey = a.v1; statusMsg = "insertAfter(): " + N(a.v1) + " inserted after " + N(a.v2); break; }
    case 3: {
        if (!Need(a.h1)) return;
        doubly_list::Node* t = doubly_list::findNode(dllHead, a.v1);
        if (!t) { statusMsg = "Value " + N(a.v1) + " not found"; return; }
        doubly_list::deleteNode(&dllHead, t); highlightedKey = NO_KEY; statusMsg = "deleteNode(" + N(a.v1) + ")"; break; }
    case 4: {
        if (!Need(a.h1)) return;
        doubly_list::Node* t = doubly_list::findNode(dllHead, a.v1);
        highlightedKey = t ? a.v1 : NO_KEY; statusMsg = "findNode(" + N(a.v1) + ") -> " + (t ? "found" : "not found"); break; }
    case 5: { int r = Rnd(); doubly_list::insertEnd(&dllHead, r); highlightedKey = r; statusMsg = "insertEnd(" + N(r) + ")"; break; }
    case 6: while (dllHead) doubly_list::deleteNode(&dllHead, dllHead); highlightedKey = NO_KEY; statusMsg = "List cleared"; break;
    }
}
void ActStack(int act, const Args& a) {
    Capture c;
    switch (act) {
    case 0: if (!Need(a.h1)) return; if (stackUseLL) stack_ds::ll::push(a.v1); else stack_ds::arr::push(a.v1); Report(c, "push(" + N(a.v1) + ")"); break;
    case 1: if (stackUseLL) stack_ds::ll::pop(); else stack_ds::arr::pop(); Report(c, "pop()"); break;
    case 2: if (stackUseLL) stack_ds::ll::show_top(); else stack_ds::arr::show_top(); Report(c, ""); break;
    case 3: { int r = Rnd(); if (stackUseLL) stack_ds::ll::push(r); else stack_ds::arr::push(r); Report(c, "push(" + N(r) + ")"); break; }
    case 4: if (stackUseLL) stack_ds::ll::clear(); else stack_ds::arr::clear(); statusMsg = "Stack cleared"; break;
    case 5: stackUseLL = !stackUseLL; statusMsg = stackUseLL ? "Now showing stack_ds::ll" : "Now showing stack_ds::arr"; break;
    }
}
void ActQueue(int act, const Args& a) {
    Capture c;
    switch (act) {
    case 0: if (!Need(a.h1)) return; if (queueUseLL) queue_ds::ll::Insert(a.v1); else arrQ.enQueue(a.v1); Report(c, "enqueue(" + N(a.v1) + ")"); break;
    case 1: if (queueUseLL) queue_ds::ll::Delete(); else arrQ.deQueue(); Report(c, "dequeue()"); break;
    case 2: { int r = Rnd(); if (queueUseLL) queue_ds::ll::Insert(r); else arrQ.enQueue(r); Report(c, "enqueue(" + N(r) + ")"); break; }
    case 3: if (queueUseLL) { while (queue_ds::ll::front) queue_ds::ll::Delete(); } else arrQ.clear(); statusMsg = "Queue cleared"; break;
    case 4: queueUseLL = !queueUseLL; statusMsg = queueUseLL ? "Now showing queue_ds::ll" : "Now showing queue_ds::Queue (array)"; break;
    }
}
void RunSort(HWND hwnd, int algo) {
    if (sortArr.size() < 2) { statusMsg = "Need at least 2 values to sort."; return; }
    std::vector<int> buf = sortArr;
    int n = sortN = (int)buf.size();
    sortFrames.clear();
    sortFrames.push_back({ buf, -1, -1 });
    sortTrace = OnSortStep;                       // backend observer hook (ds_manual.cpp)
    switch (algo) {
    case 0: sorting_basic::bubbleSort(buf.data(), n); break;
    case 1: sorting_basic::insertionSort(buf.data(), n); break;
    case 2: sorting_basic::selectionSort(buf.data(), n); break;
    case 3: sorting_advanced::mergeSort(buf.data(), 0, n - 1); break;
    case 4: sorting_advanced::quickSort(buf.data(), 0, n - 1); break;
    }
    sortTrace = nullptr;
    sortFrames.push_back({ buf, -1, -1 });
    static const char* names[] = { "Bubble sort", "Insertion sort", "Selection sort", "Merge sort", "Quick sort" };
    sortAlgo = algo;
    statusMsg = std::string(names[algo]) + ": " + N((int)sortFrames.size()) + " steps recorded from the backend" +
                (std::is_sorted(buf.begin(), buf.end()) ? "" : "  (RESULT NOT SORTED!)");
    StartPlayback(hwnd, (int)sortFrames.size());
}
void ActSort(HWND hwnd, int act, const Args& a) {
    switch (act) {
    case 0: if (!Need(a.h1)) return;
        if (sortArr.size() >= 12) { statusMsg = "Array is full (12 values)"; return; }
        sortArr.push_back(a.v1); ResetPlayback(hwnd); statusMsg = "Value added"; break;
    case 1: case 2: case 3: case 4: case 5: RunSort(hwnd, act - 1); break;
    case 6: sortArr.clear(); for (int i = 0; i < 8; i++) sortArr.push_back(rand() % 90 + 10); ResetPlayback(hwnd); statusMsg = "Randomized"; break;
    case 7: sortArr.clear(); ResetPlayback(hwnd); statusMsg = "Cleared"; break;
    }
}
void ClearBST() { while (bstRoot) bstRoot = bst::deleteNode(bstRoot, bstRoot->key); }
void ClearAVL() { while (avlRoot) avlRoot = avl::deleteNode(avlRoot, avlRoot->key); }
void ActBST(HWND hwnd, int act, const Args& a) {
    switch (act) {
    case 0: if (!Need(a.h1)) return; bstRoot = bst::insert(bstRoot, a.v1); highlightedKey = a.v1; statusMsg = "insert(" + N(a.v1) + ")"; break;
    case 1: if (!Need(a.h1)) return;
        if (!bst::search(bstRoot, a.v1)) { statusMsg = "Value " + N(a.v1) + " not found"; return; }
        bstRoot = bst::deleteNode(bstRoot, a.v1); highlightedKey = NO_KEY; statusMsg = "deleteNode(" + N(a.v1) + ")"; break;
    case 2: if (!Need(a.h1)) return;
        if (bst::search(bstRoot, a.v1)) { highlightedKey = a.v1; statusMsg = "search(" + N(a.v1) + ") -> found"; }
        else { highlightedKey = NO_KEY; statusMsg = "search(" + N(a.v1) + ") -> not found"; } break;
    case 3: case 4: case 5: {
        if (!bstRoot) { statusMsg = "Tree is empty"; return; }
        Capture c;                                // the backend prints the traversal; we replay it
        if (act == 3) bst::inorder(bstRoot); else if (act == 4) bst::preorder(bstRoot); else bst::postorder(bstRoot);
        travOrder = ParseInts(c.raw());
        travLabel = act == 3 ? "Inorder" : act == 4 ? "Preorder" : "Postorder";
        highlightedKey = NO_KEY;
        std::string s = travLabel + ": ";
        for (int k : travOrder) s += N(k) + " ";
        statusMsg = s;
        StartPlayback(hwnd, (int)travOrder.size());
        return; }
    case 6: { ClearBST(); int ex[] = { 8, 3, 1, 6, 7, 10, 14, 4 }; for (int k : ex) bstRoot = bst::insert(bstRoot, k); statusMsg = "Manual example tree loaded"; break; }
    case 7: { int r = Rnd(); bstRoot = bst::insert(bstRoot, r); highlightedKey = r; statusMsg = "insert(" + N(r) + ")"; break; }
    case 8: ClearBST(); highlightedKey = NO_KEY; statusMsg = "Tree cleared"; break;
    }
    ResetPlayback(hwnd);                          // structure changed -> old traversal is stale
}
void ActAVL(int act, const Args& a) {
    switch (act) {
    case 0: if (!Need(a.h1)) return; avlRoot = avl::insertNode(avlRoot, a.v1); highlightedKey = a.v1; statusMsg = "insertNode(" + N(a.v1) + ")"; break;
    case 1: if (!Need(a.h1)) return;
        if (!avl::search(avlRoot, a.v1)) { statusMsg = "Value " + N(a.v1) + " not found"; return; }
        avlRoot = avl::deleteNode(avlRoot, a.v1); highlightedKey = NO_KEY; statusMsg = "deleteNode(" + N(a.v1) + ")  (tree rebalanced)"; break;
    case 2: if (!Need(a.h1)) return;
        if (avl::search(avlRoot, a.v1)) { highlightedKey = a.v1; statusMsg = "search(" + N(a.v1) + ") -> found"; }
        else { highlightedKey = NO_KEY; statusMsg = "search(" + N(a.v1) + ") -> not found"; } break;
    case 3: case 4: {
        if (!Need(a.h1)) return;
        int st = 0;
        avlRoot = avl::rotateAbout(avlRoot, a.v1, act == 3, st);
        if (st == 1) statusMsg = "Node " + N(a.v1) + " not found";
        else if (st == 2) statusMsg = act == 3 ? "Cannot rotate left: node has no right child" : "Cannot rotate right: node has no left child";
        else { highlightedKey = a.v1; statusMsg = std::string(act == 3 ? "leftRotate" : "rightRotate") + " about " + N(a.v1) + " done"; }
        break; }
    case 5: { ClearAVL(); int ex[] = { 10, 20, 30, 40, 50, 25 }; for (int k : ex) avlRoot = avl::insertNode(avlRoot, k); statusMsg = "Example loaded (inserts trigger rotations)"; break; }
    case 6: { int r = Rnd(); avlRoot = avl::insertNode(avlRoot, r); highlightedKey = r; statusMsg = "insertNode(" + N(r) + ")"; break; }
    case 7: ClearAVL(); highlightedKey = NO_KEY; statusMsg = "Tree cleared"; break;
    }
}
void RebuildGraphs(bool defaults) {
    graphObj = graph_algo::graph(GRAPH_V);
    gbfs = graph_algo::GraphBFS(GRAPH_V);
    gdfs = graph_algo::GraphDFS(GRAPH_V);
    gmat = graph_algo::GraphM(GRAPH_V);
    if (!defaults) return;
    int edges[][2] = { {0,1}, {0,2}, {1,3}, {1,4}, {2,5}, {2,6}, {4,7}, {5,7} };
    for (auto& e : edges) {                       // same four calls graph_algo::run() makes for every edge
        graphObj.addedge(e[0], e[1], true);
        gbfs.addEdge(e[0], e[1]); gbfs.addEdge(e[1], e[0]);
        gdfs.add_edge(e[0], e[1]);
        gmat.addEdge(e[0], e[1]);
    }
}
void ActGraph(HWND hwnd, int act, const Args& a) {
    int start = (a.h1 && a.v1 >= 0 && a.v1 < GRAPH_V) ? a.v1 : 0;
    switch (act) {
    case 0:
        if (!a.h1 || !a.h2 || a.v1 < 0 || a.v1 >= GRAPH_V || a.v2 < 0 || a.v2 >= GRAPH_V) { statusMsg = "Add Edge needs Value and 2nd, both 0-7."; return; }
        graphObj.addedge(a.v1, a.v2, true);
        gbfs.addEdge(a.v1, a.v2); gbfs.addEdge(a.v2, a.v1);
        gdfs.add_edge(a.v1, a.v2);
        gmat.addEdge(a.v1, a.v2);
        statusMsg = "Edge " + N(a.v1) + " - " + N(a.v2) + " added"; break;
    case 1: { Capture c; gbfs.BFS(start); travOrder = ParseInts(c.raw()); travLabel = "BFS Order"; break; }
    case 2: { Capture c; std::vector<bool> vis(GRAPH_V, false); gdfs.dfs_util(start, vis); travOrder = ParseInts(c.raw()); travLabel = "DFS Order"; break; }
    case 3: travOrder = gmat.DFS(start); travLabel = "DFS (matrix) Order"; break;
    case 4: RebuildGraphs(true);  statusMsg = "Default graph restored"; break;
    case 5: RebuildGraphs(false); statusMsg = "Graph cleared"; break;
    }
    if (act >= 1 && act <= 3) {
        std::string s = travLabel + " from " + N(start) + ": ";
        for (int k : travOrder) s += N(k) + " ";
        statusMsg = s;
        StartPlayback(hwnd, (int)travOrder.size());
    } else ResetPlayback(hwnd);
}
void ActHash(int act, const Args& a) {
    Capture c;
    auto insertAll = [&](int k) {
        hChain.insertElement(k); hLin.linearInsert(k); hQuad.quadraticInsert(k); hDbl.doubleInsert(k);
        highlightedKey = k;
    };
    bool insertOp = (act >= 0 && act <= 4);
    if (insertOp && act != 7 && !Need(a.h1)) return;
    if (insertOp && a.v1 < 0) { statusMsg = "Enter a non-negative key"; return; }
    switch (act) {
    case 0: insertAll(a.v1); Report(c, "Inserted " + N(a.v1) + " into all four tables"); break;
    case 1: hChain.insertElement(a.v1); highlightedKey = a.v1; statusMsg = "insertElement(" + N(a.v1) + ") -> bucket " + N(hChain.hashFunction(a.v1)); break;
    case 2: hLin.linearInsert(a.v1);    highlightedKey = a.v1; Report(c, "linearInsert(" + N(a.v1) + ")"); break;
    case 3: hQuad.quadraticInsert(a.v1); highlightedKey = a.v1; Report(c, "quadraticInsert(" + N(a.v1) + ")"); break;
    case 4: hDbl.doubleInsert(a.v1);    highlightedKey = a.v1; Report(c, "doubleInsert(" + N(a.v1) + ")"); break;
    case 5: if (!Need(a.h1)) return;
        if (!hChain.searchElement(a.v1)) { statusMsg = "Key " + N(a.v1) + " is not in the chaining table (open addressing has no delete)"; return; }
        hChain.deleteElement(a.v1); highlightedKey = NO_KEY; statusMsg = "deleteElement(" + N(a.v1) + ") - separate chaining only"; break;
    case 6: {
        if (!Need(a.h1)) return;
        int l = hLin.linearSearch(a.v1), q = hQuad.quadraticSearch(a.v1), d = hDbl.doubleSearch(a.v1);
        bool ch = hChain.searchElement(a.v1);
        highlightedKey = (l >= 0 || q >= 0 || d >= 0 || ch) ? a.v1 : NO_KEY;
        auto at = [](int i) { return i >= 0 ? "slot " + N(i) : std::string("no"); };
        statusMsg = "search(" + N(a.v1) + "):  chain " + (ch ? "bucket " + N(hChain.hashFunction(a.v1)) : "no") +
                    "  |  linear " + at(l) + "  |  quad " + at(q) + "  |  double " + at(d);
        break; }
    case 7: { int r = Rnd(); insertAll(r); Report(c, "Inserted " + N(r) + " into all four tables"); break; }
    case 8: hChain.clear(); hLin.clear(); hQuad.clear(); hDbl.clear(); highlightedKey = NO_KEY; statusMsg = "Tables cleared"; break;
    }
}

void DoAction(HWND hwnd, int act, const Args& a) {
    lastAct = act;
    switch (currentMode) {
    case MODE_SLL:   ActSLL(act, a); break;
    case MODE_DLL:   ActDLL(act, a); break;
    case MODE_STACK: ActStack(act, a); break;
    case MODE_QUEUE: ActQueue(act, a); break;
    case MODE_SORT:  ActSort(hwnd, act, a); break;
    case MODE_BST:   ActBST(hwnd, act, a); break;
    case MODE_AVL:   ActAVL(act, a); break;
    case MODE_GRAPH: ActGraph(hwnd, act, a); break;
    case MODE_HASH:  ActHash(act, a); break;
    default: break;
    }
}

void SeedInitialData() {
    srand((unsigned int)time(NULL));
    Capture quiet;                                // the backend prints while seeding; nobody needs to see it
    stack_ds::arr::capacity = 15;
    stack_ds::arr::A = new int[15];
    stack_ds::arr::top = -1;
    stack_ds::ll::size = 15;
    queue_ds::ll::size = 15;

    int initVals[] = { 40, 20, 60, 10, 30, 50, 70 };
    for (int v : initVals) {
        avlRoot = avl::insertNode(avlRoot, v);
        bstRoot = bst::insert(bstRoot, v);
        sllObj.push_back(v);
        doubly_list::insertEnd(&dllHead, v);
        stack_ds::arr::push(v);
        stack_ds::ll::push(v);
        arrQ.enQueue(v);
        queue_ds::ll::Insert(v);
        hChain.insertElement(v);
        hLin.linearInsert(v);
        hQuad.quadraticInsert(v);
        hDbl.doubleInsert(v);
    }
    RebuildGraphs(true);
}

const char* backendNames[] = {
    "", "Backend: singly_list::LinkedList", "Backend: doubly_list (insertFront / insertEnd / insertAfter / deleteNode)",
    "Backend: stack_ds::arr and stack_ds::ll", "Backend: queue_ds::Queue and queue_ds::ll",
    "Backend: sorting_basic and sorting_advanced", "Backend: bst (insert / deleteNode / search / traversals)",
    "Backend: avl (insertNode / deleteNode / rotations)", "Backend: graph_algo (graph, GraphBFS, GraphDFS, GraphM)",
    "Backend: hashing (HashMapTable, OpenHash)" };

// ==================== MAIN WINDOW PROCEDURE ====================
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            SeedInitialData();

            const char* navLabels[] = {
                "Home", "Singly Linked List", "Doubly Linked List", "Stack", "Queue",
                "Sorting", "Binary Search Tree", "AVL Tree", "Graph  BFS / DFS", "Hash Table"
            };
            for (int i = 0; i < 10; i++) {
                CreateWindowA("BUTTON", navLabels[i], WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
                    15, 65 + (i * 44), 160, 36, hwnd, (HMENU)(INT_PTR)(100 + i), NULL, NULL);
            }
            for (int i = 0; i < NUM_ACTIONS; i++) {
                hActionBtns[i] = CreateWindowA("BUTTON", "", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
                    195 + (i * 96), 55, 90, 32, hwnd, (HMENU)(INT_PTR)(200 + i), NULL, NULL);
            }

            CreateWindowA("STATIC", "Value:", WS_VISIBLE | WS_CHILD, 195, 102, 48, 22, hwnd, NULL, NULL, NULL);
            hEditVal = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER,
                245, 98, 105, 26, hwnd, NULL, NULL, NULL);
            hLbl2 = CreateWindowA("STATIC", "2nd:", WS_VISIBLE | WS_CHILD, 365, 102, 35, 22, hwnd, NULL, NULL, NULL);
            hEditVal2 = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER,
                402, 98, 75, 26, hwnd, NULL, NULL, NULL);
            hLblHint = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD, 495, 102, 750, 22, hwnd, NULL, NULL, NULL);

            CreateWindowA("BUTTON", "|<", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 195, 665, 42, 34, hwnd, (HMENU)301, NULL, NULL);
            CreateWindowA("BUTTON", "<",  WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 242, 665, 42, 34, hwnd, (HMENU)302, NULL, NULL);
            hBtnPlay = CreateWindowA("BUTTON", "Play", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 289, 665, 68, 34, hwnd, (HMENU)303, NULL, NULL);
            CreateWindowA("BUTTON", ">",  WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 362, 665, 42, 34, hwnd, (HMENU)304, NULL, NULL);
            CreateWindowA("BUTTON", ">|", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 409, 665, 42, 34, hwnd, (HMENU)305, NULL, NULL);

            CreateWindowA("STATIC", "Speed", WS_VISIBLE | WS_CHILD, 465, 673, 45, 22, hwnd, NULL, NULL, NULL);
            CreateWindowA("BUTTON", "-", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 515, 665, 34, 34, hwnd, (HMENU)306, NULL, NULL);
            hLblSpeed = CreateWindowA("STATIC", "1.0x", WS_VISIBLE | WS_CHILD | SS_CENTER, 554, 673, 42, 22, hwnd, NULL, NULL, NULL);
            CreateWindowA("BUTTON", "+", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 600, 665, 34, 34, hwnd, (HMENU)307, NULL, NULL);
            hLblStep = CreateWindowA("STATIC", "Step 1 / 1", WS_VISIBLE | WS_CHILD, 650, 673, 120, 22, hwnd, NULL, NULL, NULL);

            UpdateActionButtonsForMode();
            UpdatePlaybackLabels();
            ApplyHomeVisibility(hwnd);
            SetTimer(hwnd, 2, 16, NULL);   // 60 fps redraw
            break;
        }

        case WM_DRAWITEM: DrawButton((DRAWITEMSTRUCT*)lParam); return TRUE;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT: return CtlColor(wParam);

        case WM_TIMER: {
            if (wParam == 2) { InvalidateRect(hwnd, NULL, FALSE); break; }
            if (isPlaying) {
                if (currentStep + 1 < totalSteps) {
                    currentStep++;
                    UpdatePlaybackLabels();
                    InvalidateRect(hwnd, NULL, FALSE);
                } else {
                    isPlaying = false;
                    KillTimer(hwnd, 1);
                    UpdatePlaybackLabels();
                }
            }
            break;
        }

        case WM_LBUTTONDOWN: SetFocus(hwnd); break;
        case WM_ERASEBKGND: return 1;   // no flicker, WM_PAINT paints everything

        case WM_KEYDOWN: {
            if (currentMode == MODE_HOME && wParam != VK_ESCAPE) break;
            if (wParam == VK_SPACE) SendMessage(hwnd, WM_COMMAND, 303, 0);
            else if (wParam == VK_LEFT) SendMessage(hwnd, WM_COMMAND, 302, 0);
            else if (wParam == VK_RIGHT) SendMessage(hwnd, WM_COMMAND, 304, 0);
            else if (wParam == VK_RETURN) SendMessage(hwnd, WM_COMMAND, 200, 0);
            else if (wParam == VK_ESCAPE) DestroyWindow(hwnd);
            break;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);

            if (id >= 100 && id <= 109) {                       // ---- navigation ----
                currentMode = (DSMode)(id - 100);
                highlightedKey = NO_KEY;
                lastAct = 0;
                ResetPlayback(hwnd);
                statusMsg = backendNames[id - 100][0] ? backendNames[id - 100] : "Pick a data structure on the left.";
                for (int i = 0; i < 10; i++) InvalidateRect(GetDlgItem(hwnd, 100 + i), NULL, TRUE);
                UpdateActionButtonsForMode();
                UpdatePlaybackLabels();
                ApplyHomeVisibility(hwnd);
                InvalidateRect(hwnd, NULL, FALSE);
                SetFocus(hwnd);
                break;
            }

            if (id >= 200 && id < 200 + NUM_ACTIONS) {         // ---- operation buttons: forwarded to ds_manual ----
                char b1[32], b2[32];
                GetWindowTextA(hEditVal, b1, 32);
                GetWindowTextA(hEditVal2, b2, 32);
                Args a = { atoi(b1), atoi(b2), strlen(b1) > 0, strlen(b2) > 0 };
                DoAction(hwnd, id - 200, a);
                if (currentMode == MODE_STACK || currentMode == MODE_QUEUE) UpdateActionButtonsForMode();   // Impl toggle label
                SetWindowTextA(hEditVal, "");
                SetWindowTextA(hEditVal2, "");
                UpdatePlaybackLabels();
                InvalidateRect(hwnd, NULL, FALSE);
                SetFocus(hwnd);
                break;
            }

            if (id >= 100 && id != 0) SetFocus(hwnd);          // keep keyboard shortcuts working
            if (id == 301) { currentStep = 0; UpdatePlaybackLabels(); InvalidateRect(hwnd, NULL, FALSE); }
            else if (id == 302 && currentStep > 0) { currentStep--; UpdatePlaybackLabels(); InvalidateRect(hwnd, NULL, FALSE); }
            else if (id == 303) {
                isPlaying = !isPlaying;
                if (isPlaying && currentStep + 1 >= totalSteps) currentStep = 0;
                if (isPlaying) SetTimer(hwnd, 1, timerDelays[speedIdx], NULL);
                else KillTimer(hwnd, 1);
                UpdatePlaybackLabels();
            }
            else if (id == 304 && currentStep + 1 < totalSteps) { currentStep++; UpdatePlaybackLabels(); InvalidateRect(hwnd, NULL, FALSE); }
            else if (id == 305 && totalSteps > 0) { currentStep = totalSteps - 1; UpdatePlaybackLabels(); InvalidateRect(hwnd, NULL, FALSE); }
            else if (id == 306 && speedIdx > 0) { speedIdx--; UpdatePlaybackLabels(); if (isPlaying) SetTimer(hwnd, 1, timerDelays[speedIdx], NULL); }
            else if (id == 307 && speedIdx < 4) { speedIdx++; UpdatePlaybackLabels(); if (isPlaying) SetTimer(hwnd, 1, timerDelays[speedIdx], NULL); }
            break;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            gActive = currentMode;
            GfxBegin(hwnd);
            HDC hdc = NULL;

            RECT headerRect = { 0, 0, 1280, 45 };
            HBRUSH navBrush = CreateSolidBrush(RGB(255, 255, 255));
            FillRect(hdc, &headerRect, navBrush);
            TextOutA(hdc, 20, 14, "Data Structures & Algorithms  -  Visualizer", 43);

            RECT sideRect = { 0, 45, 185, 760 };
            FillRect(hdc, &sideRect, navBrush);
            DeleteObject(navBrush);

            if (currentMode == MODE_HOME) DrawHome();
            else {
                RECT canvasRect = { 195, 135, 860, 620 };
                HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
                FillRect(hdc, &canvasRect, whiteBrush);
                DeleteObject(whiteBrush);

                switch (currentMode) {
                    case MODE_HOME:  break;
                    case MODE_SLL:   DrawSinglyList(); break;
                    case MODE_DLL:   DrawDoublyList(); break;
                    case MODE_STACK: DrawStack(); break;
                    case MODE_QUEUE: DrawQueue(); break;
                    case MODE_SORT:  DrawSorting(); break;
                    case MODE_BST:   DrawBST(); break;
                    case MODE_AVL:   DrawAVL(); break;
                    case MODE_GRAPH: DrawGraph(); break;
                    case MODE_HASH:  DrawHashTable(); break;
                }

                RECT statusRect = { 195, 625, 1245, 652 };
                HBRUSH statusBrush = CreateSolidBrush(RGB(235, 235, 235));
                FillRect(hdc, &statusRect, statusBrush);
                DeleteObject(statusBrush);
                TextOutA(hdc, 205, 630, statusMsg.c_str(), (int)statusMsg.size());

                RECT codeRect = { 870, 135, 1245, 620 };
                DrawCodePanel(codeRect);
            }
            GfxEnd();
            EndPaint(hwnd, &ps);
            break;
        }

        case WM_DESTROY:
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wc.lpszClassName = "CS221LVisualizerClass";
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("CS221LVisualizerClass", "Data Structures & Algorithms Visualizer",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 1280, 760, NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}