#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include "tad_configs.h"
#include "tad_fila.h"
#include "tad_bst.h"

#define FILA_DATA_FILE "dados_fila.dat"
#define FILA_PRIORIDADE_DATA_FILE "dados_fila_prioridade.dat"

static int prox_id_ficha = 1;

// vetor de struct com nome e quantidade (para o relatorio)
typedef struct {
    char nome[50];
    int quantidade;
} EspecialidadeContador;

static EspecialidadeContador contadores_globais[] = {
    {"Cardiologia", 0},
    {"Oftalmologia", 0},
    {"Alergia e imunologia", 0},
    {"Dermatologia", 0},
    {"Neurologia", 0},
    {"Pediatria", 0},
    {"Clinico Geral", 0}
};
static const int num_especialidades_globais = sizeof(contadores_globais) / sizeof(contadores_globais[0]);

void inicializar_contador_bst_recursivo(TreeNode* no) {
    if (no == NULL) return;

    Fila* fila_do_no = no->pacientes;
    if (!fila_vazia(fila_do_no)) {
        No* paciente_atual = fila_do_no->inicio;
        while (paciente_atual != NULL) {
            for (int i = 0; i < num_especialidades_globais; i++) {
                if (strcmp(paciente_atual->dado.especialidade, contadores_globais[i].nome) == 0) {
                    contadores_globais[i].quantidade++;
                    break;
                }
            }
            paciente_atual = paciente_atual->prox;
        }
    }
    inicializar_contador_bst_recursivo(no->esquerda);
    inicializar_contador_bst_recursivo(no->direita);
}

void inicializar_contador_fila_comum(Fila* fila) {
    if (fila_vazia(fila)) return;
    No* paciente_atual = fila->inicio;
    while (paciente_atual != NULL) {
        for (int i = 0; i < num_especialidades_globais; i++) {
            if (strcmp(paciente_atual->dado.especialidade, contadores_globais[i].nome) == 0) {
                contadores_globais[i].quantidade++;
                break;
            }
        }
        paciente_atual = paciente_atual->prox;
    }
}

void atualizar_contador_especialidade(const char* especialidade) {
    for (int i = 0; i < num_especialidades_globais; i++) {
        if (strcmp(especialidade, contadores_globais[i].nome) == 0) {
            contadores_globais[i].quantidade++;
            break;
        }
    }
}

void selecionar_especialidade(char* destino) {
    int op_espec;
    printf("Selecione a especialidade:\n");
    printf("1. Cardiologia\n2. Oftalmologia\n3. Alergia e imunologia\n4. Dermatologia\n5. Neurologia\n6. Pediatria\n");
    printf("Opcao: ");
    scanf("%d", &op_espec);
    getchar();

    switch(op_espec) {
        case 1: strcpy(destino, "Cardiologia"); break;
        case 2: strcpy(destino, "Oftalmologia"); break;
        case 3: strcpy(destino, "Alergia e imunologia"); break;
        case 4: strcpy(destino, "Dermatologia"); break;
        case 5: strcpy(destino, "Neurologia"); break;
        case 6: strcpy(destino, "Pediatria"); break;
        default:
            printf("Opcao invalida, definindo como 'Clinico Geral'.\n");
            strcpy(destino, "Clinico Geral");
            break;
    }
}

int menu() {
    printf("1. Aguardar\n2. Simular\n3. Terminar\n4. Ler\n5. Gerar Nova Ficha\n6. Mostrar Fila Atual\n7. Mostrar Relatório de especialidades\n0. Sair\n");
    printf("Informe a opção desejada: ");
    int aux;
    scanf("%d", &aux);
    return aux;
}

