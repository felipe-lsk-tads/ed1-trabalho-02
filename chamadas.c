/*
 * chamadas.c
 * Implementação das funções de gerenciamento de fila de chamadas com prioridade
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chamadas.h"

static int contador_id = 1;

/*
 * Função: criar_fila
 * Autor: Felipe Laskos
 * Descrição: Cria e inicializa uma nova fila de chamadas vazia
 * Retorno: Ponteiro para a fila criada
 */
FilaChamadas* criar_fila() {
    FilaChamadas* fila = (FilaChamadas*)malloc(sizeof(FilaChamadas));
    if (fila == NULL) {
        printf("Erro ao alocar memória para a fila!\n");
        exit(1);
    }
    fila->inicio = NULL;
    fila->tamanho = 0;
    return fila;
}

/*
 * Função: destruir_fila
 * Autor: João Zanini
 * Descrição: Libera toda a memória alocada pela fila de chamadas
 * Parâmetros: fila - ponteiro para a fila a ser destruída
 */
void destruir_fila(FilaChamadas* fila) {
    if (fila == NULL) return;

    NoChamada* atual = fila->inicio;
    while (atual != NULL) {
        NoChamada* proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    free(fila);
}

/*
 * Função: fila_vazia
 * Autor: Carlos Vital
 * Descrição: Verifica se a fila está vazia
 * Parâmetros: fila - ponteiro para a fila
 * Retorno: 1 se vazia, 0 caso contrário
 */
int fila_vazia(FilaChamadas* fila) {
    return (fila == NULL || fila->inicio == NULL);
}

/*
 * Função: inserir_chamada
 * Autor: Felipe Laskos
 * Descrição: Insere uma chamada na fila respeitando a ordem de prioridade.
 *            Chamadas com prioridade ALTA (1) são inseridas primeiro,
 *            seguidas por MEDIA (2) e BAIXA (3). Dentro da mesma prioridade,
 *            mantém a ordem de chegada (FIFO).
 * Parâmetros: fila - ponteiro para a fila
 *             chamada - estrutura da chamada a ser inserida
 */
void inserir_chamada(FilaChamadas* fila, Chamada chamada) {
    if (fila == NULL) return;

    NoChamada* novo = (NoChamada*)malloc(sizeof(NoChamada));
    if (novo == NULL) {
        printf("Erro ao alocar memória para nova chamada!\n");
        return;
    }

    novo->chamada = chamada;
    novo->proximo = NULL;

    // Fila vazia ou nova chamada tem maior prioridade que a primeira
    if (fila->inicio == NULL || chamada.prioridade < fila->inicio->chamada.prioridade) {
        novo->proximo = fila->inicio;
        fila->inicio = novo;
    } else {
        // Procura posição correta baseada na prioridade
        NoChamada* atual = fila->inicio;
        while (atual->proximo != NULL &&
               atual->proximo->chamada.prioridade <= chamada.prioridade) {
            atual = atual->proximo;
        }
        novo->proximo = atual->proximo;
        atual->proximo = novo;
    }

    fila->tamanho++;
}

/*
 * Função: remover_chamada
 * Autor: João Zanini
 * Descrição: Remove e retorna a chamada com maior prioridade da fila.
 *            Como a fila está ordenada por prioridade, sempre remove
 *            o primeiro elemento.
 * Parâmetros: fila - ponteiro para a fila
 * Retorno: Estrutura da chamada removida
 */
Chamada remover_chamada(FilaChamadas* fila) {
    Chamada chamada_vazia = {0};

    if (fila_vazia(fila)) {
        printf("Erro: Fila vazia!\n");
        return chamada_vazia;
    }

    NoChamada* removido = fila->inicio;
    Chamada chamada = removido->chamada;

    fila->inicio = removido->proximo;
    free(removido);
    fila->tamanho--;

    return chamada;
}

/*
 * Função: exibir_fila
 * Autor: João Manoel
 * Descrição: Exibe todas as chamadas na fila de espera, organizadas por prioridade
 * Parâmetros: fila - ponteiro para a fila
 */
void exibir_fila(FilaChamadas* fila) {
    if (fila_vazia(fila)) {
        printf("\n=== FILA DE ESPERA VAZIA ===\n\n");
        return;
    }

    printf("\n=== FILA DE ESPERA (Total: %d chamadas) ===\n\n", fila->tamanho);

    NoChamada* atual = fila->inicio;
    int posicao = 1;

    while (atual != NULL) {
        Chamada c = atual->chamada;
        printf("Posição %d:\n", posicao);
        printf("  ID: %d\n", c.id);
        printf("  Cliente: %s\n", c.nome_cliente);
        printf("  Motivo: %s\n", c.motivo);
        printf("  Prioridade: %s\n", obter_nome_prioridade(c.prioridade));

        // Exibe horário de chegada
        char buffer[80];
        struct tm* timeinfo = localtime(&c.horario_chegada);
        strftime(buffer, 80, "%d/%m/%Y %H:%M:%S", timeinfo);
        printf("  Horário de chegada: %s\n", buffer);
        printf("\n");

        atual = atual->proximo;
        posicao++;
    }
}

/*
 * Função: obter_tamanho_fila
 * Autor: Cayo Vinícius
 * Descrição: Retorna o número de chamadas na fila
 * Parâmetros: fila - ponteiro para a fila
 * Retorno: Quantidade de chamadas na fila
 */
int obter_tamanho_fila(FilaChamadas* fila) {
    if (fila == NULL) return 0;
    return fila->tamanho;
}

/*
 * Função: criar_nova_chamada
 * Autor: Felipe Laskos
 * Descrição: Cria e inicializa uma nova estrutura de chamada com os dados fornecidos
 * Parâmetros: nome - nome do cliente
 *             motivo - motivo da chamada
 *             prioridade - nível de prioridade da chamada
 * Retorno: Estrutura Chamada preenchida
 */
Chamada criar_nova_chamada(char* nome, char* motivo, Prioridade prioridade) {
    Chamada chamada;

    strncpy(chamada.nome_cliente, nome, 99);
    chamada.nome_cliente[99] = '\0';

    strncpy(chamada.motivo, motivo, 199);
    chamada.motivo[199] = '\0';

    chamada.prioridade = prioridade;
    chamada.horario_chegada = time(NULL);
    chamada.id = contador_id++;

    return chamada;
}

/*
 * Função: obter_nome_prioridade
 * Autor: Carlos Vital
 * Descrição: Converte um valor de prioridade para string descritiva
 * Parâmetros: p - valor da prioridade
 * Retorno: String com o nome da prioridade
 */
const char* obter_nome_prioridade(Prioridade p) {
    switch(p) {
        case ALTA: return "ALTA";
        case MEDIA: return "MÉDIA";
        case BAIXA: return "BAIXA";
        default: return "DESCONHECIDA";
    }
}
