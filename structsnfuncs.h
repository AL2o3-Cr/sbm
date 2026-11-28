#ifndef LLISTF_H
#define LLISTF_H

struct _symbol{
    char sym;
    int times;
};
typedef struct _BinTreeN{
    char data;
    bool isvoidroot;
    struct _BinTreeN * left;
    struct _BinTreeN * right;
} BinTree;
typedef struct _LListN{
    void* data;
    bool isnend;
    struct _LListN * next;
} LList;


LList* crllvoid();
LList* crllsym(char d);
LList* lladdsym(char d, LList *lhead);
LList* llat(int i, LList *lhead);
int llsize(LList *lhead);
int indexofllsym(char d, LList *lhead);
bool includellsym(char d, LList *lhead);
LList* llremoveAt(int i, LList *lhead);
LList* copyllsymb(LList *from);
int ll2arr(LList *lhead, char (*result)[]);
LList* minsymtimes(LList *lhead);
LList* maxsymtimes(LList *lhead);
LList* balancellmax2minCopy(LList *lhead);
LList* llreverse(LList *lhead);

BinTree* crtree(char d);
BinTree* crtreeVoidroot();
BinTree* mergetreeWithVRoot(BinTree *left,BinTree *right);
int countvrootinarr(int size,BinTree *(ptrs)[]);
int excludefromArrByisvoidroot(BinTree *(**arr)[],int size);
BinTree* balancell2tree(LList *ll);
#endif