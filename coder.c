#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structsnfuncs.h"

bool force = false;
FILE * Read = NULL;
FILE * Write = NULL;
int a;
const char help[]="*add*";

enum Choice choice;
struct _symbol score[256];

enum Choice arghandler(int argc, char const *argv[]){
    bool next=false;
    int encordec=-1;
    for (size_t i = 0; i < argc; i++)
    {
        if(next){
            next=false;
            continue;
        }
        if(strcmp(argv[i],"--help")==0){
            printf(help);
            break;
        }
        else if(strcmp(argv[i],"--force")==0 && force==false){
            force=true;
        }
        else if (strcmp(argv[i],"--encode") && encordec != isdecode==0){
            next=true;
            Read = fopen(argv[i+1],"rb");
            encordec=isencode;
        }
        else if (strcmp(argv[i],"--decode")==0 && encordec != isencode){
            next=true;
            Read = fopen(argv[i+1],"rb");
            encordec=isdecode;
        }
        else if (strcmp(argv[i],"--save")==0){
            next=true;
            Write = fopen(argv[i+1],"a+b");
        }
    }
    if(Read==NULL || Write==NULL){perror("file not exist");}
    return encordec;
}


BinTree* balancell2tree(LList *ll){
    LList *balanced = balancellmax2minCopy(ll);
    BinTree *_nodes[llsize(balanced)];
    BinTree *(*nodes)[llsize(balanced)] = _nodes;
    int i=0;
    for(LList *el=balanced;el->isnend;el=el->next){
        (*nodes)[i++]=crtree(el->data);
    }
    while(true){
        int size=i--;
        int j=i;
        while (i>1){
            BinTree *left=nodes[i--];
            BinTree *right=nodes[i--];
            BinTree *merged = mergetreeWithVRoot(left,right);
            (*nodes)[j--]=merged;
        }
        int newsize=countvrootinarr(size,*nodes);
        excludefromArrByisvoidroot(&nodes,size);
        if(newsize==1){break;}
        i=newsize+1;
    }
    BinTree *fin=mergetreeWithVRoot((*nodes)[0],(*nodes)[1]);
    return fin;
}

void readscore(){
    switch(choice){
        case isencode:
            for (unsigned char i = 0; i < 256; i++){score[i].sym=i;score[i].times=0;}
            for (char work = 0; fseek(Read,1,SEEK_CUR)==0;){
                fread(work,1,1,Read);
                score[work].times++;
            }
            break;
        case isdecode:
            fseek(Read,0,SEEK_SET);
            fread(&score,sizeof(struct _symbol),256,Read);
            break;
        default:
            break;
    }
    return;
}
struct Dict dictcr(){}
/*struct _bitTicker bitTicker(bool bit){
    static char byte = 0;
    static char tick = 1;
    byte = (byte<<1) | bit;
    struct _bitTicker ret = {false,byte};
    if((++tick)>7){
        tick=1;
        byte=0;
        ret.isfine=true;
    }
    return ret;
}*/
void dictuse(struct EncodedFile* encf, struct Dict dict){
    fseek(Read,0,SEEK_SET);
    for(char work=0;fseek(Read,1,SEEK_CUR);fread(&work,1,1,Read)){
        
    }
}

void work(){
    readscore();
    BinTree *ntree = balancell2tree(score2ll(score));
    struct Dict dict = dictcr();
    struct EncodedFile *encf = (struct EncodedFile*)malloc(sizeof(struct EncodedFile));
    scorecopy(score,&(encf->score));
    switch (choice){
    case isdecode:
        /* code */
        break;
    case isencode:
        dictuse(encf,dict);
        
        break;
    default:
        break;
    }
}

int main(int argc, char const *argv[])
{
    choice = arghandler(argc,argv);
    work();
    return 0;
}






