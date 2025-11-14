#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX 200

char infix[MAX],postfix[MAX],prefix[MAX];
char opst[MAX]; int ot=-1;
int  vst[MAX];  int vt=-1;

int prec(char c){ if(c=='^')return 3; if(c=='*'||c=='/')return 2; if(c=='+'||c=='-')return 1; return -1; }
int isop(char c){ return c=='+'||c=='-'||c=='*'||c=='/'||c=='^'; }

void op_push(char c){ opst[++ot]=c; }
char op_pop(){ return opst[ot--]; }
char op_peek(){ return opst[ot]; }
int  op_empty(){ return ot<0; }

void v_push(int x){ vst[++vt]=x; }
int  v_pop(){ return vst[vt--]; }

void rev(char s[]){
    int n=strlen(s);
    for(int i=0;i<n/2;i++){ char t=s[i]; s[i]=s[n-1-i]; s[n-1-i]=t; }
    for(int i=0;i<n;i++){ if(s[i]=='(') s[i]=')'; else if(s[i]==')') s[i]='('; }
}

void infix_to_postfix(char in[], char out[]){
    int j=0; ot=-1;
    for(int i=0;i<(int)strlen(in);i++){
        char c=in[i];
        if(isalnum((unsigned char)c)) out[j++]=c;
        else if(c=='(') op_push(c);
        else if(c==')'){ while(!op_empty() && op_peek()!='(') out[j++]=op_pop(); if(!op_empty()) op_pop(); }
        else if(isop(c)){
            while(!op_empty() && op_peek()!='(' && (prec(op_peek())>prec(c) || (prec(op_peek())==prec(c) && c!='^'))) out[j++]=op_pop();
            op_push(c);
        }
    }
    while(!op_empty()) out[j++]=op_pop();
    out[j]='\0';
}

void infix_to_prefix(char in[], char out[]){
    char r[MAX], p[MAX];
    strcpy(r,in);
    rev(r);
    infix_to_postfix(r,p);
    strcpy(out,p);
    rev(out);
}

int eval_postfix(char p[]){
    vt=-1;
    for(int i=0;i<(int)strlen(p);i++){
        char c=p[i];
        if(isdigit((unsigned char)c)) v_push(c-'0');
        else if(isop(c)){
            int b=v_pop(), a=v_pop();
            if(c=='+') v_push(a+b);
            else if(c=='-') v_push(a-b);
            else if(c=='*') v_push(a*b);
            else if(c=='/') v_push(a/b);
            else v_push((int)pow(a,b));
        }
    }
    return v_pop();
}

int eval_prefix(char p[]){
    vt=-1; int n=strlen(p);
    for(int i=n-1;i>=0;i--){
        char c=p[i];
        if(isdigit((unsigned char)c)) v_push(c-'0');
        else if(isop(c)){
            int a=v_pop(), b=v_pop();
            if(c=='+') v_push(a+b);
            else if(c=='-') v_push(a-b);
            else if(c=='*') v_push(a*b);
            else if(c=='/') v_push(a/b);
            else v_push((int)pow(a,b));
        }
    }
    return v_pop();
}

int main(){
    int ch; printf("1.Infix->Postfix 2.Infix->Prefix 3.Eval Postfix 4.Eval Prefix\n");
    if(scanf("%d",&ch)!=1) return 0;
    if(ch==1){ printf("Infix: "); scanf("%s",infix); infix_to_postfix(infix,postfix); printf("%s\n",postfix); }
    else if(ch==2){ printf("Infix: "); scanf("%s",infix); infix_to_prefix(infix,prefix); printf("%s\n",prefix); }
    else if(ch==3){ printf("Postfix: "); scanf("%s",postfix); printf("%d\n",eval_postfix(postfix)); }
    else if(ch==4){ printf("Prefix: "); scanf("%s",prefix); printf("%d\n",eval_prefix(prefix)); }
    else printf("Invalid\n");
    return 0;
}
