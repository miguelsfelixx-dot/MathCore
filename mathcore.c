#include "mathcore.h"

int mdc(int a, int b) {
    if (a<0) a = -a;
    if (b<0) b = -b;

    while (b != 0) {
        int resto = a % b;
        a = b;
        b = resto;
    }
    return a;
}

int mmc(int a, int b) {
    if (a == 0 || b == 0) {
        return 0;
    }
    if (a<0) a = -a;
    if (b<0) b = -b;
    
    return (a / mdc(a,b)) * b;
}

unsigned long fatorial(unsigned int n) {
    if (n <= 1) {
        return 1;
    }
    return n * fatorial(n-1);
}

int primo(int n) {
    if (n <= 1) return 0;

    for (int i = 2; i < n; i++) {
        if (n % i == 0) {
            return 0;
        } 
    }

    return 1;
}

unsigned long arranjo_simples(unsigned int n, unsigned int p) {
    if (p > n) {
        return 0;
    }
    if (p == 0) {
        return 1;
    }

    unsigned long resultado = 1;
    for (unsigned int i = 0; i < p; i++) {
        resultado *= (n - i);
    }

    return resultado;
}

unsigned long combinacao_simples(unsigned int n, unsigned int p) {
    if (p > n) {
        return 0;
    }
    if (p == 0 || p == n) {
        return 1;
    }
    /* Simetria: C(n, p) == C(n, n - p), reduz a quantidade de operações */
    if (p > n - p) {
        p = n - p;
    }

    unsigned long resultado = 1;
    for(unsigned int i = 1; i <= p; i++) {
        resultado = (resultado * (n - i + 1)) / i;
    }

    return resultado;
}

unsigned long combinacao_repeticao(unsigned int n, unsigned int p) {
    if (n == 0 && p > 0) return 0;
    if (p == 0) return 1;
    return combinacao_simples(n + p - 1, p);                // CR_{n,p} = C(n + p - 1, p)
}

unsigned long arranjo_repeticao(unsigned int n, unsigned int p) {
    unsigned long res = 1;
    for (unsigned int i = 0; i < p; i++) {
        res *= n;
    }
    return res;
}

float pa_termo(float a1, float r, unsigned int n) {
    if (n == 0) {
        return 0.0;
    }
    return a1 + (n -1) * r;
}

float pa_soma(float a1, float r, unsigned int n) {
    if (n == 0) return 0.0;
    float an = pa_termo(a1, r, n);
    return ((a1 + an) * (float)n) / 2.0;
}

float pg_soma(float a1, float q, unsigned int n) {
    if (n == 0) return 0.0;

    if (q == 1.0) {
        return a1 * (float)n;
    }
    return a1 * (pow(q, (float)n) - 1.0) / (q - 1.0);
}

unsigned long fibonacci(unsigned int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n-1) + fibonacci(n-2);
}

struct fraction simp_fraction(struct fraction f) {
    if (f.num == 0) {
        f.den = 1;
        return f;
    }
    if (f.den == 0) {
        f.num = 0;
        return f;
    }

/*Se o denominador for negativo, passamos o sinal para o numerador*/
    if (f.den < 0) {
        f.num = -f.num;
        f.den = -f.den;
    }

    int divisor = mdc(f.num, f.den);
    f.num = (f.num / divisor);
    f.den = (f.den / divisor);
    
    return f;
}

struct fraction soma_frac(struct fraction a, struct fraction b) {
    struct fraction result = {0, 0};
    
    if (a.den == 0 || b.den == 0) {
        return result;
    }

/* Simplifico as frações ou tiro o sinal do denominador se for negativo */
    a = simp_fraction(a);
    b = simp_fraction(b);

    int denominador_comum = mmc(a.den, b.den);
    int total = a.num * (denominador_comum / a.den) + b.num * (denominador_comum / b.den);

    result.num = total;
    result.den = denominador_comum;

    return simp_fraction(result);
}

struct fraction sub_frac(struct fraction a, struct fraction b) {

    struct fraction resultado = {0, 0};

    if (a.den == 0 || b.den == 0) {
        return resultado;
    }

    a = simp_fraction(a);
    b = simp_fraction(b);

    int denominador_comum = mmc(a.den, b.den);
    int total = a.num * (denominador_comum / a.den) - b.num * (denominador_comum / b.den);

    resultado.num = total;
    resultado.den = denominador_comum;
    
    return simp_fraction(resultado);
}

struct fraction mult_frac(struct fraction a, struct fraction b) {
    struct fraction resultado = {0, 0};

