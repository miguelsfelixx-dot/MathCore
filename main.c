#include "mathcore.h"

int main(void) {
    struct lista_matrix l;
    l.first = NULL;
    l.n = 0;


    // Cria e preenche a Matriz 1 (3x4) com frações
    struct matrix_fraction *m1 = mat_frac_new(3, 4);

    // Linha 0 (1): (2/5) (1/3) (1/4) (33/40)
    matrix_set_fraction(m1, 0, 0, 2, 5);  matrix_set_fraction(m1, 0, 1, 1, 3);
    matrix_set_fraction(m1, 0, 2, -1, 4); matrix_set_fraction(m1, 0, 3, 33, 40);

    // Linha 1 (2): (-3/2) (1/3) (2/7) (-39/28)
    matrix_set_fraction(m1, 1, 0, -3, 2); matrix_set_fraction(m1, 1, 1, -1, 3);
    matrix_set_fraction(m1, 1, 2, 2, 7);  matrix_set_fraction(m1, 1, 3, -39, 28);

    // Linha 2 (3): (-2/8) (1/7) (2/3) (-41/168)
    matrix_set_fraction(m1, 2, 0, -2, 8); matrix_set_fraction(m1, 2, 1, 1, 7);
    matrix_set_fraction(m1, 2, 2, 2, 3);  matrix_set_fraction(m1, 2, 3, -41, 168);

    // Cria e preenche a Matriz 2 (2x3) com frações */
    struct matrix_fraction *m2 = mat_frac_new(2, 3);
    //linha 0 (1) = 1/2 1/3 5/6
    matrix_set_fraction(m2, 0, 0, 1, 2);  matrix_set_fraction(m2, 0, 1, 1, 3);  matrix_set_fraction(m2, 0, 2, 5, 6);
    //linha 1 (2) = 2/3 -1/2 1/6
    matrix_set_fraction(m2, 1, 0, 2, 3);  matrix_set_fraction(m2, 1, 1, -1, 2);  matrix_set_fraction(m2, 1, 2, 1, 6);

    // Insere as matrizes na lista passando &l */
    lista_matrix_add(&l, m1);
    lista_matrix_add(&l, m2);

    printf("ANTES DO ESCALONAMENTO\n");
    lista_matrix_print(&l);

    // Escalona todas as matrizes da lista */
    lista_matrix_escalonar(&l);

    printf("DEPOIS DO ESCALONAMENTO\n");
    lista_matrix_print(&l);

    // Libera todas as matrizes e nós da lista */
    lista_matrix_free(&l);

    return 0;
}
