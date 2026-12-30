#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

typedef enum { LEFT, RIGHT } RingOp;
typedef struct Chapter { int id; struct Chapter *prev, *next; } Chapter;
typedef struct { Chapter nodes[4]; Chapter *current; } ChapterMenu;
typedef struct BagNode { int itemId, quantity; struct BagNode *next; } BagNode;
typedef struct TreeNode { int value; struct TreeNode *left, *right; } TreeNode;
typedef struct { int x, y; } Position;
typedef struct { Position data[64]; int front, rear, size; } TrailQueue;

int init_cover(ChapterMenu *m, const int order[], int n) {
    if (!m || n < 0 || n > 4 || (n && !order)) return -1;
    m->current = NULL;
    for (int i = 0; i < 4; ++i) { m->nodes[i].id = i; m->nodes[i].prev = m->nodes[i].next = NULL; }
    for (int i = 0; i < n; ++i) {
        if (order[i] < 0 || order[i] >= 4) return -1;
        m->nodes[order[i]].prev = &m->nodes[order[(i + n - 1) % n]];
        m->nodes[order[i]].next = &m->nodes[order[(i + 1) % n]];
    }
    if (!n) return -1; m->current = &m->nodes[order[0]]; return m->current->id;
}
int move_cover(ChapterMenu *m, RingOp d) { if (!m || !m->current) return -1; m->current = d == LEFT ? m->current->prev : m->current->next; return m->current->id; }
int bag_add(BagNode *h, int id, int q) {
    if (!h || id < 0 || q <= 0) return 0; BagNode *p = h;
    while (p->next) { p = p->next; if (p->itemId == id) { if (p->quantity > INT_MAX - q) return 0; p->quantity += q; return 1; } }
    BagNode *n = malloc(sizeof *n); if (!n) return 0; n->itemId = id; n->quantity = q; n->next = NULL; p->next = n; return 1;
}
int bag_consume(BagNode *h, int id, int q) {
    if (!h || id < 0 || q <= 0) return 0; BagNode *prev = h, *p = h->next;
    while (p && p->itemId != id) { prev = p; p = p->next; }
    if (!p || p->quantity < q) return 0; if (p->quantity == q) { prev->next = p->next; free(p); } else p->quantity -= q; return 1;
}
static bool mirror(const TreeNode *a, const TreeNode *b) { if (!a || !b) return a == b; return a->value == b->value && mirror(a->left, b->right) && mirror(a->right, b->left); }
bool is_symmetric(TreeNode *r) { return !r || mirror(r->left, r->right); }
int enqueue(TrailQueue *q, Position p) { if (!q || q->size == 64) return 0; q->data[q->rear] = p; q->rear = (q->rear + 1) % 64; ++q->size; return 1; }
int dequeue(TrailQueue *q, Position *p) { if (!q || !p || q->size == 0) return 0; *p = q->data[q->front]; q->front = (q->front + 1) % 64; --q->size; return 1; }
int stair_ways(int n) { if (n < 0) return 0; if (n <= 1) return 1; return stair_ways(n - 1) + stair_ways(n - 2); }
int stair_ways_fast(int n) { if (n < 0) return 0; int a = 1, b = 1; for (int i = 2; i <= n; ++i) { int c = a + b; a = b; b = c; } return n == 0 ? a : b; }
void shuffle(int a[], int n) { if (!a || n < 2) return; for (int last = n - 1; last > 0; --last) { int j = rand() % (last + 1), t = a[last]; a[last] = a[j]; a[j] = t; } }