int main() {
    TadConfigs *tad_configs;
    Fila *fila_normal;
    BST *bst_prioridade;
    int op;

    srand(time(NULL));

    // Criar TAD e abrir arquivo
    tad_configs = configs_inicializar();
    if (!tad_configs) {
        printf("Erro ao criar TAD_CONFIGS\n");
        return 1;
    }

    // carregar estruturas
    fila_normal = fila_carregar(FILA_DATA_FILE);
    bst_prioridade = bst_carregar(FILA_PRIORIDADE_DATA_FILE);

    //inicializa contador
    inicializar_contador_bst_recursivo(bst_prioridade->raiz);
    inicializar_contador_fila_comum(fila_normal);
    printf("Relatorio de especialidades inicializado com dados existentes.\n");

    if (!fila_normal) {
        printf("Erro ao carregar fila do arquivo, iniciando com fila vazia.\n");
        fila_normal = fila_criar();
        if (!fila_normal) {
            printf("Erro ao criar fila vazia.\n");
            configs_destruir(tad_configs);
            return 1;
        }
    }
    else {
        printf("Fila de fichas carregada do arquivo com %d item(s).\n", fila_tamanho(fila_normal));
        if (fila_tamanho(fila_normal) > 0) {
            No* no_temp = fila_normal->inicio;
            int max_id = 0;
            while (no_temp != NULL) {
                if  (no_temp->dado.id > max_id) {
                    max_id = no_temp->dado.id;
                }
                no_temp = no_temp->prox;
            }
            prox_id_ficha = max_id + 1;
        }
    }



do {
    op = menu();
    switch(op) { // Aguardar
        case 1: {
            configs_atualizar(tad_configs, AGUARDAR, 1);
            break;
        }
        case 2: { // Simular
            configs_atualizar(tad_configs, SIMULAR, 1);
            break;
        }
        case 3: { // Terminar
            configs_atualizar(tad_configs, TERMINAR, 1);
            break;
        }
        case 4: { // Configs
            configs_ler(tad_configs);
            configs_mostrar(tad_configs);
            break;
        }
        case 5: { // Gerar nova ficha
                Item nova_ficha;
                int prioridade;
                
                nova_ficha.id = prox_id_ficha++;
                nova_ficha.tempo_processamento = (rand() % 10) + 1;

                selecionar_especialidade(nova_ficha.especialidade);

                printf("Informe a prioridade (1-Gestante, 2-Idoso, ..., 6-Comum): ");
                scanf("%d", &prioridade);
                nova_ficha.prioridade = prioridade;

                // Carrega a fila atualizada
                bst_prioridade = bst_carregar(FILA_PRIORIDADE_DATA_FILE);
                fila_normal = fila_carregar(FILA_DATA_FILE);

                if (nova_ficha.prioridade == 6) { 
                    if (fila_inserir(fila_normal, nova_ficha)) {
                        printf("Ficha ID %d (%s) adicionada a fila COMUM.\n", nova_ficha.id, nova_ficha.especialidade);
                        fila_salvar(fila_normal, FILA_DATA_FILE);
                        atualizar_contador_especialidade(nova_ficha.especialidade);
                    } else {
                        printf("ERRO: Nao foi possivel adicionar a ficha na fila comum!\n");
                        prox_id_ficha--;
                    }
                } else { 
                    if (bst_inserir(bst_prioridade, nova_ficha)) {
                        printf("Ficha ID %d (%s) adicionada a fila de PRIORIDADE %d.\n", nova_ficha.id, nova_ficha.especialidade, nova_ficha.prioridade);
                        bst_salvar(bst_prioridade, FILA_PRIORIDADE_DATA_FILE);
                        atualizar_contador_especialidade(nova_ficha.especialidade);
                    } else {
                         printf("ERRO: Nao foi possivel adicionar a ficha na fila de prioridade!\n");
                         prox_id_ficha--; 
                    }
                }
                break;
            }
        case 6: { // Mostrar Fila Atual
                bst_prioridade = bst_carregar(FILA_PRIORIDADE_DATA_FILE);
                fila_normal = fila_carregar(FILA_DATA_FILE);

                bst_mostrar(bst_prioridade);

                printf("\n--- Fila Comum ---\n");
                fila_mostrar(fila_normal);
                break;
        }
        case 7: { // Relatório
                printf("\n--- Relatorio de Especialidades ---\n");
                for (int i = 0; i < num_especialidades_globais; i++) {
                    if (contadores_globais[i].quantidade > 0) {
                         printf("- %s: %d\n", contadores_globais[i].nome, contadores_globais[i].quantidade);
                    }
                }
                printf("------------------------------------------------\n\n");
                break;
        }
        case 0: {
            configs_atualizar(tad_configs, AGUARDAR, 1);
            printf("Até a próxima!\n");
            break;
        }
        default: {
            printf("Opção inválida!\n");
        }
        }
    } while (op != 0);

    fila_destruir(fila_normal);

    bst_destruir(bst_prioridade);

    configs_destruir(tad_configs);

  return 0;
}