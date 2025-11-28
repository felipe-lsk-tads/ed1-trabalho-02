/*
 * historico.c
 * Implementação das funções de gerenciamento da pilha de histórico de atendimentos
 */

#include <stdio.h>
#include <stdlib.h>
#include "historico.h"

/*
 * Função: criar_pilha_historico
 * Autor: João Zanini
 * Descrição: Cria e inicializa uma nova pilha de histórico vazia
 * Retorno: Ponteiro para a pilha criada
 */
PilhaHistorico* criar_pilha_historico() {
    PilhaHistorico* pilha = (PilhaHistorico*)malloc(sizeof(PilhaHistorico));
    if (pilha == NULL) {
        printf("Erro ao alocar memória para a pilha de histórico!\n");
        exit(1);
    }
    pilha->topo = NULL;
    pilha->tamanho = 0;
    return pilha;
}

/*
 * Função: destruir_pilha_historico
 * Autor: Cayo Vinícius
 * Descrição: Libera toda a memória alocada pela pilha de histórico
 * Parâmetros: pilha - ponteiro para a pilha a ser destruída
 */
void destruir_pilha_historico(PilhaHistorico* pilha) {
    if (pilha == NULL) return;

    NoHistorico* atual = pilha->topo;
    while (atual != NULL) {
        NoHistorico* proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    free(pilha);
}

/*
 * Função: pilha_vazia
 * Autor: João Manoel
 * Descrição: Verifica se a pilha de histórico está vazia
 * Parâmetros: pilha - ponteiro para a pilha
 * Retorno: 1 se vazia, 0 caso contrário
 */
int pilha_vazia(PilhaHistorico* pilha) {
    return (pilha == NULL || pilha->topo == NULL);
}

/*
 * Função: empilhar_atendimento
 * Autor: João Zanini
 * Descrição: Adiciona um novo atendimento no topo da pilha de histórico.
 *            A pilha segue o princípio LIFO (Last In, First Out),
 *            onde o último atendimento registrado fica no topo.
 * Parâmetros: pilha - ponteiro para a pilha
 *             atendimento - estrutura do atendimento a ser empilhado
 */
void empilhar_atendimento(PilhaHistorico* pilha, Atendimento atendimento) {
    if (pilha == NULL) return;

    NoHistorico* novo = (NoHistorico*)malloc(sizeof(NoHistorico));
    if (novo == NULL) {
        printf("Erro ao alocar memória para novo atendimento no histórico!\n");
        return;
    }

    novo->atendimento = atendimento;
    novo->proximo = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
}

/*
 * Função: desempilhar_atendimento
 * Autor: Carlos Vital
 * Descrição: Remove e retorna o atendimento do topo da pilha
 * Parâmetros: pilha - ponteiro para a pilha
 * Retorno: Estrutura do atendimento removido
 */
Atendimento desempilhar_atendimento(PilhaHistorico* pilha) {
    Atendimento atendimento_vazio = {0};

    if (pilha_vazia(pilha)) {
        printf("Erro: Pilha de histórico vazia!\n");
        return atendimento_vazio;
    }

    NoHistorico* removido = pilha->topo;
    Atendimento atendimento = removido->atendimento;

    pilha->topo = removido->proximo;
    free(removido);
    pilha->tamanho--;

    return atendimento;
}

/*
 * Função: listar_historico
 * Autor: Felipe Laskos
 * Descrição: Lista todos os atendimentos do histórico, do mais recente
 *            ao mais antigo (do topo para a base da pilha).
 *            Exibe informações detalhadas de cada atendimento.
 * Parâmetros: pilha - ponteiro para a pilha
 */
void listar_historico(PilhaHistorico* pilha) {
    if (pilha_vazia(pilha)) {
        printf("\n=== HISTÓRICO VAZIO ===\n\n");
        return;
    }

    printf("\n=== HISTÓRICO DE ATENDIMENTOS (Total: %d) ===\n\n", pilha->tamanho);

    NoHistorico* atual = pilha->topo;
    int posicao = 1;

    while (atual != NULL) {
        Atendimento atend = atual->atendimento;
        Chamada c = atend.chamada;

        printf("Atendimento %d:\n", posicao);
        printf("  ID da Chamada: %d\n", c.id);
        printf("  Cliente: %s\n", c.nome_cliente);
        printf("  Motivo: %s\n", c.motivo);
        printf("  Prioridade: %s\n", obter_nome_prioridade(c.prioridade));

        // Horário de chegada
        char buffer_chegada[80];
        struct tm* timeinfo_chegada = localtime(&c.horario_chegada);
        strftime(buffer_chegada, 80, "%d/%m/%Y %H:%M:%S", timeinfo_chegada);
        printf("  Horário de chegada: %s\n", buffer_chegada);

        // Horário de atendimento
        char buffer_atendimento[80];
        struct tm* timeinfo_atendimento = localtime(&atend.horario_atendimento);
        strftime(buffer_atendimento, 80, "%d/%m/%Y %H:%M:%S", timeinfo_atendimento);
        printf("  Horário de atendimento: %s\n", buffer_atendimento);

        // Tempo de espera
        int minutos = atend.tempo_espera_segundos / 60;
        int segundos = atend.tempo_espera_segundos % 60;
        printf("  Tempo de espera: %d min %d seg\n", minutos, segundos);
        printf("\n");

        atual = atual->proximo;
        posicao++;
    }
}

/*
 * Função: obter_tamanho_historico
 * Autor: João Manoel
 * Descrição: Retorna o número de atendimentos no histórico
 * Parâmetros: pilha - ponteiro para a pilha
 * Retorno: Quantidade de atendimentos no histórico
 */
int obter_tamanho_historico(PilhaHistorico* pilha) {
    if (pilha == NULL) return 0;
    return pilha->tamanho;
}

/*
 * Função: criar_atendimento
 * Autor: Felipe Laskos
 * Descrição: Cria e inicializa uma estrutura de atendimento baseada em uma chamada.
 *            Calcula automaticamente o tempo de espera entre a chegada e o atendimento.
 * Parâmetros: chamada - estrutura da chamada atendida
 *             horario_atendimento - horário em que a chamada foi atendida
 * Retorno: Estrutura Atendimento preenchida
 */
Atendimento criar_atendimento(Chamada chamada, time_t horario_atendimento) {
    Atendimento atendimento;
    atendimento.chamada = chamada;
    atendimento.horario_atendimento = horario_atendimento;
    atendimento.tempo_espera_segundos = (int)difftime(horario_atendimento, chamada.horario_chegada);

    return atendimento;
}
