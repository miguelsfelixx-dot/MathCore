#ifndef MATHCORE_H
#define MATHCORE_H
#include <math.h>
#include <stdio.h>
#include <stdlib.h>


// 1. FRAÇÕES
struct fraction {
    int num;
    int den;
};

struct fraction soma_frac(struct fraction a, struct fraction b);
struct fraction simp_fraction(struct fraction f);
struct fraction sub_frac(struct fraction a, struct fraction b);
struct fraction mult_frac(struct fraction a, struct fraction b);
struct fraction div_frac(struct fraction a, struct fraction b);

// 2. MATRIZES

struct matrix {
    unsigned int l;
    unsigned int c;
    float *v;
};

struct matrix_fraction {
    unsigned int l;
    unsigned int c;
    struct fraction *v;
};

struct element_matrix {
    struct matrix_fraction *matriz;
    struct element_matrix *next;
};

struct lista_matrix {
    struct element_matrix *first;
    int n;
};

// Operações com matrizes

struct matrix *matrix_new(unsigned int l, unsigned int c);
void mat_free(struct matrix *m);
void matrix_set(struct matrix *m, int i, int j, float valor);
float matrix_lecture(struct matrix *m, int i, int j);
void matrix_print(struct matrix *m);
struct matrix *matrix_soma(struct matrix *a, struct matrix *b);
struct matrix *matrix_sub(struct matrix *a, struct matrix *b);
struct matrix *matrix_escalar(struct matrix *m, float escalar);
struct matrix *matrix_mult(struct matrix *a, struct matrix *b);
struct matrix *matrix_transposta(struct matrix *m);
struct matrix *matriz_identity(int n);
void matrix_set_identity(struct matrix *m);
float matrix_traco(struct matrix *m);
float matrix_determ(struct matrix *m);

// Escalonamento de matrizes compostas por frações

struct matrix_fraction *mat_frac_new(unsigned int l, unsigned int c);
void matrix_set_fraction(struct matrix_fraction *m, unsigned int i, unsigned int j, int num, int den);
void matrix_print_frac(struct matrix_fraction *m);
void matrix_frac_escalonar(struct matrix_fraction *m);
void matrix_frac_free(struct matrix_fraction *m);

// Aplicação de um escalonamento de uma lista encadeada de matrizes compostas por frações

void lista_matrix_add(struct lista_matrix *l, struct matrix_fraction *m);
void lista_matrix_escalonar(struct lista_matrix *l);
void lista_matrix_print(struct lista_matrix *l);
void lista_matrix_free(struct lista_matrix *l);

/* 3. TEORIA DOS NÚMEROS E COMBINATÓRIA */

int mdc(int a, int b);
int mmc(int a, int b);
unsigned long fatorial(unsigned int n);
int primo(int n);
unsigned long arranjo_simples(unsigned int n, unsigned int p);
unsigned long combinacao_simples(unsigned int n, unsigned int p);
unsigned long combinacao_repeticao(unsigned int n, unsigned int p);
unsigned long arranjo_repeticao(unsigned int n, unsigned int p);
unsigned long fibonacci(unsigned int n);
float pa_termo(float a1, float r, unsigned int n);
float pa_soma(float a1, float r, unsigned int n);
float pg_soma(float a1, float q, unsigned int n);


/* 4. ESTRUTURA DE DADOS */

struct element {
    int value;
    struct element *next;
};

struct lista {
    struct element *first;
    int n;
};

void list_print(struct lista *l);
struct element *new_element(int value);
void list_insert_final(struct lista *l, struct element *elemento);
void list_insert_comeco(struct lista *l, struct element *elemento);
void add_via_terminal(struct lista *l, int argc, char *argv[]);
void remove_final(struct lista *l);
void remove_by_value(struct lista *l, int value);
void remove_by_position(struct lista *l, int index);
void free_list(struct lista *l);

/* 5. ESTATÍSTICA */

float media(float *v, unsigned int n);
float mediana(float *v, unsigned int n);
float media_ponderada(float *v, float *pesos, unsigned int n);
float moda(float *v, unsigned int n);



#endif
