#include <stdlib.h>
#include "structsnfuncs.h"

/*struct _drop{size_t size; void* addrs[];};
struct _drop* droppercr(){
    struct _drop* dropper = (struct _drop*)malloc(sizeof(size_t)+ 1024*sizeof(void*));
    dropper->size=1024;
    for (size_t i = 1; i < dropper->size; i++){dropper->addrs[i]=NULL;}
    dropper->addrs[0]=dropper;
    return dropper;
}
struct _drop* toDrop;
int Dropall(){
    for (size_t i = 1; i < toDrop.size; i++){
        if(toDrop.addrs[i] != NULL) free(toDrop.addrs[i]);
    }
    return 0;
}
void addtodrop(void* ptr){
    toDrop = droppercr();
    static size_t di=0;
    if(di>toDrop.size){}
    else{
        toDrop.addrs[di]=ptr;
        di++;
    }
}*/
void scorecopy(struct _symbol a[256],struct _symbol (*to)[256]){
    for (size_t i = 0; i < 256; i++){
        (*to)[i]=a[i];
    }
    return;
}

struct _symbol* crsymb(char s){
    struct _symbol* sym = (struct _symbol*)malloc(sizeof(struct _symbol));
    sym->sym = s;
    sym->times=0;
    //addtodrop(s);
    return sym;
}
LList* crllvoid(){
    LList * newn = (LList*)malloc(sizeof(LList));
    newn->isnend=false;
    newn->next = newn;
    //addtodrop(newn);
    return newn;
}
LList* crllsym(char d){
    LList * newn = (LList*)malloc(sizeof(LList));
    newn->isnend=true;
    newn->data = crsymb(d);
    newn->next=crllvoid();
    newn->next->next=newn;
    //addtodrop(newn);
    return newn;
}
LList* lladdsym(char d, LList *lhead){
    LList *work=lhead;
    while(work->isnend){
        work=work->next;
    }
    work->data = crsymb(d);
    work->isnend=true;
    work->next=crllvoid();
    work->next->next=lhead;
    return work;
}
LList* llat(int i, LList *lhead){
    LList *work=lhead;
    for(int j;j<i;j++){
        work=work->next;
    }
    return work;
}
int llsize(LList *lhead){
    LList *work=lhead;
    int count =0;
    while(work->isnend){
        work=work->next;
        count++;
    }
    return count;
}
int indexofllsym(char d, LList *lhead){
    LList *work=lhead;
    int count =0;
    while(work->isnend){
        if(((struct _symbol*)(work->data))->sym==d){
            return count;
        }
        work=work->next;
        count++;
    }
    return -1;
}
bool includellsym(char d, LList *lhead){
    if(indexofll(d,lhead) != -1){return true;}
    return false;
}
LList* llremoveAt(int i, LList *lhead){
    if (i<0){
        i=(-i)%llsize(lhead);
    }
    LList *out=lhead;
    LList *work=lhead;
    if(i==0){
        out=work->next;
        for(LList *el=work;el->isnend;el=el->next){
            work=el;
        }
        work=work->next;
    }
    else if(i>1){
        if(i>llsize(lhead)){i=i%llsize(lhead);}
        for(int j=0;j<i-1;j++){
            work=work->next;
        }
    }
    LList *tofree=work->next;
    work->next = work->next->next;
    free(tofree->data);
    free(tofree);
    return out;
}
LList* copyllsymb(LList *from){
    LList *workf=from;
    LList *to = crll(((struct _symbol*)(workf->data))->sym);
    ((struct _symbol*)(to->data))->times=((struct _symbol*)(workf->data))->times;
    workf=workf->next;
    while(workf->isnend){
        ((struct _symbol*)(lladdsym(((struct _symbol*)(workf->data))->sym,to)))->times=((struct _symbol*)(workf->data))->times;
        workf=workf->next;
    }
    return to;
}
LList* minsymtimes(LList *lhead){
    LList *min =lhead;
    for(LList *el=lhead;el->isnend;el=el->next){
        if(((struct _symbol*)(el->data))->times < ((struct _symbol*)(min))->times){min=el;}
    }
    return min;
}
LList* maxsymtimes(LList *lhead){
    LList *max =lhead;
    for(LList *el=lhead;el->isnend;el=el->next){
        if(((struct _symbol*)(el->data))->times > ((struct _symbol*)(max))->times){max=el;}
    }
    return max;
}
LList* balancellmax2minCopy(LList *lhead){
    LList *copyin =copyllsymb(lhead);
    LList *llout =crllvoid();
    LList *max;
    for(int i=0;i<llsize(lhead);i++){
        max=maxtimes(copyin);
        ((struct _symbol*)(lladdsym(((struct _symbol*)(max->data)),llout)->data))->times=((struct _symbol*)(max->data))->times;
        copyin =llremoveAt(indexofll(max->data,copyin),copyin);
    }
    return llout;
}
BinTree* crtree(char d){
    BinTree* newn = (BinTree*)malloc(sizeof(BinTree));
    newn->data=d;
    newn->isvoidroot=false;
    newn->left=newn->right=NULL;
    //addtodrop(newn);
    return newn;
}
BinTree* crtreeVoidroot(){
    BinTree *newn = (BinTree*)malloc(sizeof(BinTree));
    newn->isvoidroot=true;
    newn->left=newn->right=NULL;
    //addtodrop(newn);
    return newn;
}
BinTree* mergetreeWithVRoot(BinTree *left,BinTree *right){
    BinTree *newn = crtreeVoidroot();
    newn->left=left; newn->right=right;
    return newn;
}
int countvrootinarr(int size,BinTree *(ptrs)[]){
    int j=0;
    for(int i=0;i<size;i++){
        if(ptrs[i]->isvoidroot){
            j++;
        }
    }
    return j;
}
int excludefromArrByisvoidroot(BinTree *(**arr)[],int size){
    BinTree *(*newarr)[countvrootinarr(size,(**arr))]; (*newarr)[0]=(**arr)[0];
    int j=1;
    for(int i=1;i<size;i++){
        if((**arr)[i]->isvoidroot){
            (*newarr)[j++] = (**arr)[i];
        }
    }
    (*arr)=newarr;
    return j;
}
LList* score2ll(struct _symbol score[256]){
    LList* ll = crllvoid();
    for (unsigned char i = 0; i < 256; i++){
        if(score[i].times != 0){
            ((struct _symbol*)(lladdsym(score[i].sym,ll)->data))->times=score[i].times;
        }
    }
    return ll;
}