    if (a.den == 0 || b.den == 0) {
        return resultado;
    }
    a = simp_fraction(a);
    b = simp_fraction(b);

    resultado.num = a.num * b.num;
    resultado.den = a.den * b.den;
    
    return simp_fraction(resultado);
}

struct fraction div_frac(struct fraction a, struct fraction b) {
    struct fraction resultado = {0, 0};

    if (b.num == 0 || b.den == 0 || a.den == 0) {
        return resultado;
    }
    a = simp_fraction(a);
    b = simp_fraction(b);

    resultado.num = a.num * b.den;
    resultado.den = a.den * b.num;

    return simp_fraction(resultado);
}

struct matrix *matrix_new(unsigned int l, unsigned int c) {
    if (l == 0 || c == 0) {
        return NULL;
    }
    
    struct matrix *m = malloc(sizeof(struct matrix));
    if (m == NULL) return NULL;

    m->l = l;
    m->c = c;
    m->v = calloc(l * c, sizeof(float));
    if (m->v == NULL) {
        free(m);
        return NULL;
    }
    return m;
}

void mat_free(struct matrix *m) {
    if (m != NULL) {
        free(m->v);
        free(m);
    }
}

void matrix_set(struct matrix *m, int i, int j, float valor) {
    if (m != NULL && i < m->l && j < m->c) {
        m->v[i * m->c + j] = valor;
    }
}

float matrix_lecture(struct matrix *m, int i, int j) {
    if (m != NULL && i < m->l && j < m->c) {
        return m->v[i * m->c + j];
    }
    return 0.0;
}

void matrix_print(struct matrix *m) {
    if (m == NULL) {
        printf("NULL\n");
        return;
    }
    for (int i = 0; i < m->l; i++) {
        for(int j = 0; j < m->c; j++) {
            printf("%0.1f ", m->v[i * m->c + j]);
        }
        printf("\n");
    }
}

struct matrix *matrix_soma(struct matrix *a, struct matrix *b) {
    if (a->l != b->l || a->c != b->c || a == NULL || b == NULL) {
        return NULL;
    }

    struct matrix *result = matrix_new(a->l, a->c);
    if (result == NULL) {
        return NULL;
    }

   int total = a->l * a->c;
    for (int k = 0; k < total; k++) {
        result->v[k] = a->v[k] + b->v[k];
    }

    return result;
}

struct matrix *matrix_sub(struct matrix *a, struct matrix *b) {
    if (a == NULL || b == NULL || a->l != b->l || a->c != b->c) {
        return NULL;
    }
    struct matrix *result = matrix_new(a->l, a->c);
    if (result == NULL) {
        return NULL;
    }

   int total = a->l * a->c;
    for (int k = 0; k < total; k++) {
        result->v[k] = a->v[k] - b->v[k];
    }

    return result;
}

struct matrix *matrix_escalar(struct matrix *m, float escalar) {
    if (m == NULL) {
        return NULL;
    }

    struct matrix *res = matrix_new(m->l, m->c);
    if (res == NULL) {
        return NULL;
    }

    int total = m->c * m->l;
    for (int k = 0; k < total; k++) {
        res->v[k] = m->v[k] * escalar;
    }

    return res;
}

struct matrix *matrix_mult(struct matrix *a, struct matrix *b) {
    if (a == NULL || b == NULL || a->c != b->l) {
        return NULL;
    }

    struct matrix *res = matrix_new(a->l, b->c);
    if (res == NULL) {
        return NULL;
    }

    for (unsigned int i = 0; i < a->l; i++) {
        for (unsigned int j = 0; j < b->c; j++) {
            float soma = 0.0;
            for (int k = 0; k < a->c; k++) {
                soma += a->v[i * a->c + k] * b->v[k * b->c + j];
            }
            res->v[i * res->c + j] = soma;
        }
    }

    return res;
}

struct matrix *matrix_transposta(struct matrix *m) {
    if (m == NULL) return NULL;

    struct matrix *result = matrix_new(m->c, m->l);

    if (result == NULL) return NULL;

    for(int i = 0; i < m->l; i++) {
        for(int j = 0; j < m->c; j++){
            result->v[j * result->c + i] = m->v[i * m->c + j];
        }
    }
    return result;
}

struct matrix *matriz_identity(int n) {
    struct matrix *identity = matrix_new(n, n);

    if (identity == NULL) return NULL;

    for(int i = 0; i < n; i++){
        identity->v[i * n + i] = 1.0; 
    }
    return identity;
}

