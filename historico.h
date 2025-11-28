/*
 * historico.h
 * Definição das estruturas e funções para gerenciamento do histórico
 * de atendimentos usando pilha
 */

#ifndef HISTORICO_H
#define HISTORICO_H

#include "chamadas.h"
#include <time.h>

// Estrutura de um atendimento realizado
typedef struct {
    Chamada chamada;
    time_t horario_atendimento;
    int tempo_espera_segundos;
} Atendimento;

// Nó da pilha de histórico
typedef struct NoHistorico {
    Atendimento atendimento;
    struct NoHistorico* proximo;
} NoHistorico;

// Estrutura da pilha de histórico
typedef struct {
    NoHistorico* topo;
    int tamanho;
} PilhaHistorico;

// Funções para gerenciamento da pilha de histórico
PilhaHistorico* criar_pilha_historico();
void destruir_pilha_historico(PilhaHistorico* pilha);
int pilha_vazia(PilhaHistorico* pilha);
void empilhar_atendimento(PilhaHistorico* pilha, Atendimento atendimento);
Atendimento desempilhar_atendimento(PilhaHistorico* pilha);
void listar_historico(PilhaHistorico* pilha);
int obter_tamanho_historico(PilhaHistorico* pilha);
Atendimento criar_atendimento(Chamada chamada, time_t horario_atendimento);

#endif
