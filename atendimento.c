/*
 * atendimento.c
 * Implementação das funções de atendimento e geração de estatísticas
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "atendimento.h"

/*
 * Função: atender_proxima_chamada
 * Autor: Felipe Laskos
 * Descrição: Atende a próxima chamada da fila (com maior prioridade).
 *            Remove a chamada da fila, cria um registro de atendimento
 *            com o horário atual e adiciona ao histórico (pilha).
 *            Esta função integra a fila de espera e a pilha de histórico.
 * Parâmetros: fila - ponteiro para a fila de chamadas
 *             historico - ponteiro para a pilha de histórico
 */
void atender_proxima_chamada(FilaChamadas* fila, PilhaHistorico* historico) {
    if (fila_vazia(fila)) {
        printf("\nNão há chamadas na fila de espera!\n\n");
        return;
    }

    // Remove a chamada com maior prioridade da fila
    Chamada chamada = remover_chamada(fila);

    // Cria registro de atendimento
    time_t horario_atendimento = time(NULL);
    Atendimento atendimento = criar_atendimento(chamada, horario_atendimento);

    // Adiciona ao histórico
    empilhar_atendimento(historico, atendimento);

    // Exibe informações do atendimento
    printf("\n=== CHAMADA ATENDIDA ===\n");
    printf("ID: %d\n", chamada.id);
    printf("Cliente: %s\n", chamada.nome_cliente);
    printf("Motivo: %s\n", chamada.motivo);
    printf("Prioridade: %s\n", obter_nome_prioridade(chamada.prioridade));

    int minutos = atendimento.tempo_espera_segundos / 60;
    int segundos = atendimento.tempo_espera_segundos % 60;
    printf("Tempo de espera: %d min %d seg\n", minutos, segundos);
    printf("\n");
}

/*
 * Função: calcular_estatisticas
 * Autor: João Zanini
 * Descrição: Percorre toda a pilha de histórico e calcula estatísticas
 *            detalhadas sobre os atendimentos realizados. Conta o número
 *            de atendimentos por prioridade e acumula os tempos de espera.
 *            Usa uma pilha auxiliar para preservar a pilha original.
 * Parâmetros: historico - ponteiro para a pilha de histórico
 * Retorno: Estrutura com as estatísticas calculadas
 */
Estatisticas calcular_estatisticas(PilhaHistorico* historico) {
    Estatisticas stats = {0, 0, 0, 0, 0, 0, 0};

    if (pilha_vazia(historico)) {
        return stats;
    }

    // Criar pilha auxiliar para não destruir o histórico
    PilhaHistorico* pilha_aux = criar_pilha_historico();

    // Percorre a pilha original transferindo para auxiliar
    while (!pilha_vazia(historico)) {
        Atendimento atend = desempilhar_atendimento(historico);
        empilhar_atendimento(pilha_aux, atend);

        stats.total_atendimentos++;

        switch(atend.chamada.prioridade) {
            case ALTA:
                stats.atendimentos_alta++;
                stats.tempo_total_espera_alta += atend.tempo_espera_segundos;
                break;
            case MEDIA:
                stats.atendimentos_media++;
                stats.tempo_total_espera_media += atend.tempo_espera_segundos;
                break;
            case BAIXA:
                stats.atendimentos_baixa++;
                stats.tempo_total_espera_baixa += atend.tempo_espera_segundos;
                break;
        }
    }

    // Restaura a pilha original
    while (!pilha_vazia(pilha_aux)) {
        Atendimento atend = desempilhar_atendimento(pilha_aux);
        empilhar_atendimento(historico, atend);
    }

    destruir_pilha_historico(pilha_aux);

    return stats;
}

/*
 * Função: exibir_estatisticas
 * Autor: Cayo Vinícius
 * Descrição: Exibe de forma formatada as estatísticas calculadas,
 *            incluindo contadores de atendimentos e tempos médios de espera.
 * Parâmetros: stats - estrutura contendo as estatísticas
 */
void exibir_estatisticas(Estatisticas stats) {
    printf("\n=== ESTATÍSTICAS DO CALL CENTER ===\n\n");

    printf("Total de atendimentos realizados: %d\n\n", stats.total_atendimentos);

    printf("Atendimentos por prioridade:\n");
    printf("  ALTA:   %d atendimentos\n", stats.atendimentos_alta);
    printf("  MÉDIA:  %d atendimentos\n", stats.atendimentos_media);
    printf("  BAIXA:  %d atendimentos\n", stats.atendimentos_baixa);
    printf("\n");

    printf("Tempo médio de espera por prioridade:\n");

    if (stats.atendimentos_alta > 0) {
        double media_alta = (double)stats.tempo_total_espera_alta / stats.atendimentos_alta;
        printf("  ALTA:   %.2f segundos (%.2f minutos)\n", media_alta, media_alta / 60.0);
    } else {
        printf("  ALTA:   Nenhum atendimento registrado\n");
    }

    if (stats.atendimentos_media > 0) {
        double media_media = (double)stats.tempo_total_espera_media / stats.atendimentos_media;
        printf("  MÉDIA:  %.2f segundos (%.2f minutos)\n", media_media, media_media / 60.0);
    } else {
        printf("  MÉDIA:  Nenhum atendimento registrado\n");
    }

    if (stats.atendimentos_baixa > 0) {
        double media_baixa = (double)stats.tempo_total_espera_baixa / stats.atendimentos_baixa;
        printf("  BAIXA:  %.2f segundos (%.2f minutos)\n", media_baixa, media_baixa / 60.0);
    } else {
        printf("  BAIXA:  Nenhum atendimento registrado\n");
    }

    printf("\n");
}

/*
 * Função: gerar_relatorio
 * Autor: João Zanini
 * Descrição: Gera um relatório completo do call center, incluindo
 *            todas as estatísticas calculadas. Esta é a função principal
 *            de geração de relatórios do sistema.
 * Parâmetros: historico - ponteiro para a pilha de histórico
 */
void gerar_relatorio(PilhaHistorico* historico) {
    if (pilha_vazia(historico)) {
        printf("\nNão há atendimentos registrados no histórico!\n\n");
        return;
    }

    Estatisticas stats = calcular_estatisticas(historico);
    exibir_estatisticas(stats);
}
