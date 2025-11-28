/*
 * main.c
 * Sistema de Simulação de Call Center com Filas de Prioridade
 *
 * Autores:
 * - Felipe Laskos
 * - João Zanini
 * - Carlos Vital
 * - João Manoel
 * - Cayo Vinícius
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chamadas.h"
#include "historico.h"
#include "atendimento.h"

/*
 * Função: exibir_menu
 * Autor: Carlos Vital
 * Descrição: Exibe o menu principal do sistema com todas as opções disponíveis
 */
void exibir_menu() {
    printf("\n========================================\n");
    printf("   SISTEMA DE CALL CENTER - MENU\n");
    printf("========================================\n");
    printf("1. Cadastrar nova chamada\n");
    printf("2. Atender próxima chamada\n");
    printf("3. Exibir fila de espera\n");
    printf("4. Listar histórico de atendimentos\n");
    printf("5. Gerar relatório de estatísticas\n");
    printf("0. Sair\n");
    printf("========================================\n");
    printf("Escolha uma opção: ");
}

/*
 * Função: limpar_buffer
 * Autor: João Manoel
 * Descrição: Limpa o buffer de entrada para evitar problemas com leitura de dados
 */
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/*
 * Função: pausar
 * Autor: Cayo Vinícius
 * Descrição: Pausa a execução e aguarda o usuário pressionar Enter
 */
void pausar() {
    printf("\nPressione Enter para continuar...");
    limpar_buffer();
}

/*
 * Função: cadastrar_chamada_interativa
 * Autor: Felipe Laskos
 * Descrição: Interface interativa para cadastro de novas chamadas.
 *            Solicita dados do usuário e insere a chamada na fila
 *            respeitando a prioridade.
 * Parâmetros: fila - ponteiro para a fila de chamadas
 */
void cadastrar_chamada_interativa(FilaChamadas* fila) {
    char nome[100];
    char motivo[200];
    int opcao_prioridade;
    Prioridade prioridade;

    printf("\n=== CADASTRAR NOVA CHAMADA ===\n\n");

    printf("Nome do cliente: ");
    limpar_buffer();
    fgets(nome, 100, stdin);
    nome[strcspn(nome, "\n")] = '\0';  // Remove o \n do final

    printf("Motivo da chamada: ");
    fgets(motivo, 200, stdin);
    motivo[strcspn(motivo, "\n")] = '\0';

    printf("\nSelecione a prioridade:\n");
    printf("1. ALTA (cancelamentos, reclamações graves)\n");
    printf("2. MÉDIA (dúvidas sobre faturas, problemas técnicos)\n");
    printf("3. BAIXA (orientações gerais, mudanças cadastrais)\n");
    printf("Opção: ");
    scanf("%d", &opcao_prioridade);

    switch(opcao_prioridade) {
        case 1:
            prioridade = ALTA;
            break;
        case 2:
            prioridade = MEDIA;
            break;
        case 3:
            prioridade = BAIXA;
            break;
        default:
            printf("\nPrioridade inválida! Definindo como BAIXA.\n");
            prioridade = BAIXA;
    }

    Chamada nova_chamada = criar_nova_chamada(nome, motivo, prioridade);
    inserir_chamada(fila, nova_chamada);

    printf("\nChamada cadastrada com sucesso!\n");
    printf("ID: %d\n", nova_chamada.id);
    printf("Prioridade: %s\n", obter_nome_prioridade(prioridade));
}

/*
 * Função: popular_dados_exemplo
 * Autor: João Zanini
 * Descrição: Popula a fila com dados de exemplo para facilitar testes.
 *            Cria chamadas com diferentes prioridades e horários simulados.
 * Parâmetros: fila - ponteiro para a fila de chamadas
 */
void popular_dados_exemplo(FilaChamadas* fila) {
    printf("\nCarregando dados de exemplo...\n");

    // Chamadas de alta prioridade
    Chamada c1 = criar_nova_chamada("Maria Silva", "Cancelamento de serviço - atendimento péssimo", ALTA);
    inserir_chamada(fila, c1);

    Chamada c2 = criar_nova_chamada("João Santos", "Reclamação grave - cobrança indevida", ALTA);
    inserir_chamada(fila, c2);

    // Chamadas de média prioridade
    Chamada c3 = criar_nova_chamada("Ana Costa", "Dúvida sobre fatura do mês passado", MEDIA);
    inserir_chamada(fila, c3);

    Chamada c4 = criar_nova_chamada("Pedro Oliveira", "Problema técnico - internet oscilando", MEDIA);
    inserir_chamada(fila, c4);

    Chamada c5 = criar_nova_chamada("Carla Souza", "Consulta sobre valor da fatura", MEDIA);
    inserir_chamada(fila, c5);

    // Chamadas de baixa prioridade
    Chamada c6 = criar_nova_chamada("Roberto Lima", "Orientação sobre planos disponíveis", BAIXA);
    inserir_chamada(fila, c6);

    Chamada c7 = criar_nova_chamada("Juliana Mendes", "Atualização de endereço", BAIXA);
    inserir_chamada(fila, c7);

    Chamada c8 = criar_nova_chamada("Fernando Alves", "Mudança de email cadastral", BAIXA);
    inserir_chamada(fila, c8);

    printf("\n8 chamadas de exemplo foram adicionadas à fila!\n");
}

/*
 * Função: main
 * Autor: Felipe Laskos e João Zanini
 * Descrição: Função principal do sistema. Inicializa as estruturas de dados,
 *            exibe o menu e processa as opções do usuário em loop até
 *            que escolha sair. Gerencia o ciclo de vida das estruturas.
 */
int main() {
    FilaChamadas* fila = criar_fila();
    PilhaHistorico* historico = criar_pilha_historico();
    int opcao;
    int dados_carregados = 0;

    printf("\n========================================\n");
    printf("  BEM-VINDO AO SISTEMA DE CALL CENTER\n");
    printf("========================================\n");
    printf("\nDeseja carregar dados de exemplo? (1-Sim / 0-Não): ");
    scanf("%d", &dados_carregados);

    if (dados_carregados == 1) {
        popular_dados_exemplo(fila);
        pausar();
    }

    do {
        exibir_menu();
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                cadastrar_chamada_interativa(fila);
                pausar();
                break;

            case 2:
                atender_proxima_chamada(fila, historico);
                pausar();
                break;

            case 3:
                exibir_fila(fila);
                pausar();
                break;

            case 4:
                listar_historico(historico);
                pausar();
                break;

            case 5:
                gerar_relatorio(historico);
                pausar();
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("\nOpção inválida! Tente novamente.\n");
                pausar();
        }

    } while(opcao != 0);

    // Libera memória
    destruir_fila(fila);
    destruir_pilha_historico(historico);

    printf("\nSistema encerrado com sucesso!\n\n");
    return 0;
}
