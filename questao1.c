#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    int valor;
    struct No *esq;
    struct No *dir; 
}No;

No *criar_arvore(){
    return NULL;
}

No *criar_no(int valor){
    No *novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No *inserir_No(No *atual, int valor){

    if(atual == NULL)return criar_no(valor);
    
    if(valor < atual->valor){
        atual->esq = inserir_No(atual->esq, valor);
    }else{
        atual->dir = inserir_No(atual->dir, valor);
    }
    return atual;
}

void imprimir(No *atual, int nivel){
    if(atual != NULL){
        imprimir(atual->dir, nivel+1);
        int i;
        for(i = 0; i <= nivel; i++)printf("\n");
        printf("%d", atual->valor);
        imprimir(atual->esq, nivel+1);
    }
}

int buscar(No *atual, int valor){

    if(atual == NULL)return 0;
    if(valor == atual->valor)return 1;
    if(valor < atual->valor)return buscar(atual->esq, valor);
    return buscar(atual->dir, valor);
}

No *encontrar_menor_no(No *atual){
    while(atual->esq != NULL) atual = atual->esq;
    return atual;
}

No *remover_no(No *atual, int valor){
    if(atual == NULL)return NULL;
    if(valor < atual->valor)atual->esq = remover_no(atual->esq, valor);
    else if(valor > atual->valor)atual->dir = remover_no(atual->dir, valor);
    else{
       
        if(atual->esq == NULL && atual->dir == NULL){
            free(atual);
            return NULL;
        }else if(atual->esq == NULL){
            No *aux = atual->dir;
            free(atual);
            return aux;
        }else if(atual->dir == NULL){
            No *aux = atual->esq;
            free(atual);
            return aux;
        }else {
            No *aux = encontrar_menor_no(atual->dir);
            atual->valor = aux->valor;
            atual->dir = remover_no(atual->dir, aux->valor);
        }
    }
    return atual;
}

int encontrar_maior(No* atual){
  if(atual == NULL){
    printf("Arvore esta Vazia\n");
    return -1;
  }
  while(atual->dir != NULL){
    atual = atual->dir;
  }
  return atual->valor;
}

int encontrar_menor(No* atual){
    if(atual == NULL){
        printf("Arvore esta Vazia\n");
        return -1;
    }
    while(atual->esq != NULL){
        atual = atual->esq;
    }
    return atual->valor;
}



int main(){
    No *arvore = criar_arvore();
    int valor,opcao;
   do{
        printf("\nMENU\n");
        printf("1 - Inserir numero\n");
        printf("2 - Mostrar todos os numeros\n");
        printf("3 - Mostrar o maior numero\n");
        printf("4 - Mostrar o menor numero\n");
        printf("5 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:
                printf("Digite o numero: ");
                scanf("%d", &valor);
                arvore = inserir_No(arvore, valor);
                break;

            case 2:
                printf("Arvore:\n");
                imprimir(arvore, 0);
                break;

            case 3:
                valor = encontrar_maior(arvore);
                if(valor != -1)
                    printf("Maior numero: %d\n", valor);
                break;

            case 4:
                valor = encontrar_menor(arvore);
                if(valor != -1)
                    printf("Menor numero: %d\n", valor);
                break;

            case 5:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    }while(opcao != 5);

  return 0;
}