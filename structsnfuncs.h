#ifndef LLISTF_H
#define LLISTF_H

enum Choice{
    isencode,
    isdecode
};
struct _symbol{
    char sym;
    unsigned int times;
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
struct _rawbits{
    long long endbit;
    unsigned char encoded[];
};
struct EncodedFile{
    struct _symbol score[256];
    long long endbit;
    unsigned char encoded[];
};
struct _keyvalue{
    char key;
    struct _rawbits* value;
};
struct Dict{
    unsigned char keys;
    struct _keyvalue pairs[];
};
//struct _bitTicker{bool isfine; char byte;};

int Dropall();

void scorecopy(struct _symbol a[256],struct _symbol (*to)[256]);
LList* score2ll(struct _symbol score[256]);
LList* crllvoid();
LList* crllsym(char d);
LList* lladdsym(char d, LList *lhead);
LList* llat(int i, LList *lhead);
int llsize(LList *lhead);
int indexofllsym(char d, LList *lhead);
bool includellsym(char d, LList *lhead);
LList* llremoveAt(int i, LList *lhead);
LList* copyllsymb(LList *from);
LList* minsymtimes(LList *lhead);
LList* maxsymtimes(LList *lhead);
LList* balancellmax2minCopy(LList *lhead);

BinTree* crtree(char d);
BinTree* crtreeVoidroot();
BinTree* mergetreeWithVRoot(BinTree *left,BinTree *right);
int countvrootinarr(int size,BinTree *(ptrs)[]);
int excludefromArrByisvoidroot(BinTree *(**arr)[],int size);
BinTree* balancell2tree(LList *ll);
#endif