#include <stdio.h>
#include <unistd.h>
#include "tad_configs.h"
#include "tad_fila.h"
#include "tad_bst.h"

#define FILA_DATA_FILE "dados_fila.dat"
#define FILA_PRIORIDADE_DATA_FILE "dados_fila_prioridade.dat"

void ver_proximo(Fila* fila_normal, BST* bst_prioridade) {
    Item proximo_prioridade, proximo_comum;

    if (bst_ver_proximo(bst_prioridade, &proximo_prioridade)) {
        printf("Próximo com prioridade: %02d\n", proximo_prioridade.id);
    } else {
        printf("Próximo com prioridade: Fila vazia.\n"); 
    }

    if (fila_ver_proximo(fila_normal, &proximo_comum)) {
        printf("Próximo sem prioridade: %02d\n", proximo_comum.id);
    } else {
        printf("Próximo sem prioridade: Fila vazia.\n"); 
    }
}

void simular(Item ficha_atual) {
    printf("TV: Chamando ficha ID: %d (tempo estimado: %d segundos).\n", ficha_atual.id, ficha_atual.tempo_processamento);
    sleep(ficha_atual.tempo_processamento); // simula o tempo de atendimento 
    printf("TV: Ficha ID: %d finalizada.\n", ficha_atual.id);
}

int main() {
    TadConfigs *tad_configs;
    Fila *fila_normal = NULL;
    BST *bst_prioridade;

    // Criar TAD e abrir arquivo
    tad_configs = configs_inicializar();
    if (!tad_configs) {
      printf("Erro ao criar TAD_CONFIG\n");
      return 1;
    }
    printf("Arquivo config acessado!");

    // Carregar configurações
    configs_mostrar(tad_configs);

    while(tad_configs->configs.status != TERMINAR) {
        if(tad_configs->configs.status == SIMULAR) {

            fila_normal = fila_carregar(FILA_DATA_FILE);
            bst_prioridade = bst_carregar(FILA_PRIORIDADE_DATA_FILE);

            Item ficha_atual;
            bool atendeu = false;

            if (!bst_vazia(bst_prioridade)) {
                if (bst_remover_proximo(bst_prioridade, &ficha_atual)) {
                    printf("Chamando da fila de PRIORIDADE.\n");
                    bst_salvar(bst_prioridade, FILA_PRIORIDADE_DATA_FILE);
                    simular(ficha_atual);
                    ver_proximo(fila_normal, bst_prioridade);
                    atendeu = true;
                }
            } 
        
            else if (!fila_vazia(fila_normal)) {
                 if (fila_remover(fila_normal, &ficha_atual)) {
                    printf("Chamando da fila COMUM.\n");
                    fila_salvar(fila_normal, FILA_DATA_FILE);
                    simular(ficha_atual);
                    ver_proximo(fila_normal, bst_prioridade);
                    atendeu = true;
                }
            }

            if (!atendeu) {
                printf("TV: Nenhuma ficha aguardando atendimento.\n");
            }

            // libera memória
            bst_destruir(bst_prioridade);
            fila_destruir(fila_normal);

        } else {
            printf("Aguardando...\n");
        }
        sleep(1);
        configs_ler(tad_configs);
    }

    printf("Simulador terminado.\n");

    return 0;
}