void matrix_set_identity(struct matrix *m) {
    if (m == NULL || m->v == NULL || m->l != m->c) {
        return;
    }

    for (int i = 0; i < m->l; i++) {
        for (int j = 0; j < m->c; j++) {
            if (i == j) {
                m->v[i * m->c + j] = 1.0;
            } else {
                m->v[i * m->c + j] = 0.0;
            }
        }
    }
}

float matrix_traco(struct matrix *m) {
    if (m == NULL || m->v == NULL || m->l != m->c) {
        return 0.0;
    }

    float soma = 0.0;

    for(int i = 0; i < m->l; i++) {
        soma += m->v[i * m->c + i];
    }
    return soma;
}

float matrix_determ(struct matrix *m) {                                    //determinante por laplace de forma recursiva
    if (m == NULL || m->v == NULL || m->l != m->c || m->l == 0) {
        return 0.0;
    }

    unsigned int n = m->l;

    if (n == 1) {
        return m->v[0];
    }

    if (n == 2) {
        return m->v[0] * m->v[3] - m->v[1] * m->v[2];
    }
    float determinante = 0.0;
    float sinal = 1.0;                   //Representa o (-1)^i+j do cofator

    for (int col = 0; col < n; col++) {
        struct matrix *c = matrix_new(n-1, n-1);
        if (c == NULL) return 0.0;
        int c_i = 0;

        for (int i = 1; i < n; i++) {
            int c_j = 0;
            for (int j = 0; j< n; j++) {
                if (j == col) continue;
                c->v[c_i * (n-1) + c_j] = m->v[i * n + j];
                c_j++;
            }
            c_i++;
        }
        determinante += sinal * m->v[col] * matrix_determ(c);
        sinal = -sinal;
        mat_free(c);
    }

    return determinante;
}


struct matrix_fraction *mat_frac_new(unsigned int l, unsigned int c) {
    struct matrix_fraction *m = malloc(sizeof(struct matrix_fraction));
    if (m == NULL) return NULL;

    m->l = l;
    m->c = c;
    m->v = malloc(l * c * sizeof(struct fraction));
    if (m->v == NULL) {
        free(m);
        return NULL;
    }

    for (int i = 0; i < l * c; i++) {
        m->v[i].num = 0;
        m->v[i].den = 1;
    }

    return m;
}

void matrix_set_fraction(struct matrix_fraction *m, unsigned int i, unsigned int j, int num, int den) {
    if (m == NULL || i >= m->l || j >= m->c || den == 0) return;
    
    struct fraction f = {num, den};
    m->v[i * m->c + j] = simp_fraction(f);
}

