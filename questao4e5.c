#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
    int altura;
} No;


No* criar_no(int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->altura = 1; 
    return novo;
}


int altura(No* n) {
    return n ? n->altura : 0;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

No* rotacao_direita(No* y) {
    No* x = y->esq;
    No* T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    y->altura = max(altura(y->esq), altura(y->dir)) + 1;
    x->altura = max(altura(x->esq), altura(x->dir)) + 1;

    return x;
}


No* rotacao_esquerda(No* x) {
    No* y = x->dir;
    No* T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    x->altura = max(altura(x->esq), altura(x->dir)) + 1;
    y->altura = max(altura(y->esq), altura(y->dir)) + 1;

    return y;
}


int fator_balanceamento(No* n) {
    return n ? altura(n->esq) - altura(n->dir) : 0;
}


No* inserir_no(No* no, int valor) {
    if (!no)
        return criar_no(valor);

    if (valor < no->valor)
        no->esq = inserir_no(no->esq, valor);
    else if (valor > no->valor)
        no->dir = inserir_no(no->dir, valor);
    else
        return no; // valores duplicados não permitidos

    no->altura = 1 + max(altura(no->esq), altura(no->dir));
    int fb = fator_balanceamento(no);

    // Rotação LL
    if (fb > 1 && valor < no->esq->valor)
        return rotacao_direita(no);

    // Rotação RR
    if (fb < -1 && valor > no->dir->valor)
        return rotacao_esquerda(no);

    // Rotação LR
    if (fb > 1 && valor > no->esq->valor) {
        no->esq = rotacao_esquerda(no->esq);
        return rotacao_direita(no);
    }

    // Rotação RL
    if (fb < -1 && valor < no->dir->valor) {
        no->dir = rotacao_direita(no->dir);
        return rotacao_esquerda(no);
    }

    return no;
}


No* no_minimo(No* no) {
    No* atual = no;
    while (atual->esq != NULL)
        atual = atual->esq;
    return atual;
}


No* remover_no(No* raiz, int valor) {
    if (!raiz)
        return raiz;

    if (valor < raiz->valor)
        raiz->esq = remover_no(raiz->esq, valor);
    else if (valor > raiz->valor)
        raiz->dir = remover_no(raiz->dir, valor);
    else {
        if (!raiz->esq || !raiz->dir) {
            No* temp = raiz->esq ? raiz->esq : raiz->dir;
            if (!temp) {
                temp = raiz;
                raiz = NULL;
            } else
                *raiz = *temp;
            free(temp);
        } else {
            No* temp = no_minimo(raiz->dir);
            raiz->valor = temp->valor;
            raiz->dir = remover_no(raiz->dir, temp->valor);
        }
    }

    if (!raiz)
        return raiz;

    raiz->altura = 1 + max(altura(raiz->esq), altura(raiz->dir));
    int fb = fator_balanceamento(raiz);

 
    if (fb > 1 && fator_balanceamento(raiz->esq) >= 0)
        return rotacao_direita(raiz);

 
    if (fb > 1 && fator_balanceamento(raiz->esq) < 0) {
        raiz->esq = rotacao_esquerda(raiz->esq);
        return rotacao_direita(raiz);
    }

 
    if (fb < -1 && fator_balanceamento(raiz->dir) <= 0)
        return rotacao_esquerda(raiz);

   
    if (fb < -1 && fator_balanceamento(raiz->dir) > 0) {
        raiz->dir = rotacao_direita(raiz->dir);
        return rotacao_esquerda(raiz);
    }

    return raiz;
}


void mostrar_todos(No* no) {
    if (!no) return;
    mostrar_todos(no->esq);
    printf("%d ", no->valor);
    mostrar_todos(no->dir);
}

void mostrar_subarvore(No* no) {
    if (!no) return;
    printf("%d ", no->valor);
    mostrar_subarvore(no->esq);
    mostrar_subarvore(no->dir);
}

No* buscar_no(No* no, int valor) {
    if (!no) return NULL;
    if (valor == no->valor) return no;
    if (valor < no->valor) return buscar_no(no->esq, valor);
    return buscar_no(no->dir, valor);
}

int main() {
    No* arvore = NULL;
    int opcao, valor;

    do {
        printf("\nMENU\n");
        printf("1 - Inserir numero\n");
        printf("2 - Mostrar todos\n");
        printf("3 - Mostrar sub-arvore direita de um no\n");
        printf("4 - Mostrar sub-arvore esquerda de um no\n");
        printf("5 - Remover numero\n");
        printf("6 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            printf("Digite o numero: ");
            scanf("%d", &valor);
            arvore = inserir_no(arvore, valor);
            break;

        case 2:
            printf("Todos os nos (em ordem): ");
            mostrar_todos(arvore);
            printf("\n");
            break;

        case 3:
            printf("Digite o no: ");
            scanf("%d", &valor);
            {
                No* no = buscar_no(arvore, valor);
                if (!no || !no->dir)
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
                No* no = buscar_no(arvore, valor);
                if (!no || !no->esq)
                    printf("Sub-arvore esquerda nao encontrada\n");
                else {
                    printf("Sub-arvore esquerda: ");
                    mostrar_subarvore(no->esq);
                    printf("\n");
                }
            }
            break;

        case 5:
            printf("Digite o numero a remover: ");
            scanf("%d", &valor);
            arvore = remover_no(arvore, valor);
            break;

        case 6:
            printf("Saindo...\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (opcao != 6);

    return 0;
}
