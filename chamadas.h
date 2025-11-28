/*
 * chamadas.h
 * Definição das estruturas e funções para gerenciamento de chamadas
 * com fila de prioridade
 */

#ifndef CHAMADAS_H
#define CHAMADAS_H

#include <time.h>

// Definição dos níveis de prioridade
typedef enum {
    BAIXA = 3,    // Orientações gerais, mudanças cadastrais
    MEDIA = 2,    // Dúvidas sobre faturas, problemas técnicos
    ALTA = 1      // Cancelamentos, reclamações graves
} Prioridade;

// Estrutura de uma chamada
typedef struct {
    char nome_cliente[100];
    char motivo[200];
    Prioridade prioridade;
    time_t horario_chegada;
    int id;
} Chamada;

// Nó da fila de chamadas
typedef struct NoChamada {
    Chamada chamada;
    struct NoChamada* proximo;
} NoChamada;

// Estrutura da fila de prioridade
typedef struct {
    NoChamada* inicio;
    int tamanho;
} FilaChamadas;

// Funções para gerenciamento da fila de chamadas
FilaChamadas* criar_fila();
void destruir_fila(FilaChamadas* fila);
int fila_vazia(FilaChamadas* fila);
void inserir_chamada(FilaChamadas* fila, Chamada chamada);
Chamada remover_chamada(FilaChamadas* fila);
void exibir_fila(FilaChamadas* fila);
int obter_tamanho_fila(FilaChamadas* fila);
Chamada criar_nova_chamada(char* nome, char* motivo, Prioridade prioridade);
const char* obter_nome_prioridade(Prioridade p);

#endif