void matrix_print_frac(struct matrix_fraction *m) {
    if (m == NULL) return;

    for(int i = 0; i < m->l; i++) {
        for(int j = 0; j < m->c; j++){
            struct fraction f = m->v[i * m->c + j];
            if (f.den == 1) {
                printf("%7d ", f.num);
            } else {
                printf("%4d/%-2d ", f.num, f.den);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void matrix_frac_escalonar(struct matrix_fraction *m) {
    // Verifica se o ponteiro da matriz é nulo para evitar falha de segmentação (SegFault)
    if (m == NULL) return;

    // Define o número máximo de pivôs na diagonal principal: min(linhas, colunas)
    unsigned int limite;
    if (m->l < m->c) {
        limite = m->l;
    } else {
        limite = m->c;
    }

    // Percorre cada posição da diagonal principal onde deve existir um pivô
    for (unsigned int k = 0; k < limite; k++) {

        //Verifica se o pivô atual m[k][k] é zero (numerador == 0)
        // A indexação linear (k * m->c + k) acessa a linha k, coluna k na memória contígua
        if (m->v[k * m->c + k].num == 0) {
            // Guarda o índice da linha candidata para troca (inicialmente a própria linha k)
            unsigned int troca = k;

            // Procura, nas linhas abaixo de k, a primeira que tenha elemento não nulo na coluna k
            for (unsigned int i = k + 1; i < m->l; i++) {
                if (m->v[i * m->c + k].num != 0) {
                    troca = i; // Registra a linha encontrada
                    break;     // Interrompe a busca assim que acha o primeiro pivô válido
                }
            }

            // Se nenhuma linha abaixo tinha elemento diferente de zero na coluna k,
            // toda a coluna abaixo da diagonal já é nula; avança para o próximo pivô
            if (troca == k) {
                continue;
            }

            // Troca todos os elementos da linha k com os da linha 'troca', coluna por coluna
            for (unsigned int j = 0; j < m->c; j++) {
                struct fraction temp = m->v[k * m->c + j];               // Salva fração da linha k
                m->v[k * m->c + j] = m->v[troca * m->c + j];             // Copia fração de 'troca' para k
                m->v[troca * m->c + j] = temp;                           // Restaura fração salva em 'troca'
            }
        }

        //Transforma o pivô m[k][k] em 1/1
        // Armazena o valor atual do pivô antes que a própria célula m[k][k] seja sobrescrita no loop
        struct fraction pivo = m->v[k * m->c + k];

        // Percorre a linha k a partir da coluna k (colunas anteriores já estão zeradas)
        for (unsigned int j = k; j < m->c; j++) {
            // Divide o elemento atual pelo pivô para escalonar a linha
            struct fraction divid = div_frac(m->v[k * m->c + j], pivo);
            // Garante que a fração resultante fique na forma irredutível
            m->v[k * m->c + j] = simp_fraction(divid);
        }

        //zera todos os elementos acima e abaixo do pivô na coluna k
        for (unsigned int i = 0; i < m->l; i++) {

            // Pula a própria linha do pivô para não zerar o 1/1 recém-calculado
            if (i == k) {
                continue;
            }

            // Captura o fator multiplicativo m[i][k] que precisa ser zerado na linha i
            struct fraction fat = m->v[i * m->c + k];

            // Se o elemento na coluna k já for zero, a linha i não precisa ser alterada
            if (fat.num == 0) {
                continue;
            }

            // Aplica a operação elementar: Linha[i] = Linha[i] - (fator * Linha[k])
            // Começa em j = k porque as colunas anteriores a k na linha do pivô são zero
            for (unsigned int j = k; j < m->c; j++) {
                // Multiplica o fator pelo elemento correspondente da linha do pivô
                struct fraction produto = mult_frac(fat, m->v[k * m->c + j]);
                // Subtrai o produto do elemento atual da linha i (sub_frac já retorna simplificado)
                struct fraction resultado = sub_frac(m->v[i * m->c + j], produto);
                // Atualiza a célula m[i][j] com a nova fração exata
                m->v[i * m->c + j] = resultado;
            }
        }
    }
}

void matrix_frac_free(struct matrix_fraction *m) {
        if (m != NULL) {
        free(m->v);
        free(m);
    }
}


void lista_matrix_add(struct lista_matrix *l, struct matrix_fraction *m) {
    if (l == NULL || m == NULL) return;

    struct element_matrix *novo = malloc(sizeof(struct element_matrix));
    if (novo == NULL) return;

    novo->matriz = m;
    novo->next = NULL;

    if (l->first == NULL) {
        l->first = novo;
    } else { 
        struct element_matrix *atual = l->first;
        while (atual->next != NULL) {
            atual = atual->next;
        }
        atual->next = novo;
    }

    l->n++;
}

void lista_matrix_escalonar(struct lista_matrix *l) {
    if (l == NULL || l->first == NULL) return;

    struct element_matrix *atual = l->first;
    while (atual != NULL) {
        matrix_frac_escalonar(atual->matriz);
        atual = atual->next;
    }
}

void lista_matrix_print(struct lista_matrix *l) {
    if (l == NULL) return;

    struct element_matrix *atual = l->first;
    int i = 1;

    while (atual != NULL) {
        printf("Matriz %d de %d: \n", i, l->n);
        matrix_print_frac(atual->matriz);
        atual = atual->next;
        i++;
    }
}

void lista_matrix_free(struct lista_matrix *l) {
    if (l == NULL) return;

    struct element_matrix *atual = l->first;
    while (atual != NULL) {
        struct element_matrix *temp = atual->next;
        matrix_frac_free(atual->matriz);
        free(atual);
        atual = temp;
    }

    l->first = NULL;
    l->n = 0;
}



void list_print(struct lista *l) {
    struct element *atual = l->first;
    while (atual != NULL) {
        printf("%d -> ", atual->value);
        atual = atual->next;
    }
    printf("NULL\n");
}


struct element *new_element(int value) {
    struct element *novo = malloc(sizeof(struct element));
    if (novo == NULL) return NULL;
    novo->value = value;
    novo->next = NULL;
    /*
     Resultado na memória:
     EX: novo -> [ value: 15 | next: NULL ]
     */
     return novo;
}


void list_insert_final(struct lista *l, struct element *elemento) {
    elemento->next = NULL;
    if (l->first == NULL) {
        l->first = elemento;    //se a lista estiver vazia, o elemento entra no primeiro lugar da lista

    } else {       //se a lista estiver com algum elemento, percorro a lista até o final e coloco no campo next do último elemento da lista

        struct element *atual = l->first;
        while (atual->next != NULL) {
            atual = atual->next;
        }
        atual->next = elemento;
    }
    l->n++;
}


void list_insert_comeco(struct lista *l, struct element *elemento) {
    elemento->next = l->first;
    l->first = elemento;
    l->n++;
}

void add_via_terminal(struct lista *l, int argc, char *argv[]) {
    if (l == NULL) return;
    for (int i = 1; i < argc; i++) {
        list_insert_final(l, new_element(atoi(argv[i])));
    }
}

void remove_final(struct lista *l) {
    if (l == NULL || l->first == NULL) {
        return;
    }

    struct element *atual = l->first;
    struct element *anterior = NULL;

    while (atual->next != NULL) {
        anterior = atual;
        atual = atual->next;
    }

    printf("Removido no final: %d\n", atual->value);

    if (anterior == NULL) {
        /* A lista tinha apenas 1 elemento */
        l->first = NULL;
    } else {
        anterior->next = NULL;
    }

    free(atual);
    l->n--;
}

void remove_by_value(struct lista *l, int value) {
    if (l == NULL || l->first == NULL) {
        printf("Lista vazia\n");
        return;
    }

    struct element *atual = l->first;
    struct element *anterior = NULL;

    if (atual->value == value) {
        l->first = atual->next;
        printf("Removido: %d\n", atual->value);
        free(atual);
        l->n--;
        return;
    }

    while (atual != NULL) {
        if (atual->value == value) {
            anterior->next = atual->next;
            printf("Removido: %d\n", atual->value);
            free(atual);
            l->n--;
            return;
        }
        anterior = atual;
        atual = atual->next;
    }

    printf("Não encontrado\n");
}

void remove_by_position(struct lista *l, int index) {
    if (l == NULL || l->first == NULL || index < 1 || index > l->n) {
        printf("Impossível remover\n");
        return;
    }

    struct element *atual = l->first;
    struct element *anterior = NULL;
    int i = 1;

    if (index == 1) {
        l->first = atual->next;
        printf("Removido posição %d: %d\n", index, atual->value);
        free(atual);
        l->n--;
        return;
    }

    while (i < index) {
        anterior = atual;
        atual = atual->next;
        i++;
    }

    anterior->next = atual->next;
    printf("Removido posição %d: %d\n", index, atual->value);
    free(atual);
    l->n--;
}

void free_list(struct lista *l) {
    struct element *atual = l->first;
    struct element*temp;
    while (atual != NULL) {
        temp = atual->next;
        free(atual);
        atual = temp;
        l->n--;
    }
    l->first = NULL;
}

float media(float *v, unsigned int n) {
    if (v == NULL || n == 0) {
        return 0.0;
    }
    float soma = 0.0;

    for(unsigned int i = 0; i < n; i++) {
        soma += v[i];
    }

    return soma / (float)n;
}

float mediana(float *v, unsigned int n) {
    if (v == NULL || n == 0) {
        return 0.0;
    }
    
    float *temp = malloc(n * sizeof(float));

    for (int i = 0; i < n; i++) {
        temp[i] = v[i];
    }

/* Ordenando a lista em ordem crescente */
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (temp[j] < temp[i]) {
                float aux = temp[i];
                temp[i] = temp[j];
                temp[j] = aux;
            }
        }
    }

    float mediana;

    if (n % 2 == 1) {
        mediana = temp[n / 2];
    } else {
        mediana = (temp[n / 2 - 1] + temp[n / 2]) / 2.0;
    }

    free(temp);
    return mediana;
}

float media_ponderada(float *v, float *pesos, unsigned int n) {
    float soma = 0.0;
    float soma_p = 0.0;

    for (int i = 0; i < n; i++) {
        soma += pesos[i];
        soma_p += v[i] * pesos[i];
    }

    return soma_p / soma;
}

float moda(float *v, unsigned int n) {
    if (v == NULL) return 0.0;
    float moda = v[0];
    int cont = 0;

    for(int i = 0; i < n; i++) {
        int cont2 = 0;
        for (int j = 0; j < n; j++) {
            if (v[j] == v[i]) {
                cont2++;
            }
        }
        if (cont2 > cont) {
            cont = cont2;
            moda = v[i];
        }
    }
    return moda;
}


