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


No *inserir_No(No *atual, int valor) {
    if (atual == NULL)
        return criar_no(valor);

    if (valor < atual->valor)
        atual->esq = inserir_No(atual->esq, valor);
    else
        atual->dir = inserir_No(atual->dir, valor);

    return atual;
}



void mostrar_folhas(No *atual) {
    if (atual == NULL)
        return;

    if (atual->esq == NULL && atual->dir == NULL) {
        printf("%d ", atual->valor);
    }

    mostrar_folhas(atual->esq);
    mostrar_folhas(atual->dir);
}


int mostrar_ancestrais(No *atual, int valor) {
    if (atual == NULL)
        return 0;

    if (atual->valor == valor)
        return 1;

    if (mostrar_ancestrais(atual->esq, valor) ||
        mostrar_ancestrais(atual->dir, valor)) {
        printf("%d ", atual->valor);
        return 1;
    }

    return 0;
}


No *buscar_no(No *atual, int valor) {
    if (atual == NULL)
        return NULL;

    if (valor == atual->valor)
        return atual;

    if (valor < atual->valor)
        return buscar_no(atual->esq, valor);

    return buscar_no(atual->dir, valor);
}

void mostrar_descendentes(No *atual) {
    if (atual == NULL)
        return;

    if (atual->esq != NULL) {
        printf("%d ", atual->esq->valor);
        mostrar_descendentes(atual->esq);
    }

    if (atual->dir != NULL) {
        printf("%d ", atual->dir->valor);
        mostrar_descendentes(atual->dir);
    }
}


No *buscar_pai(No *atual, int valor) {
    if (atual == NULL)
        return NULL;

    if ((atual->esq && atual->esq->valor == valor) ||
        (atual->dir && atual->dir->valor == valor))
        return atual;

    if (valor < atual->valor)
        return buscar_pai(atual->esq, valor);

    return buscar_pai(atual->dir, valor);
}


int main() {
    No *arvore = criar_arvore();
    int opcao, valor;

    do {
        printf("\nMENU\n");
        printf("1 - Inserir numero\n");
        printf("2 - Mostrar os nos folha\n");
        printf("3 - Mostrar os nos ancestrais de um no\n");
        printf("4 - Mostrar os nos descendentes de um no\n");
        printf("5 - Mostrar o no pai e os nos filhos de um no\n");
        printf("6 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

        case 1:
            printf("Digite o numero: ");
            scanf("%d", &valor);
            arvore = inserir_No(arvore, valor);
            break;

        case 2:
            printf("Nos folha: ");
            mostrar_folhas(arvore);
            printf("\n");
            break;

        case 3:
            printf("Digite o no: ");
            scanf("%d", &valor);
            printf("Ancestrais: ");
            if (!mostrar_ancestrais(arvore, valor))
                printf("No nao encontrado");
            printf("\n");
            break;

        case 4: {
            printf("Digite o no: ");
            scanf("%d", &valor);
            No *no = buscar_no(arvore, valor);
            if (no == NULL) {
                printf("No nao encontrado\n");
            } else {
                printf("Descendentes: ");
                mostrar_descendentes(no);
                printf("\n");
            }
            break;
        }

        case 5: {
            printf("Digite o no: ");
            scanf("%d", &valor);

            No *no = buscar_no(arvore, valor);
            if (no == NULL) {
                printf("No nao encontrado\n");
                break;
            }

            No *pai = buscar_pai(arvore, valor);
            if (pai)
                printf("Pai: %d\n", pai->valor);
            else
                printf("Pai: NULL (raiz)\n");

            printf("Filhos: ");
            if (no->esq)
                printf("%d ", no->esq->valor);
            if (no->dir)
                printf("%d ", no->dir->valor);
            if (!no->esq && !no->dir)
                printf("Nenhum");
            printf("\n");
            break;
        }

        case 6:
            printf("Saindo...\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (opcao != 6);

    return 0;
}
