#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;


No *criar_arvore() {
    return NULL;
}

No *criar_no(int valor) {
    No *novo = (No *)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No *inserir_no(No *atual, int valor) {
    if (atual == NULL)
        return criar_no(valor);

    if (valor < atual->valor)
        atual->esq = inserir_no(atual->esq, valor);
    else
        atual->dir = inserir_no(atual->dir, valor);

    return atual;
}


void mostrar_todos(No *atual) {
    if (atual == NULL)
        return;
    mostrar_todos(atual->esq);
    printf("%d ", atual->valor);
    mostrar_todos(atual->dir);
}


void mostrar_subarvore(No *no) {
    if (no == NULL)
        return;
    printf("%d ", no->valor);
    mostrar_subarvore(no->esq);
    mostrar_subarvore(no->dir);
}

No *buscar_no(No *atual, int valor) {
    if (atual == NULL)
        return NULL;
    if (atual->valor == valor)
        return atual;
    if (valor < atual->valor)
        return buscar_no(atual->esq, valor);
    return buscar_no(atual->dir, valor);
}

int main() {
    No *arvore = criar_arvore();
    int opcao, valor;

    do {
        printf("\nMENU\n");
        printf("1 - Inserir numero\n");
        printf("2 - Mostrar todos\n");
        printf("3 - Mostrar a sub-arvore direita de um no\n");
        printf("4 - Mostrar a sub-arvore esquerda de um no\n");
        printf("5 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            printf("Digite o numero: ");
            scanf("%d", &valor);
            arvore = inserir_no(arvore, valor);
            break;

        case 2:
            printf("Todos os nos: ");
            mostrar_todos(arvore);
            printf("\n");
            break;

        case 3:
            printf("Digite o no: ");
            scanf("%d", &valor);
            {
                No *no = buscar_no(arvore, valor);
                if (no == NULL || no->dir == NULL)
                    printf("Sub-arvore direita nao encontrada\n");
                else {
                    printf("Sub-arvore direita: ");
                    mostrar_subarvore(no->dir);
                    printf("\n");
                }
            }
            break;

        case 4:
            printf("Digite o no: ");
            scanf("%d", &valor);
            {
                No *no = buscar_no(arvore, valor);
                if (no == NULL || no->esq == NULL)
                    printf("Sub-arvore esquerda nao encontrada\n");
                else {
                    printf("Sub-arvore esquerda: ");
                    mostrar_subarvore(no->esq);
                    printf("\n");
                }
            }
            break;

        case 5:
            printf("Saindo...\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (opcao != 5);

    return 0;
}
