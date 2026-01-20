#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REGISTROS_MFT 10
#define TOTAL_CLUSTERS 64
#define TAMANHO_CLUSTER 1024 // 1KB simbólico

// Estrutura Simbólica de um Registro da MFT (Master File Table)
typedef struct {
    int id;
    char nome[50];
    int tamanho; // em bytes
    int clusters_ocupados[TOTAL_CLUSTERS];
    int total_clusters;
    int ativo; // 1 = existe, 0 = deletado
} MFT_Entry;

// Simulação do Disco e Gerenciamento de Espaço
MFT_Entry mft[MAX_REGISTROS_MFT];
int bitmap_disco[TOTAL_CLUSTERS]; // 0 = livre, 1 = ocupado

// Inicializa o sistema de arquivos simbólico
void formatar_sistema() {
    for (int i = 0; i < MAX_REGISTROS_MFT; i++) {
        mft[i].ativo = 0;
        mft[i].id = i;
    }
    for (int j = 0; j < TOTAL_CLUSTERS; j++) {
        bitmap_disco[j] = 0;
    }
    printf("Sistema NTFS formatado com MFT e %d clusters.\n", TOTAL_CLUSTERS);
}

// Operação: Criar Arquivo (Escrita Simbólica)
void criar_arquivo(char* nome, int tamanho_bytes) {
    int index_mft = -1;
    for (int i = 0; i < MAX_REGISTROS_MFT; i++) {
        if (!mft[i].ativo) {
            index_mft = i;
            break;
        }
    }

    if (index_mft == -1) {
        printf("Erro: MFT cheia!\n");
        return;
    }

    int clusters_necessarios = (tamanho_bytes + TAMANHO_CLUSTER - 1) / TAMANHO_CLUSTER;
    int alocados = 0;

    mft[index_mft].ativo = 1;
    strcpy(mft[index_mft].nome, nome);
    mft[index_mft].tamanho = tamanho_bytes;
    mft[index_mft].total_clusters = clusters_necessarios;

    // Gerenciamento de Espaço em Disco (Alocação de Clusters)
    for (int j = 0; j < TOTAL_CLUSTERS && alocados < clusters_necessarios; j++) {
        if (bitmap_disco[j] == 0) {
            bitmap_disco[j] = 1;
            mft[index_mft].clusters_ocupados[alocados] = j;
            alocados++;
        }
    }

    printf("Arquivo '%s' criado com sucesso usando %d clusters.\n", nome, alocados);
}

// Operação: Listar Arquivos (Leitura da MFT)
void listar_arquivos() {
    printf("\n--- Conteúdo da MFT (Tabela de Arquivos Master) ---\n");
    for (int i = 0; i < MAX_REGISTROS_MFT; i++) {
        if (mft[i].ativo) {
            printf("ID: %d | Nome: %-15s | Tamanho: %d bytes | Clusters: ", mft[i].id, mft[i].nome, mft[i].tamanho);
            for (int j = 0; j < mft[i].total_clusters; j++) {
                printf("%d ", mft[i].clusters_ocupados[j]);
            }
            printf("\n");
        }
    }
}

// Operação: Excluir Arquivo
void excluir_arquivo(char* nome) {
    for (int i = 0; i < MAX_REGISTROS_MFT; i++) {
        if (mft[i].ativo && strcmp(mft[i].nome, nome) == 0) {
            // Liberar clusters no bitmap
            for (int j = 0; j < mft[i].total_clusters; j++) {
                int cluster = mft[i].clusters_ocupados[j];
                bitmap_disco[cluster] = 0;
            }
            mft[i].ativo = 0;
            printf("Arquivo '%s' excluído e clusters liberados.\n", nome);
            return;
        }
    }
    printf("Arquivo '%s' não encontrado.\n", nome);
}

int main() {
    int opcao;
    char nome_aux[50];
    int tam_aux;

    formatar_sistema();

    do {
        printf("\n1. Criar Arquivo\n2. Listar MFT\n3. Excluir Arquivo\n4. Sair\nEscolha: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                printf("Nome: "); scanf("%s", nome_aux);
                printf("Tamanho (bytes): "); scanf("%d", &tam_aux);
                criar_arquivo(nome_aux, tam_aux);
                break;
            case 2:
                listar_arquivos();
                break;
            case 3:
                printf("Nome para excluir: "); scanf("%s", nome_aux);
                excluir_arquivo(nome_aux);
                break;
        }
    } while (opcao != 4);

    return 0;
}
