#include "tad_fila.h"
#include <stdio.h>
#include <stdlib.h>

Fila* fila_criar() {
    Fila* f = (Fila*) malloc(sizeof(Fila));
    if (f != NULL) {
        f->inicio = NULL;
        f->fim = NULL;
        f->qtde = 0;
    }
    return f;
}

void fila_destruir(Fila* f) {
    if (f == NULL) return;
    No* atual = f->inicio;
    while (atual != NULL) {
        No* temp = atual;
        atual = atual->prox;
        free(temp);
    }
    free(f);
}

bool fila_inserir(Fila* f, Item elemento) {
    if (f == NULL) return false;
    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return false;
    novo->dado = elemento;
    novo->prox = NULL;
    if (f->fim == NULL) {
        f->inicio = novo;
    } else {
        f->fim->prox = novo;
    }
    f->fim = novo;
    f->qtde++;
    return true;
}

bool fila_remover(Fila* f, Item* saida) {
    if (f == NULL || f->inicio == NULL) return false;
    No* temp = f->inicio;
    if (saida != NULL) *saida = temp->dado;
    f->inicio = temp->prox;
    if (f->inicio == NULL) f->fim = NULL;
    free(temp);
    f->qtde--;
    return true;
}

bool fila_ver_proximo(Fila* f, Item* saida) {
    if (f == NULL || f->inicio == NULL) return false;
    if (saida != NULL) *saida = f->inicio->dado;
    return true;
}

bool fila_vazia(Fila* f) {
    return (f == NULL || f->qtde == 0);
}

int fila_tamanho(Fila* f) {
    if (f == NULL) return 0;
    return f->qtde;
}

void fila_mostrar(Fila* f) {
    if (fila_vazia(f)) {
        printf("A fila esta vazia.\n");
        return;
    }
    printf("Conteudo da Fila (ID - Tempo de Processamento):\n");
    No* atual = f->inicio;
    while (atual != NULL) {
        printf(" - Ficha ID: %d, Tempo: %d seg\n", atual->dado.id, atual->dado.tempo_processamento);
        atual = atual->prox;
    }
    printf("\n");
}

bool fila_salvar(Fila* f, const char* nome_arquivo) {
    if (f == NULL) return false;
    FILE* arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL) {
        perror("Erro ao abrir arquivo para salvar fila");
        return false;
    }
    // grava a quantidade de itens
     if (fwrite(&(f->qtde), sizeof(int), 1, arquivo) != 1) {
        perror("Erro ao escrever quantidade de itens da fila");
        fclose(arquivo);
        return false;
    }
    //grava cada item da fila
    No* atual = f->inicio;
    while (atual != NULL) {
        if (fwrite(&(atual->dado), sizeof(Item), 1, arquivo) != 1) {
            perror("Erro ao escrever item da fila");
            fclose(arquivo);
            return false;
        }
        atual = atual->prox;
    }

    fclose(arquivo); 
    return true;
}

Fila* fila_carregar(const char* nome_arquivo) {
    FILE* arquivo = fopen(nome_arquivo, "rb");
    if (arquivo == NULL) {
        return fila_criar();
    }

    Fila* f = fila_criar();
    if (f == NULL) {
        fclose(arquivo);
        return NULL; 
    }

    int qtde_itens;
    // lê a quantidade de itens que foi salva
    if (fread(&qtde_itens, sizeof(int), 1, arquivo) != 1) {
        if (!feof(arquivo)) { 
             perror("Erro ao ler quantidade de itens da fila");
        }
        fclose(arquivo);
        return f;
    }
    
    Item temp_item;
    // lê cada item do arquivo e insere na fila
    for (int i = 0; i < qtde_itens; ++i) {
        if (fread(&temp_item, sizeof(Item), 1, arquivo) != 1) {
            perror("Erro ao ler item da fila do arquivo");
            fila_destruir(f); 
            fclose(arquivo);
            return NULL; 
        }
        if (!fila_inserir(f, temp_item)) {
             fprintf(stderr, "Erro ao inserir item na fila durante carregamento do arquivo\n");
             fila_destruir(f);
             fclose(arquivo);
             return NULL; 
        }
    }

    fclose(arquivo); 
    return f; 
}