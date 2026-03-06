#ifndef TAD_BST_H
#define TAD_BST_H

#include "tad_fila.h"

// Estrutura do nó da BST
typedef struct TreeNode {
    int prioridade;          
    Fila* pacientes;
    struct TreeNode* esquerda;
    struct TreeNode* direita;
} TreeNode;

// Estrutura da BST
typedef struct {
    TreeNode* raiz;
} BST;

// Funções do TAD BST
BST* bst_criar();
void bst_destruir(BST* bst);
bool bst_inserir(BST* bst, Item paciente);
bool bst_remover_proximo(BST* bst, Item* saida);
bool bst_ver_proximo(BST* bst, Item* saida);
bool bst_vazia(BST* bst);
void bst_mostrar(BST* bst);

bool bst_salvar(BST* bst, const char* nome_arquivo);
BST* bst_carregar(const char* nome_arquivo);


#endif