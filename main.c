/*
O USO DA PILHA É NECESSÁRIO POIS PRECISAMOS GUARDAR OS LIMITES (ÍNDICES) DOS SUBVETORES QUE
AINDA SERÃO ORDENADOS ENQUANTO OUTRA PARTIÇÃO É PROCESSADA. A PILHA NOS TRAZ EXATAMENTE ESSE
CONTROLE POR SEGUIR A LÓGICA LIFO (LAST IN, FIRST OUT), SIMULANDO A PILHA DE EXECUÇÃO DA 
RECURSÃO.

SOBRE A ESTRATÉGIA DA PILHA:
SIM, A ESTRATÉGIA FAZ TOTAL SENTIDO. AO EMPILHAR PRIMEIRO OS ÍNDICES DA PARTIÇÃO MAIOR E, EM
SEGUIDA, OS DA PARTIÇÃO MENOR, GARANTIMOS QUE O SUBVETOR MENOR SEJA PROCESSADO PRIMEIRO. COMO
A MENOR PARTIÇÃO TEM NO MÁXIMO METADE DO TAMANHO DO VETOR ATUAL (O QUE OCORRE QUANDO O PIVÔ
CAI EXATAMENTE NO CENTRO), O NÚMERO DE ELEMENTOS ACUMULADOS NA PILHA FICA LIMITADO A O(LOG N)
MESMO NO PIOR CASO DE PARTICIONAMENTO, QUE É QUANDO O PIVOT FICA DIVIDE O VETOR EM UM SUBVETOR
DE N-1 POSIÇÕES E UM SUBVETOR DE 1 POSIÇÃO. IMAGINANDO QUE O PIOR CASO ACONTEÇA EM TODAS AS 
ITERAÇÕES (COMO QUANDO O ARRAY JÁ ESTÁ ORDENADO E EU USO PARTIÇÃO DE LOMUTO), PROCESSANDO O
MENOR SUBVETOR PRIMEIRO, A MINHA PILHA SEMPRE VAI TER NO MÁXIMO 2 ELEMENTOS, POIS EU PROCESSO
O SUBVETOR COM 1 E DESEMPILHO O COM N-1, ENTÃO PARTICIONO EM UM DE N-2 E OUTRO DE 1, PROCESSO
O DE 1 E DESEMPILHO O DE N-2, E ASSIM POR DIANTE.
 */
#include<stdio.h>
#include"./stack/stack.h"

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int *array, int start, int end) {
    int swap_index = start;

    for (int i = start; i < end; i++) {
        if (array[i] < array[end]) {
            swap(&array[i], &array[swap_index]);
            swap_index++;
        }
    }

    swap(&array[end], &array[swap_index]);

    return swap_index;
}

void iterative_quick_sort(int* array, int size) {
    if (array == NULL || size <= 1) return;

    t_stack *stack = create_stack();
    push(stack, 0, size - 1);

    while (!is_empty(stack)) {
        int start, end;
        pop(stack, &start, &end);

        if (start >= end) continue;

        int pivot = partition(array, start, end);

        int left_size = pivot - start;
        int right_size = end - pivot;

        if (left_size > right_size) {
            push(stack, start, pivot - 1);
            push(stack, pivot + 1, end);
        } else {
            push(stack, pivot + 1, end);
            push(stack, start, pivot - 1);
        }
    }

    destroy(stack);
}

void print_array(int *array, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", array[i]);
        if (i != size - 1) {
            printf(", ");
        }
    }
    printf("]");
}

void unit_test(int *array, int *expected, int size) {
    printf("Testing for ");
    print_array(array, size);

    iterative_quick_sort(array, size);

    for (int i = 0; i < size; i++) {
        if (array[i] != expected[i]) {
            printf(": failed!\n");
            printf("\tExpected: ");
            print_array(expected, size);
            printf("\n\tReceived: ");
            print_array(array, size);
            printf("\n\n");
            return;
        }
    }

    printf(": passed!\n\tResult: ");
    print_array(array, size);
    printf("\n\n");
}

int main() {
    int array1[] = {5, 2, 8, 1, 0, 3};
    int expected1[] = {0, 1, 2, 3, 5, 8};
    unit_test(array1, expected1, 6);

    int array2[] = {9, 1, 3, 4, 5, 8, 9, 8, 10};
    int expected2[] = {1, 3, 4, 5, 8, 8, 9, 9, 10};
    unit_test(array2, expected2, 9);

    int array3[] = {1, 2, 3, 4, 5};
    int expected3[] = {1, 2, 3, 4, 5};
    unit_test(array3, expected3, 5);

    int array4[] = {4, 3, 2, 1};
    int expected4[] = {1, 2, 3, 4};
    unit_test(array4, expected4, 4);

    unit_test(NULL, NULL, 0);

    int array5[] = {-1, -10, 0, 4, 8, 1, -1};
    int expected5[] = {-10, -1, -1, 0, 1, 4, 8};
    unit_test(array5, expected5, 7);

    int array6[] = {1, 1, 1};
    int expected6[] = {1, 1, 1};
    unit_test(array6, expected6, 3);

    int array7[] = {10};
    int expected7[] = {10};
    unit_test(array7, expected7, 1);

    printf("----------------------------------------------------------------------------\n");
    printf("Manual test\n\n");
    printf("Insert the size of the array you want to order in one line and insert\n");
    printf("the elements of the array in the other line separated by spaces:\n");

    int size;
    scanf("%d", &size);

    int array8[size];

    for (int i = 0; i < size; i++) {
        scanf("%d", &array8[i]);
    }

    iterative_quick_sort(array8, size);

    printf("\nResult\n");
    print_array(array8, size);

    printf("\n\nEnd of the program\n");

    return 0;
}
