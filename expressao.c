#include "expressao.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SIZE 512

float pilha_valores[MAX_SIZE];
int topo_valores = -1;

void empilha_f(float val) {
    if (topo_valores < MAX_SIZE - 1)
        pilha_valores[++topo_valores] = val;
}

float desempilha_f() {
    if (topo_valores >= 0)
        return pilha_valores[topo_valores--];
    return 0;
}

char pilha_strings[MAX_SIZE][MAX_SIZE];
int topo_strings = -1;

void empilha_s(const char *str) {
    if (topo_strings < MAX_SIZE - 1) {
        topo_strings++;
        strncpy(pilha_strings[topo_strings], str, MAX_SIZE - 1);
        pilha_strings[topo_strings][MAX_SIZE - 1] = '\0';
    }
}

char *desempilha_s() {
    if (topo_strings >= 0)
        return pilha_strings[topo_strings--];
    return NULL;
}

float aplica_operador(float a, float b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) return NAN;
            return a / b;
        case '%':
            if (b == 0) return NAN;
            return fmod(a, b);
        case '^': return pow(a, b);
    }
    return NAN;
}

float aplica_funcao(float a, const char *func) {
    float rad = a * (PI / 180.0);

    if (!strcmp(func, "sen")) return sin(rad);
    if (!strcmp(func, "cos")) return cos(rad);
    if (!strcmp(func, "tg"))  return tan(rad);
    if (!strcmp(func, "log")) return log10(a);
    if (!strcmp(func, "raiz")) return sqrt(a);

    return NAN;
}

float getValorPosFixa(char *StrPosFixa) {
    
    topo_valores = -1;
    
    char temp[MAX_SIZE];
    
    strncpy(temp, StrPosFixa, MAX_SIZE - 1);

    char *tok = strtok(temp, " ");

    while (tok != NULL) {

        if (isdigit(tok[0]) || (tok[0] == '-' && isdigit(tok[1])) || tok[0] == '.') {
            empilha_f(atof(tok));
        }
        else if (strlen(tok) == 1 && strchr("+-*/%^", tok[0])) {
            if (topo_valores < 1) return NAN;

            float b = desempilha_f();
            float a = desempilha_f();
            empilha_f(aplica_operador(a, b, tok[0]));
        }
        else if (!strcmp(tok, "sen") || !strcmp(tok, "cos") || !strcmp(tok, "tg") ||
                 !strcmp(tok, "log") || !strcmp(tok, "raiz")) {

            if (topo_valores < 0) return NAN;

            float x = desempilha_f();
            empilha_f(aplica_funcao(x, tok));
        }
        else {
            return NAN;
        }

        tok = strtok(NULL, " ");
    }

    if (topo_valores == 0)
        return desempilha_f();

    return NAN;
}

void remove_paren(char *s) {
    
    int len = strlen(s);
    
    if (len < 2) return;

    if (s[0] == '(' && s[len - 1] == ')') {
        
        int ok = 1, contador = 0;
        
        for (int i = 1; i < len - 1; i++) {
            
            if (s[i] == '(') contador++;
            if (s[i] == ')') contador--;
            if (contador < 0) ok = 0;
        }
        
        if (ok) {
            memmove(s, s + 1, len - 2);
            s[len - 2] = '\0';
        }
    }
}

char * getFormaInFixa(char *Str) {
    
    static char resp[MAX_SIZE];
    
    topo_strings = -1;

    char aux[MAX_SIZE];
    
    strncpy(aux, Str, MAX_SIZE - 1);

    char *tok = strtok(aux, " ");

    while (tok != NULL) {

        if (isdigit(tok[0]) || (tok[0]=='-' && isdigit(tok[1])) || tok[0]=='.') {
            empilha_s(tok);
        }
        
        else if (!strcmp(tok,"sen") || !strcmp(tok,"cos") || !strcmp(tok,"tg")
              || !strcmp(tok,"log") || !strcmp(tok,"raiz")) {

            char *op = desempilha_s();
            if (!op) return NULL;

            snprintf(resp, MAX_SIZE, "%s(%s)", tok, op);
            empilha_s(resp);
        }
        
        else if (strlen(tok)==1 && strchr("+-*/%^", tok[0])) {

            char *b = desempilha_s();
            char *a = desempilha_s();
            if (!a || !b) return NULL;

            snprintf(resp, MAX_SIZE, "(%s%c%s)", a, tok[0], b);
            remove_paren(resp); 
            empilha_s(resp);
        }
        
        else {
            return NULL;
        }

        tok = strtok(NULL, " ");
    }

    if (topo_strings == 0) {
        strncpy(resp, desempilha_s(), MAX_SIZE);
        return resp;
    }

    return NULL;
}

int prioridade(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '^') return 3;
    return 0;
}

char *getFormaPosFixa(char *StrInFixa) {
    static char saida[MAX_SIZE];
    saida[0] = '\0';

    char op[MAX_SIZE];
    int top = -1;

    int i = 0;
    
    while (StrInFixa[i] != '\0') {

        if (isspace(StrInFixa[i])) {
            i++;
            continue;
        }

        if (isdigit(StrInFixa[i])) {
            char num[32];
            int j = 0;

            while (isdigit(StrInFixa[i]) || StrInFixa[i]=='.') {
                num[j++] = StrInFixa[i++];
            }
            num[j] = '\0';

            strcat(saida, num);
            strcat(saida, " ");
            continue;
        }

        if (isalpha(StrInFixa[i])) {
            char fun[16];
            int j = 0;

            while (isalpha(StrInFixa[i])) {
                fun[j++] = StrInFixa[i++];
            }
            fun[j] = '\0';

            op[++top] = '#';  
            strcat(saida, fun);
            strcat(saida, " ");
            continue;
        }

        if (StrInFixa[i] == '(') {
            op[++top] = '(';
        }
        
        else if (StrInFixa[i] == ')') {
            
            while (top >= 0 && op[top] != '(') {
                char tmp[4] = { op[top--], 0 };
                strcat(saida, tmp);
                strcat(saida, " ");
            }
            
            if (top >= 0) top--; 
        }
        
        else if (strchr("+-*/%^", StrInFixa[i])) {
            while (top >= 0 && prioridade(op[top]) >= prioridade(StrInFixa[i])) {
                char tmp[4] = { op[top--], 0 };
                strcat(saida, tmp);
                strcat(saida, " ");
            }
            op[++top] = StrInFixa[i];
        }

        i++;
    }

    while (top >= 0) {
        
        if (op[top] != '(') {
            char tmp[4] = { op[top], 0 };
            strcat(saida, tmp);
            strcat(saida, " ");
        }
        top--;
    }

    return saida;
}
