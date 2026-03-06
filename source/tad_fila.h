#ifndef TAD_FILA_H
#define TAD_FILA_H

#include <stdbool.h>
#include <stdlib.h> 
#include "tad_configs.h"


// Estrutura do nó da fila
typedef struct No {
    Item dado;
    struct No* prox;
} No;

// Estrutura da fila
typedef struct Fila{
    No* inicio;
    No* fim;
    int qtde;
} Fila;

// Funções da Fila
Fila* fila_criar();
void fila_destruir(Fila* f);
bool fila_inserir(Fila* f, Item elemento);
bool fila_remover(Fila* f, Item* saida);
bool fila_ver_proximo(Fila* f, Item* saida); 
bool fila_vazia(Fila* f);
int fila_tamanho(Fila* f);
void fila_mostrar(Fila* f);
void ficha_criar();

// Funções para o arquivo
bool fila_salvar(Fila* f, const char* nome_arquivo);
Fila* fila_carregar(const char* nome_arquivo);


#endif