# Sistema de Call Center com Filas de Prioridade

## Descrição do Projeto

Sistema de simulação de central de atendimento telefônico (Call Center) desenvolvido em linguagem C, utilizando estruturas de dados dinâmicas: **filas com prioridade** e **pilhas**. O sistema organiza atendimentos conforme sua urgência, mantém registros em histórico e fornece estatísticas detalhadas sobre o serviço prestado.

## Equipe de Desenvolvimento

- **Felipe Laskos**
- **João Zanini**
- **Carlos Vital**
- **João Manoel**
- **Cayo Vinícius**

## Funcionalidades Implementadas

### 1. Cadastro de Chamadas
- Cadastro de novas chamadas com nome do cliente, motivo e prioridade
- Três níveis de prioridade:
  - **ALTA**: Cancelamentos de serviço, reclamações graves
  - **MÉDIA**: Dúvidas sobre faturas, problemas técnicos
  - **BAIXA**: Orientações gerais, mudanças cadastrais

### 2. Fila de Espera com Prioridade
- As chamadas são organizadas automaticamente por prioridade
- Dentro da mesma prioridade, segue ordem de chegada (FIFO)
- Visualização completa da fila de espera

### 3. Atendimento de Chamadas
- Atende sempre a chamada de maior prioridade
- Calcula automaticamente o tempo de espera
- Registra atendimento no histórico

### 4. Histórico de Atendimentos (Pilha)
- Todos os atendimentos são armazenados em pilha (LIFO)
- Exibição detalhada de todos os atendimentos realizados
- Preserva informações de tempo de espera e horários

### 5. Relatórios e Estatísticas
- Total de atendimentos realizados
- Quantidade de atendimentos por prioridade
- Tempo médio de espera por prioridade
- Listagem de clientes atendidos

## Estrutura de Arquivos

```
trabalho02/
├── main.c                 # Menu principal do sistema
├── chamadas.h             # Definição da estrutura de chamada e fila
├── chamadas.c             # Implementação das funções de fila
├── historico.h            # Definição da estrutura de pilha de histórico
├── historico.c            # Implementação das funções de pilha
├── atendimento.h          # Definição das funções de atendimento
├── atendimento.c          # Implementação de atendimento e estatísticas
├── README.md              # Este arquivo
├── diario_de_bordo.md     # Relato do desenvolvimento
└── integrantes-equipe.md  # Lista de integrantes
```

## Estruturas de Dados Utilizadas

### Fila com Prioridade (Lista Encadeada Ordenada)
```c
typedef struct NoChamada {
    Chamada chamada;
    struct NoChamada* proximo;
} NoChamada;

typedef struct {
    NoChamada* inicio;
    int tamanho;
} FilaChamadas;
```

**Por que usar fila com prioridade?**
- Garante que chamadas urgentes sejam atendidas primeiro
- Permite inserção ordenada por prioridade
- Mantém ordem de chegada dentro da mesma prioridade
- Operações de inserção O(n) e remoção O(1)

### Pilha de Histórico (Lista Encadeada)
```c
typedef struct NoHistorico {
    Atendimento atendimento;
    struct NoHistorico* proximo;
} NoHistorico;

typedef struct {
    NoHistorico* topo;
    int tamanho;
} PilhaHistorico;
```

**Por que usar pilha para o histórico?**
- Permite acesso rápido aos atendimentos mais recentes
- Facilita a navegação temporal dos registros
- Operações de empilhar e desempilhar são O(1)
- Preserva a ordem cronológica dos atendimentos

## Compilação e Execução

```bash
# Compilar o projeto
gcc main.c chamadas.c historico.c atendimento.c -o call_center

# Executar o programa
./call_center
```

## Como Usar o Sistema

1. **Ao iniciar**: O sistema pergunta se deseja carregar dados de exemplo (8 chamadas pré-cadastradas)

2. **Menu Principal**:
   - `1` - Cadastrar nova chamada
   - `2` - Atender próxima chamada
   - `3` - Exibir fila de espera
   - `4` - Listar histórico de atendimentos
   - `5` - Gerar relatório de estatísticas
   - `0` - Sair

## Distribuição de Responsabilidades

### Felipe Laskos (7 funções + main)
- `criar_fila()` - Criação da estrutura de fila
- `inserir_chamada()` - Inserção ordenada por prioridade
- `criar_nova_chamada()` - Criação de nova chamada
- `listar_historico()` - Listagem completa do histórico
- `criar_atendimento()` - Criação de registro de atendimento
- `atender_proxima_chamada()` - Função principal de atendimento
- `cadastrar_chamada_interativa()` - Interface de cadastro
- `main()` - Função principal (compartilhada com João Zanini)

### João Zanini (7 funções + main)
- `destruir_fila()` - Liberação de memória da fila
- `remover_chamada()` - Remoção da chamada de maior prioridade
- `criar_pilha_historico()` - Criação da pilha de histórico
- `empilhar_atendimento()` - Empilhamento de atendimento
- `calcular_estatisticas()` - Cálculo de todas as estatísticas
- `gerar_relatorio()` - Geração de relatório completo
- `popular_dados_exemplo()` - Carga de dados de teste
- `main()` - Função principal (compartilhada com Felipe Laskos)

### Carlos Vital (4 funções)
- `fila_vazia()` - Verificação de fila vazia
- `obter_nome_prioridade()` - Conversão de prioridade para string
- `desempilhar_atendimento()` - Desempilhamento de atendimento
- `exibir_menu()` - Exibição do menu principal

### João Manoel (4 funções)
- `exibir_fila()` - Exibição da fila de espera
- `pilha_vazia()` - Verificação de pilha vazia
- `obter_tamanho_historico()` - Retorna tamanho do histórico
- `limpar_buffer()` - Limpeza de buffer de entrada

### Cayo Vinícius (4 funções)
- `obter_tamanho_fila()` - Retorna tamanho da fila
- `destruir_pilha_historico()` - Liberação de memória da pilha
- `exibir_estatisticas()` - Exibição formatada das estatísticas
- `pausar()` - Pausa para aguardar usuário

## Demonstração em Vídeo

**Link do vídeo no Youtube**: https://youtu.be/jvzhndOLY4Q

