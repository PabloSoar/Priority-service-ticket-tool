#include "tad_bst.h"
#include <stdio.h>
#include <stdlib.h>

TreeNode* inserir_recursivo(TreeNode* no, Item paciente) {
    if (no == NULL) {
        TreeNode* novo_no = (TreeNode*) malloc(sizeof(TreeNode));
        novo_no->prioridade = paciente.prioridade;
        novo_no->pacientes = fila_criar();
        fila_inserir(novo_no->pacientes, paciente);
        novo_no->esquerda = novo_no->direita = NULL;
        return novo_no;
    }

    if (paciente.prioridade < no->prioridade) {
        no->esquerda = inserir_recursivo(no->esquerda, paciente);
    } else if (paciente.prioridade > no->prioridade) {
        no->direita = inserir_recursivo(no->direita, paciente);
    } else {
        fila_inserir(no->pacientes, paciente);
    }
    return no;
}

// Função recursiva para destruir a árvore
void destruir_recursivo(TreeNode* no) {
    if (no == NULL) return;
    destruir_recursivo(no->esquerda);
    destruir_recursivo(no->direita);
    fila_destruir(no->pacientes);
    free(no);
}

void mostrar_recursivo(TreeNode* no) {
    if (no == NULL) {
        return;
    }

    mostrar_recursivo(no->esquerda);

    printf("\n---------- PRIORIDADE NÍVEL %d ----------\n", no->prioridade);
    fila_mostrar(no->pacientes);

    mostrar_recursivo(no->direita);
}

BST* bst_criar() {
    BST* bst = (BST*) malloc(sizeof(BST));
    if (bst != NULL) {
        bst->raiz = NULL;
    }
    return bst;
}

void bst_destruir(BST* bst) {
    if (bst == NULL) return;
    destruir_recursivo(bst->raiz);
    free(bst);
}

bool bst_inserir(BST* bst, Item paciente) {
    if (bst == NULL) return false;
    bst->raiz = inserir_recursivo(bst->raiz, paciente);
    return true;
}

bool bst_remover_proximo(BST* bst, Item* saida) {
    if (bst == NULL || bst->raiz == NULL) return false;

    TreeNode* pai = NULL;
    TreeNode* atual = bst->raiz;

    while (atual->esquerda != NULL) {
        pai = atual;
        atual = atual->esquerda;
    }

    fila_remover(atual->pacientes, saida);

    if (fila_vazia(atual->pacientes)) {
        if (pai == NULL) { 
            bst->raiz = atual->direita;
        } else {
            pai->esquerda = atual->direita;
        }
        fila_destruir(atual->pacientes);
        free(atual);
    }
    return true;
}

bool bst_ver_proximo(BST* bst, Item* saida) {
    if (bst == NULL || bst->raiz == NULL) return false;

    TreeNode* atual = bst->raiz;

    while (atual->esquerda != NULL) {
        atual = atual->esquerda;
    }

    return fila_ver_proximo(atual->pacientes, saida);
}


bool bst_vazia(BST* bst) {
    return (bst == NULL || bst->raiz == NULL);
}

void bst_mostrar(BST* bst) {
    if (bst_vazia(bst)) {
        printf("A fila prioritária está vazia.\n");
        return;
    }
    
    printf("\n=========================================\n");
    printf("--- Fila Prioritária ---\n");
    
    mostrar_recursivo(bst->raiz);

    printf("\n=========================================\n\n");
}


void coletar_itens_recursivo(TreeNode* no, Fila* fila_temp) {
    if (no == NULL) return;
    
    No* paciente_no = no->pacientes->inicio;
    while(paciente_no != NULL) {
        fila_inserir(fila_temp, paciente_no->dado);
        paciente_no = paciente_no->prox;
    }

    coletar_itens_recursivo(no->esquerda, fila_temp);
    coletar_itens_recursivo(no->direita, fila_temp);
}

bool bst_salvar(BST* bst, const char* nome_arquivo) {
    if (bst == NULL) return false;
    Fila* fila_temp = fila_criar();
    coletar_itens_recursivo(bst->raiz, fila_temp);
    
    bool sucesso = fila_salvar(fila_temp, nome_arquivo);
    
    fila_destruir(fila_temp);
    return sucesso;
}

BST* bst_carregar(const char* nome_arquivo) {
    Fila* fila_temp = fila_carregar(nome_arquivo);
    if (fila_temp == NULL) return bst_criar();

    BST* bst = bst_criar();
    if (bst == NULL) {
        fila_destruir(fila_temp);
        return NULL;
    }

    Item temp_item;
    while(fila_remover(fila_temp, &temp_item)) {
        bst_inserir(bst, temp_item);
    }
    
    fila_destruir(fila_temp);
    return bst;
}