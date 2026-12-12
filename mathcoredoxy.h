/**
 * @mainpage MathCore — Biblioteca de Matemática Elementar & Álgebra Linear Exata em C
 *
 * @section intro Visão Geral
 * A **MathCore** é uma biblioteca modular desenvolvida em linguagem C que reúne funções de
 * **Teoria dos Números**, **Combinatória**, **Aritmética Racional Exata**, **Estruturas de Dados Dinâmicas**,
 * Estatística Descritiva e Álgebra Linear(matrizes), culminando em um motor de escalonamento de Gauss-Jordan
 * para listas simplesmente encadeadas de matrizes compostas por frações.
 *
 * O projeto foi estruturado para eliminar erros de arredondamento quando usado divisões com
 * pontos flutuantes, aumentando a precisão dos cálculos.
 *
 * @section destaques Destaques Técnicos
 * - Precisão Racional: Toda operação matricial fracionária opera sobre numerador e denominador inteiros,
 *   chamando simp_fraction() após cada passo elemental para evitar estouro de inteiros e manter
 *   todas as frações na forma irredutível.
 * - Matrizes são alocadas como um único vetor linear (`l * c`)
 *   pela fórmula m->v[i * m->c + j] e liberação completa com apenas duas chamadas a free().
 * - A lista encadeada (struct lista_matrix) armazena ponteiros para matrizes
 *   de n dimensões e aplica a eliminação de Gauss-Jordan diretamente na memória.
 *
 * @section modulos Módulos da Biblioteca
 * | Módulo | Principais Estruturas e Funções | Finalidade |
 * | :--- | :--- | :--- |
 * | **1. Álgebra e Frações** | struct fraction, soma_frac(), sub_frac(), mult_frac(), div_frac(), simp_fraction() | Aritmética racional exata com simplificação automática por MDC/MMC. |
 * | **2. Matrizes & Escalonamento** | struct matrix, struct matrix_fraction, struct lista_matrix, matrix_frac_escalonar(), lista_matrix_escalonar() | Operações matriciais reais/racionais e escalonamento Gauss-Jordan em lote. |
 * | **3. Teoria dos Números** | mdc(), mmc(), fatorial(), primo(), arranjo_simples(), combinacao_simples(), fibonacci(), pa_soma(), pg_soma() | Divisibilidade, contagem combinatória, sequências e progressões. |
 * | **4. Estruturas de Dados** | struct lista, struct element, list_insert_final(), remove_by_value(), free_list() | Lista simplesmente encadeada dinâmica para inteiros. |
 * | **5. Estatística** | media(), mediana(), media_ponderada(), moda() | Medidas de tendência central para conjuntos de dados reais. |
 *
 * @section exemplo Exemplo de Aplicação
 * O exemplo abaixo demonstra a criação de uma lista encadeada de matrizes compostas por frações e seu
 * escalonamento simultâneo pelo método de Gauss-Jordan:
 *
 * ```c
 * #include <stdio.h>
 * #include "mathcore.h"
 *
 * int main(void) {
 *     struct lista_matrix l;
 *     l.first = NULL;
 *     l.n = 0;
 *
 *     // Cria e preenche a Matriz 1 (3x4) com frações
 *     struct matrix_fraction *m1 = mat_frac_new(3, 4);
 *     matrix_set_fraction(m1, 0, 0, 2, 5);  matrix_set_fraction(m1, 0, 1, 1, 3);
 *     matrix_set_fraction(m1, 0, 2, -1, 4); matrix_set_fraction(m1, 0, 3, 33, 40);
 *
 *     matrix_set_fraction(m1, 1, 0, -3, 2); matrix_set_fraction(m1, 1, 1, -1, 3);
 *     matrix_set_fraction(m1, 1, 2, 2, 7);  matrix_set_fraction(m1, 1, 3, -39, 28);
 *
 *     matrix_set_fraction(m1, 2, 0, -2, 8); matrix_set_fraction(m1, 2, 1, 1, 7);
 *     matrix_set_fraction(m1, 2, 2, 2, 3);  matrix_set_fraction(m1, 2, 3, -41, 168);
 *
 *     // Cria e preenche a Matriz 2 (2x3) com frações
 *     struct matrix_fraction *m2 = mat_frac_new(2, 3);
 *     matrix_set_fraction(m2, 0, 0, 1, 2);  matrix_set_fraction(m2, 0, 1, 1, 3);  matrix_set_fraction(m2, 0, 2, 5, 6);
 *     matrix_set_fraction(m2, 1, 0, 2, 3);  matrix_set_fraction(m2, 1, 1, -1, 2);  matrix_set_fraction(m2, 1, 2, 1, 6);
 *
 *     // Encadeia as matrizes e escalona todas em lote
 *     lista_matrix_add(&l, m1);
 *     lista_matrix_add(&l, m2);
 *
 *     lista_matrix_escalonar(&l);
 *     lista_matrix_print(&l);
 *
 *     // Libera toda a memória alocada
 *     lista_matrix_free(&l);
 *     return 0;
 * }
 * ```
 *
 *
 * **Saída obtida no terminal:**
 * @verbatim
 * ANTES DO ESCALONAMENTO
 * Matriz 1 de 2:
 *    2/5     1/3    -1/4    33/40
 *   -3/2    -1/3     2/7   -39/28
 *   -1/4     1/7     2/3   -41/168
 *
 * Matriz 2 de 2:
 *    1/2     1/3     5/6
 *    2/3    -1/2     1/6
 *
 * DEPOIS DO ESCALONAMENTO
 * Matriz 1 de 2:
 *       1       0       0    1/2
 *       0       1       0    3/2
 *       0       0       1   -1/2
 *
 * Matriz 2 de 2:
 *       1       0       1
 *       0       1       1
 * @endverbatim
 *
 *
 * @section compilacao Compilação no Linux
 * - **Binário executável:** `gcc -Wall -Wextra main.c mathcore.c -o programa -lm && ./programa`
 * - **Documentação HTML:** `doxygen Doxyfile`
 */

