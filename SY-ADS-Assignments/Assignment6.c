#include <stdio.h>
#include <stdlib.h>

typedef struct Node{ int data; struct Node *prev,*next; }Node;
Node *head=NULL;

int cnt(){ int c=0; for(Node*t=head;t;t=t->next)c++; return c; }

void create(int x){
    if(head){ printf("List exists.\n"); return; }
    Node*n=malloc(sizeof* n); n->data=x; n->prev=n->next=NULL; head=n;
    printf("Created with %d.\n",x);
}

void display(){
    if(!head){ printf("Empty.\n"); return; }
    for(Node*t=head;t;t=t->next) printf("%d -> ",t->data);
    printf("NULL\n");
}

void insertStart(int x){
    Node*n=malloc(sizeof* n); n->data=x; n->prev=NULL; n->next=head;
    if(head) head->prev=n; head=n; printf("Inserted %d at start.\n",x);
}

void insertEnd(int x){
    Node*n=malloc(sizeof* n); n->data=x; n->next=NULL;
    if(!head){ n->prev=NULL; head=n; }
    else{ Node*t=head; while(t->next)t=t->next; t->next=n; n->prev=t; }
    printf("Inserted %d at end.\n",x);
}

void insertPos(int x,int p){
    int l=cnt(); if(p<1||p>l+1){ printf("Invalid.\n"); return; }
    if(p==1){ insertStart(x); return; }
    if(p==l+1){ insertEnd(x); return; }
    Node*t=head; for(int i=1;i<p-1;i++) t=t->next;
    Node*n=malloc(sizeof* n); n->data=x; n->next=t->next; n->prev=t;
    t->next->prev=n; t->next=n; printf("Inserted %d at %d.\n",x,p);
}

void deleteFirst(){
    if(!head){ printf("Empty.\n"); return; }
    Node*t=head; head=head->next; if(head) head->prev=NULL; free(t);
    printf("Deleted first.\n");
}

void deleteLast(){
    if(!head){ printf("Empty.\n"); return; }
    if(!head->next){ free(head); head=NULL; printf("Deleted last.\n"); return; }
    Node*t=head; while(t->next) t=t->next; t->prev->next=NULL; free(t);
    printf("Deleted last.\n");
}

void deletePos(int p){
    int l=cnt(); if(p<1||p>l){ printf("Invalid.\n"); return; }
    if(p==1){ deleteFirst(); return; }
    if(p==l){ deleteLast(); return; }
    Node*t=head; for(int i=1;i<p;i++) t=t->next;
    t->prev->next=t->next; t->next->prev=t->prev; free(t);
    printf("Deleted %d.\n",p);
}

void search(int x){
    int i=1; for(Node*t=head;t;t=t->next,i++) if(t->data==x){ printf("%d at %d\n",x,i); return; }
    printf("%d not found\n",x);
}

int main(){
    int ch,v,p;
    printf("\n 1.Create\n 2.Display\n 3.InsBeg\n 4.InsPos\n 5.InsEnd\n 6.DelBeg\n 7.DelPos\n 8.DelEnd \n 9.Count\n 10.Search \n 11.Exit\n");
    for(;;){
        printf("Choice: "); if(scanf("%d",&ch)!=1) return 0;
        switch(ch){
            case 1: printf("Val: "); scanf("%d",&v); create(v); break;
            case 2: display(); break;
            case 3: printf("Val: "); scanf("%d",&v); insertStart(v); break;
            case 4: printf("Pos Val: "); scanf("%d%d",&p,&v); insertPos(v,p); break;
            case 5: printf("Val: "); scanf("%d",&v); insertEnd(v); break;
            case 6: deleteFirst(); break;
            case 7: printf("Pos: "); scanf("%d",&p); deletePos(p); break;
            case 8: deleteLast(); break;
            case 9: printf("Nodes: %d\n",cnt()); break;
            case 10: printf("Target: "); scanf("%d",&v); search(v); break;
            case 11: return 0;
            default: printf("Invalid.\n");
        }
    }
}
