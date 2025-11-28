/*
 * atendimento.h
 * Definição das funções para gerenciamento de atendimentos e estatísticas
 */

#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "chamadas.h"
#include "historico.h"

// Estrutura para armazenar estatísticas do call center
typedef struct {
    int total_atendimentos;
    int atendimentos_alta;
    int atendimentos_media;
    int atendimentos_baixa;
    int tempo_total_espera_alta;
    int tempo_total_espera_media;
    int tempo_total_espera_baixa;
} Estatisticas;

// Funções de atendimento
void atender_proxima_chamada(FilaChamadas* fila, PilhaHistorico* historico);
void gerar_relatorio(PilhaHistorico* historico);
Estatisticas calcular_estatisticas(PilhaHistorico* historico);
void exibir_estatisticas(Estatisticas stats);

#endif