/**
 * @file mathcore.h
 * @brief Interface principal da biblioteca MathCore de matemática elementar e álgebra linear exata.
 * @details Declara todas as estruturas de dados e protótipos de funções dos cinco módulos da biblioteca.
 */

#ifndef MATHCORE_H
#define MATHCORE_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @defgroup fracoes 1. Álgebra e Frações
 * @brief Estruturas e operações aritméticas exatas no conjunto dos números racionais.
 * @{
 */

/**
 * @struct fraction
 * @brief Representa um número racional na forma de fração (num / den).
 */
struct fraction {
    int num; /**< Numerador da fração (carrega o sinal após simplificação). */
    int den; /**< Denominador da fração (positivo e diferente de zero em frações válidas). */
};

/**
 * @brief Calcula a soma exata de duas frações.
 * @param a Primeira fração.
 * @param b Segunda fração.
 * @return Fração resultante de (a + b) simplificada, ou {0, 0} se algum denominador for zero.
 */
struct fraction soma_frac(struct fraction a, struct fraction b);

/**
 * @brief Reduz uma fração aos seus menores termos e normaliza o sinal.
 * @details Divide numerador e denominador pelo MDC. Se o denominador for negativo,
 * transfere o sinal negativo para o numerador. Se o numerador for zero, define o denominador como 1.
 * @param f Fração a ser simplificada.
 * @return Fração resultante simplificada.
 */
struct fraction simp_fraction(struct fraction f);

/**
 * @brief Calcula a subtração exata entre duas frações.
 * @param a Fração 1.
 * @param b Fração 2.
 * @return Fração resultante de (a - b) simplificada, ou {0, 0} se algum denominador for zero.
 */
struct fraction sub_frac(struct fraction a, struct fraction b);

/**
 * @brief Calcula o produto exato entre duas frações.
 * @param a Fração 1.
 * @param b Fração 2.
 * @return Fração resultante de (a * b) simplificada, ou {0, 0} se algum denominador for zero.
 */
struct fraction mult_frac(struct fraction a, struct fraction b);

/**
 * @brief Calcula a divisão exata entre duas frações.
 * @param a Fração dividendo.
 * @param b Fração divisor.
 * @return Fração resultante de (a / b) simplificada, ou {0, 0} em caso de divisão por zero.
 */
struct fraction div_frac(struct fraction a, struct fraction b);

/** @} */

/**
 * @defgroup matrizes 2. Matrizes e Escalonamento Racional
 * @brief Estruturas na memória, operações matriciais e escalonamento de matrizes.
 * @{
 */

/**
 * @struct matrix
 * @brief Representa uma matriz bidimensional de números em ponto flutuante.
 * @details Os elementos são mapeados no vetor @c v através da fórmula @c v[i * c + j].
 */
struct matrix {
    unsigned int l; /**< Número de linhas da matriz. */
    unsigned int c; /**< Número de colunas da matriz. */
    float *v;       /**< Ponteiro para o vetor contínuo de tamanho (l * c) na memória. */
};

/**
 * @struct matrix_fraction
 * @brief Representa uma matriz com cada elemento armazenando frações exatas.
 * @details Utiliza alocação contínua em @c v com mapeamento @c v[i * c + j].
 */
struct matrix_fraction {
    unsigned int l;     /**< Número de linhas da matriz. */
    unsigned int c;     /**< Número de colunas da matriz. */
    struct fraction *v; /**< Ponteiro para o vetor contínuo de frações de tamanho (l * c). */
};

/**
 * @struct element_matrix
 * @brief Nó de uma lista simplesmente encadeada que referencia uma matriz de frações.
 */
struct element_matrix {
    struct matrix_fraction *matriz; /**< Ponteiro para a matriz de frações alocada. */
    struct element_matrix *next;    /**< Ponteiro para o próximo nó da lista (ou NULL no último). */
};

/**
 * @struct lista_matrix
 * @brief Estrutura de uma lista simplesmente encadeada de matrizes de frações.
 */
struct lista_matrix {
    struct element_matrix *first; /**< Ponteiro para o primeiro nó da lista (NULL se vazia). */
    int n;                        /**< Quantidade total de matrizes armazenadas na lista. */
};

/**
 * @brief Aloca dinamicamente uma nova matriz de floats zerada.
 * @param l Quantidade de linhas (deve ser > 0).
 * @param c Quantidade de colunas (deve ser > 0).
 * @return Ponteiro para a nova @c struct matrix alocada, ou NULL em caso de erro ou dimensão inválida.
 */
struct matrix *matrix_new(unsigned int l, unsigned int c);

/**
 * @brief Libera toda a memória alocada para uma matriz de números tipo float.
 * @param m Ponteiro para a matriz a ser desalocada.
 */
void mat_free(struct matrix *m);

/**
 * @brief Atribui um valor em ponto flutuante na posição (i, j) da matriz.
 * @param m Ponteiro para a matriz de destino.
 * @param i Índice da linha (0 <= i < m->l).
 * @param j Índice da coluna (0 <= j < m->c).
 * @param valor Valor real a ser gravado.
 */
void matrix_set(struct matrix *m, int i, int j, float valor);

/**
 * @brief Lê o elemento armazenado na posição (i, j) da matriz.
 * @param m Ponteiro para a matriz.
 * @param i Índice da linha.
 * @param j Índice da coluna.
 * @return Valor armazenado em (i, j), ou 0.0 se o ponteiro ou os índices forem inválidos.
 */
float matrix_lecture(struct matrix *m, int i, int j);

/**
 * @brief Imprime os elementos de uma matriz de floats formatados no terminal.
 * @param m Ponteiro para a matriz a ser exibida.
 */
void matrix_print(struct matrix *m);

/**
 * @brief Calcula a soma de duas matrizes de mesmas dimensões (A + B).
 * @param a Ponteiro para a primeira matriz.
 * @param b Ponteiro para a segunda matriz.
 * @return Nova matriz resultante da soma, ou NULL se as dimensões forem incompatíveis.
 */
struct matrix *matrix_soma(struct matrix *a, struct matrix *b);

/**
 * @brief Calcula a subtração de duas matrizes de mesmas dimensões (A - B).
 * @param a Ponteiro para a primeira matriz A.
 * @param b Ponteiro para a segunda matriz B.
 * @return Nova matriz resultante da diferença, ou NULL se as dimensões forem incompatíveis.
 */
struct matrix *matrix_sub(struct matrix *a, struct matrix *b);

/**
 * @brief Multiplica todos os elementos de uma matriz por um escalar real.
 * @param m Ponteiro para a matriz original.
 * @param escalar Fator multiplicativo real.
 * @return Nova matriz escalada, ou NULL se @p m for NULL.
 */
struct matrix *matrix_escalar(struct matrix *m, float escalar);

/**
 * @brief Realiza a multiplicação matricial (A * B).
 * @param a Ponteiro para a matriz à esquerda (dimensão m x n).
 * @param b Ponteiro para a matriz à direita (dimensão n x p).
 * @return Nova matriz produto (dimensão m x p), ou NULL se @c a->c != @c b->l.
 */
struct matrix *matrix_mult(struct matrix *a, struct matrix *b);

/**
 * @brief Calcula a matriz transposta (M^T).
 * @param m Ponteiro para a matriz original (dimensão l x c).
 * @return Nova matriz transposta (dimensão c x l), ou NULL se @p m for NULL.
 */
struct matrix *matrix_transposta(struct matrix *m);

/**
 * @brief Cria e retorna uma nova matriz identidade de ordem n.
 * @param n Dimensão da matriz quadrada (n x n).
 * @return Ponteiro para a matriz identidade alocada, ou NULL em caso de falha de alocação.
 */
struct matrix *matriz_identity(int n);

/**
 * @brief Preenche uma matriz quadrada já existente como matriz identidade in-place.
 * @param m Ponteiro para a matriz quadrada (m->l == m->c).
 */
void matrix_set_identity(struct matrix *m);

/**
 * @brief Calcula o traço de uma matriz quadrada (soma dos elementos da diagonal principal).
 * @param m Ponteiro para a matriz quadrada.
 * @return Soma da diagonal principal, ou 0.0 se a matriz não for quadrada ou for NULL.
 */
float matrix_traco(struct matrix *m);

/**
 * @brief Calcula o determinante de uma matriz quadrada usando Expansão de Laplace recursiva.
 * @param m Ponteiro para a matriz quadrada.
 * @return Valor do determinante, ou 0.0 se a matriz for inválida ou não quadrada.
 */
float matrix_determ(struct matrix *m);

/**
 * @brief Aloca dinamicamente uma matriz de frações inicializada com 0/1 em todas as células.
 * @param l Número de linhas da matriz.
 * @param c Número de colunas da matriz.
 * @return Ponteiro para a nova @c struct matrix_fraction, ou NULL se falhar a alocação.
 */
struct matrix_fraction *mat_frac_new(unsigned int l, unsigned int c);

/**
 * @brief Define uma fração na posição (i, j) da matriz e a simplifica automaticamente.
 * @param m Ponteiro para a matriz de frações.
 * @param i Índice da linha (0 <= i < m->l).
 * @param j Índice da coluna (0 <= j < m->c).
 * @param num Numerador da fração.
 * @param den Denominador da fração (ignora a operação se den == 0).
 */
void matrix_set_fraction(struct matrix_fraction *m, unsigned int i, unsigned int j, int num, int den);

/**
 * @brief Imprime uma matriz de frações alinhada em colunas de largura fixa no terminal.
 * @details Exibe apenas o numerador quando o denominador for igual a 1.
 * @param m Ponteiro para a matriz de frações.
 */
void matrix_print_frac(struct matrix_fraction *m);

/**
 * @brief Escalona uma matriz de frações para a forma escalonada reduzida por linhas (Gauss-Jordan).
 * @details Executa in-place: pivoteamento parcial, normalização do pivô em 1/1 e zeramento
 * dos elementos acima e abaixo da diagonal principal com aritmética racional exata.
 * @param m Ponteiro para a matriz de frações a ser escalonada.
 */
void matrix_frac_escalonar(struct matrix_fraction *m);

/**
 * @brief Libera a memória alocada para uma matriz de frações.
 * @param m Ponteiro para a matriz a ser desalocada.
 */
void matrix_frac_free(struct matrix_fraction *m);

/**
 * @brief Insere uma matriz de frações ao final da lista encadeada.
 * @param l Ponteiro para o descritor da lista de matrizes.
 * @param m Ponteiro para a matriz de frações a ser adicionada.
 */
void lista_matrix_add(struct lista_matrix *l, struct matrix_fraction *m);

/**
 * @brief Aplica o escalonamento de Gauss-Jordan em todas as matrizes da lista encadeada.
 * @param l Lista de matrizes.
 */
void lista_matrix_escalonar(struct lista_matrix *l);

/**
 * @brief Imprime sequencialmente todas as matrizes armazenadas na lista encadeada.
 * @param l Ponteiro para o descritor da lista de matrizes.
 */
void lista_matrix_print(struct lista_matrix *l);

/**
 * @brief Desaloca todas as matrizes e nós da lista encadeada e reinicia o descritor.
 * @note Não executa @c free(l), permitindo que @c struct lista_matrix seja declarada na stack.
 * @param l Minha lista de matrizes.
 */
void lista_matrix_free(struct lista_matrix *l);

/** @} */

/**
 * @defgroup teoria_numeros 3. Teoria dos Números e Combinatória
 * @brief Funções de Máximo Divisor Comum, retornar se o número é primo ou não, contagem combinatória, Fibonacci e progressões.
 * @{
 */

/**
 * @brief Calcula o Máximo Divisor Comum (MDC) entre dois inteiros pelo Algoritmo de Euclides.
 * @param a Primeiro inteiro.
 * @param b Segundo inteiro.
 * @return Valor não negativo correspondente ao MDC(|a|, |b|).
 */
int mdc(int a, int b);

/**
 * @brief Calcula o Mínimo Múltiplo Comum (MMC) entre dois inteiros.
 * @param a Primeiro inteiro.
 * @param b Segundo inteiro.
 * @return Valor do MMC(|a|, |b|), ou 0 se algum dos argumentos for zero.
 */
int mmc(int a, int b);

/**
 * @brief Calcula o fatorial de um número natural (n!).
 * @param n Número inteiro não negativo.
 * @return Resultado de n! (retorna 1 para n <= 1).
 */
unsigned long fatorial(unsigned int n);

/**
 * @brief Verifica se um número inteiro é primo.
 * @param n Número inteiro a ser testado.
 * @return 1 se @p n for primo; 0 caso contrário.
 */
int primo(int n);

/**
 * @brief Calcula o número de arranjos simples A(n, p).
 * @param n Total de elementos disponíveis.
 * @param p Quantidade de elementos escolhidos e ordenados.
 * @return Valor de n! / (n - p)!, ou 0 se p > n.
 */
unsigned long arranjo_simples(unsigned int n, unsigned int p);

/**
 * @brief Calcula o número de combinações simples C(n, p).
 * @param n Total de elementos disponíveis.
 * @param p Tamanho de cada subconjunto.
 * @return Coeficiente binomial C(n, p), ou 0 se p > n.
 */
unsigned long combinacao_simples(unsigned int n, unsigned int p);

/**
 * @brief Calcula o número de combinações com repetição CR(n, p).
 * @param n Total de tipos de elementos disponíveis.
 * @param p Quantidade de escolhas permitidas.
 * @return Valor de C(n + p - 1, p).
 */
unsigned long combinacao_repeticao(unsigned int n, unsigned int p);

/**
 * @brief Calcula o número de arranjos com repetição AR(n, p) = n^p.
 * @param n Base (quantidade de elementos disponíveis).
 * @param p Expoente (quantidade de posições).
 * @return Resultado de n elevado a p.
 */
unsigned long arranjo_repeticao(unsigned int n, unsigned int p);

/**
 * @brief Calcula o n-ésimo termo da sequência de Fibonacci.
 * @param n Índice do termo desejado (F(0) = 0, F(1) = 1).
 * @return Valor do n-ésimo número de Fibonacci.
 */
unsigned long fibonacci(unsigned int n);

/**
 * @brief Calcula o n-ésimo termo de uma Progressão Aritmética (PA).
 * @param a1 Primeiro termo da PA.
 * @param r Razão da PA.
 * @param n Posição do termo desejado (n >= 1).
 * @return Valor do termo a_n, ou 0.0 se n == 0.
 */
float pa_termo(float a1, float r, unsigned int n);

/**
 * @brief Calcula a soma dos n primeiros termos de uma Progressão Aritmética (PA).
 * @param a1 Primeiro termo da PA.
 * @param r Razão da PA.
 * @param n Quantidade de termos a somar.
 * @return Soma S_n da PA, ou 0.0 se n == 0.
 */
float pa_soma(float a1, float r, unsigned int n);

/**
 * @brief Calcula a soma dos n primeiros termos de uma Progressão Geométrica (PG).
 * @param a1 Primeiro termo da PG.
 * @param q Razão da PG.
 * @param n Quantidade de termos a somar.
 * @return Soma S_n da PG, ou 0.0 se n == 0.
 */
float pg_soma(float a1, float q, unsigned int n);

/** @} */

/**
 * @defgroup estrutura_dados 4. Estruturas de Dados (Lista Encadeada de Inteiros)
 * @brief Implementação de lista simplesmente encadeada dinâmica para inteiros.
 * @{
 */

/**
 * @struct element
 * @brief Nó de uma lista simplesmente encadeada contendo um valor inteiro.
 */
struct element {
    int value;            /**< Valor inteiro armazenado no nó. */
    struct element *next; /**< Ponteiro para o próximo nó da lista. */
};

/**
 * @struct lista
 * @brief Descritor de uma lista simplesmente encadeada de inteiros.
 */
struct lista {
    struct element *first; /**< Ponteiro para o primeiro nó da lista. */
    int n;                 /**< Contador de elementos presentes na lista. */
};

/**
 * @brief Imprime todos os elementos da lista encadeada no formato "v1 -> v2 -> NULL".
 * @param l Ponteiro para o descritor da lista.
 */
void list_print(struct lista *l);

/**
 * @brief Aloca na memória um novo nó inicializado com o inteiro informado.
 * @param value Valor inteiro a ser guardado no nó.
 * @return Ponteiro para o novo @c struct element, ou NULL se falhar a alocação.
 */
struct element *new_element(int value);

/**
 * @brief Insere um nó já alocado no final da lista encadeada.
 * @param l Ponteiro para o descritor da lista.
 * @param elemento Ponteiro para o nó a ser inserido.
 */
void list_insert_final(struct lista *l, struct element *elemento);

/**
 * @brief Insere um nó já alocado no início da lista encadeada.
 * @param l Ponteiro para o descritor da lista.
 * @param elemento Ponteiro para o nó a ser inserido.
 */
void list_insert_comeco(struct lista *l, struct element *elemento);

/**
 * @brief Lê argumentos inteiros da linha de comando (argv) e insere no final da lista.
 * @param l Ponteiro para o descritor da lista.
 * @param argc Quantidade de argumentos passados ao programa.
 * @param argv Vetor de strings contendo os argumentos de entrada.
 */
void add_via_terminal(struct lista *l, int argc, char *argv[]);

/**
 * @brief Remove e desaloca o último elemento da lista encadeada.
 * @param l Ponteiro para o descritor da lista.
 */
void remove_final(struct lista *l);

/**
 * @brief Busca e remove a primeira ocorrência de um valor inteiro na lista.
 * @param l Ponteiro para o descritor da lista.
 * @param value Valor inteiro a ser removido.
 */
void remove_by_value(struct lista *l, int value);

/**
 * @brief Remove o nó localizado em uma posição específica (indexada a partir de 1).
 * @param l Ponteiro para o descritor da lista.
 * @param index Posição do elemento a ser removido (1 <= index <= l->n).
 */
void remove_by_position(struct lista *l, int index);

/**
 * @brief Libera todos os nós da lista encadeada e reinicia seus campos.
 * @param l Ponteiro para o descritor da lista.
 */
void free_list(struct lista *l);

/** @} */

/**
 * @defgroup estatistica 5. Estatística Descritiva
 * @brief Medidas de tendência central para conjuntos de dados reais.
 * @{
 */

/**
 * @brief Calcula a média aritmética simples de um vetor de floats.
 * @param v Ponteiro para o vetor de valores.
 * @param n Quantidade de elementos no vetor.
 * @return Média aritmética, ou 0.0 se @p v for NULL ou @p n == 0.
 */
float media(float *v, unsigned int n);

/**
 * @brief Calcula a mediana de um vetor de floats sem alterar o vetor original.
 * @param v Ponteiro para o vetor de valores.
 * @param n Quantidade de elementos no vetor.
 * @return Valor mediano do conjunto, ou 0.0 se @p v for NULL ou @p n == 0.
 */
float mediana(float *v, unsigned int n);

/**
 * @brief Calcula a média aritmética ponderada de um vetor de valores e seus respectivos pesos.
 * @param v Ponteiro para o vetor de valores.
 * @param pesos Ponteiro para o vetor de pesos correspondentes.
 * @param n Quantidade de elementos.
 * @return Média ponderada calculada.
 */
float media_ponderada(float *v, float *pesos, unsigned int n);

/**
 * @brief Determina a moda (valor de maior frequência absoluta) de um vetor de floats.
 * @param v Ponteiro para o vetor de valores.
 * @param n Quantidade de elementos no vetor.
 * @return Elemento mais frequente em @p v, ou 0.0 se @p v for NULL.
 */
float moda(float *v, unsigned int n);

/** @} */

#endif /* MATHCORE_H */
