#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_HASH 10

// Estrutura para representar um cômodo (nó da árvore do mapa)
typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// Estrutura para representar uma pista na BST
typedef struct PistaBST {
    char descricao[100];
    struct PistaBST *esquerda;
    struct PistaBST *direita;
} PistaBST;

// Estrutura para um nó da tabela hash
typedef struct NoHash {
    char pista[100];
    char suspeito[50];
    struct NoHash *proximo;
} NoHash;

// Estrutura para a tabela hash
typedef struct {
    NoHash **tabela;
    int tamanho;
} TabelaHash;

/**
 * Cria uma nova sala (nó) com o nome e pista especificados
 * @param nome - Nome do cômodo
 * @param pista - Pista encontrada no cômodo
 * @return Ponteiro para a nova sala criada
 */
Sala* criarSala(const char* nome, const char* pista) {
    Sala* novaSala = (Sala*)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        printf("Erro: não foi possível alocar memória para a sala.\n");
        exit(1);
    }
    
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * Cria um novo nó para a árvore de pistas
 * @param descricao - Descrição da pista a ser armazenada
 * @return Ponteiro para o novo nó de pista
 */
PistaBST* criarNoPista(const char* descricao) {
    PistaBST* novaPista = (PistaBST*)malloc(sizeof(PistaBST));
    if (novaPista == NULL) {
        printf("Erro: não foi possível alocar memória para a pista.\n");
        exit(1);
    }
    
    strcpy(novaPista->descricao, descricao);
    novaPista->esquerda = NULL;
    novaPista->direita = NULL;
    
    return novaPista;
}

/**
 * Insere uma nova pista na árvore BST (ordem alfabética)
 * @param raiz - Raiz da árvore de pistas
 * @param descricao - Descrição da pista a ser inserida
 * @return Ponteiro para a raiz da árvore atualizada
 */
PistaBST* inserirPistaBST(PistaBST* raiz, const char* descricao) {
    if (raiz == NULL) {
        return criarNoPista(descricao);
    }
    
    int comparacao = strcmp(descricao, raiz->descricao);
    
    if (comparacao < 0) {
        raiz->esquerda = inserirPistaBST(raiz->esquerda, descricao);
    } else if (comparacao > 0) {
        raiz->direita = inserirPistaBST(raiz->direita, descricao);
    }
    
    return raiz;
}

/**
 * Função hash para calcular índice na tabela hash
 * @param pista - Pista para calcular o hash
 * @return Índice na tabela hash
 */
int funcaoHash(const char* pista) {
    int hash = 0;
    for (int i = 0; pista[i] != '\0'; i++) {
        hash = (hash * 31 + pista[i]) % TAMANHO_HASH;
    }
    return hash;
}

/**
 * Cria e inicializa uma tabela hash
 * @return Ponteiro para a tabela hash criada
 */
TabelaHash* criarTabelaHash() {
    TabelaHash* hashTable = (TabelaHash*)malloc(sizeof(TabelaHash));
    hashTable->tamanho = TAMANHO_HASH;
    hashTable->tabela = (NoHash**)malloc(TAMANHO_HASH * sizeof(NoHash*));
    
    for (int i = 0; i < TAMANHO_HASH; i++) {
        hashTable->tabela[i] = NULL;
    }
    
    return hashTable;
}

/**
 * Insere associação pista/suspeito na tabela hash
 * @param hashTable - Tabela hash onde inserir
 * @param pista - Pista a ser inserida
 * @param suspeito - Suspeito associado à pista
 */
void inserirNaHash(TabelaHash* hashTable, const char* pista, const char* suspeito) {
    int indice = funcaoHash(pista);
    
    NoHash* novoNo = (NoHash*)malloc(sizeof(NoHash));
    strcpy(novoNo->pista, pista);
    strcpy(novoNo->suspeito, suspeito);
    novoNo->proximo = NULL;
    
    // Inserir no início da lista encadeada
    if (hashTable->tabela[indice] == NULL) {
        hashTable->tabela[indice] = novoNo;
    } else {
        novoNo->proximo = hashTable->tabela[indice];
        hashTable->tabela[indice] = novoNo;
    }
}

/**
 * Consulta o suspeito correspondente a uma pista na tabela hash
 * @param hashTable - Tabela hash para consulta
 * @param pista - Pista a ser buscada
 * @param suspeito - Buffer onde armazenar o nome do suspeito encontrado
 * @return 1 se encontrou, 0 caso contrário
 */
int encontrarSuspeito(TabelaHash* hashTable, const char* pista, char* suspeito) {
    int indice = funcaoHash(pista);
    NoHash* atual = hashTable->tabela[indice];
    
    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            strcpy(suspeito, atual->suspeito);
            return 1;
        }
        atual = atual->proximo;
    }
    
    return 0;
}

/**
 * Exibe todas as pistas coletadas em ordem alfabética
 * @param raiz - Raiz da árvore de pistas
 */
void exibirPistas(PistaBST* raiz) {
    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("  - %s\n", raiz->descricao);
        exibirPistas(raiz->direita);
    }
}

/**
 * Função auxiliar para contar pistas de um suspeito
 */
void contarPistasSuspeito(PistaBST* no, TabelaHash* hashTable, const char* suspeitoAcusado, int* contador) {
    if (no != NULL) {
        contarPistasSuspeito(no->esquerda, hashTable, suspeitoAcusado, contador);
        
        char suspeitoEncontrado[50];
        if (encontrarSuspeito(hashTable, no->descricao, suspeitoEncontrado)) {
            if (strcmp(suspeitoEncontrado, suspeitoAcusado) == 0) {
                printf("  ✓ Pista '%s' aponta para %s\n", no->descricao, suspeitoAcusado);
                (*contador)++;
            }
        }
        
        contarPistasSuspeito(no->direita, hashTable, suspeitoAcusado, contador);
    }
}

/**
 * Conduz à fase de julgamento final e verifica se há pistas suficientes
 * @param arvorePistas - Árvore com todas as pistas coletadas
 * @param hashTable - Tabela hash com associações pista-suspeito
 */
void verificarSuspeitoFinal(PistaBST* arvorePistas, TabelaHash* hashTable) {
    char suspeitoAcusado[50];
    int contadorPistas = 0;
    
    printf("\n=== FASE DE ACUSAÇÃO ===\n");
    printf("Suspeitos disponíveis:\n");
    printf("  - Coronel Mustard\n");
    printf("  - Dona White\n");
    printf("  - Professor Plum\n");
    printf("  - Senhorita Scarlet\n");
    printf("  - Senhor Green\n");
    
    printf("\nDigite o nome do suspeito que você acusa: ");
    getchar(); // Limpa o buffer
    fgets(suspeitoAcusado, 50, stdin);
    suspeitoAcusado[strcspn(suspeitoAcusado, "\n")] = 0; // Remove o \n
    
    // Conta quantas pistas apontam para o suspeito acusado
    printf("\n=== VERIFICANDO EVIDÊNCIAS ===\n");
    
    contarPistasSuspeito(arvorePistas, hashTable, suspeitoAcusado, &contadorPistas);
    
    printf("\n=== RESULTADO FINAL ===\n");
    printf("Suspeito acusado: %s\n", suspeitoAcusado);
    printf("Pistas que corroboram a acusação: %d\n", contadorPistas);
    
    if (contadorPistas >= 2) {
        printf("🎉 PARABÉNS! Você reuniu evidências suficientes (%d pistas) para prender %s!\n", 
               contadorPistas, suspeitoAcusado);
        printf("O caso está resolvido!\n");
    } else {
        printf("❌ INVESTIGAÇÃO INSUFICIENTE! Apenas %d pista(s) apontam para %s.\n", 
               contadorPistas, suspeitoAcusado);
        printf("Você precisa de pelo menos 2 pistas consistentes para fazer uma acusação.\n");
        printf("O verdadeiro culpado ainda está solto...\n");
    }
}

/**
 * Permite a exploração interativa da mansão com coleta de pistas
 * @param salaAtual - Ponteiro para a sala atual na exploração
 * @param arvorePistas - Ponteiro para o ponteiro da árvore de pistas
 */
void explorarSalas(Sala* salaAtual, PistaBST** arvorePistas) {
    char opcao;
    
    printf("\n=== Você está no(a): %s ===\n", salaAtual->nome);
    
    // Verifica se há pista neste cômodo e a coleta
    if (strlen(salaAtual->pista) > 0) {
        printf("*** PISTA ENCONTRADA: %s ***\n", salaAtual->pista);
        *arvorePistas = inserirPistaBST(*arvorePistas, salaAtual->pista);
        printf("Pista adicionada ao seu caderno de investigação!\n");
    }
    
    // Mostra opções disponíveis
    printf("\nOpções de exploração:\n");
    if (salaAtual->esquerda != NULL) {
        printf("  [e] - Ir para a esquerda (%s)\n", salaAtual->esquerda->nome);
    }
    if (salaAtual->direita != NULL) {
        printf("  [d] - Ir para a direita (%s)\n", salaAtual->direita->nome);
    }
    printf("  [s] - Sair da exploração e acusar suspeito\n");
    printf("  [p] - Ver pistas coletadas até agora\n");
    
    // Loop para obter uma opção válida
    while (1) {
        printf("\nPara onde deseja ir? ");
        scanf(" %c", &opcao);
        
        switch (opcao) {
            case 'e':
            case 'E':
                if (salaAtual->esquerda != NULL) {
                    explorarSalas(salaAtual->esquerda, arvorePistas);
                    return;
                } else {
                    printf("Não há caminho à esquerda!\n");
                }
                break;
                
            case 'd':
            case 'D':
                if (salaAtual->direita != NULL) {
                    explorarSalas(salaAtual->direita, arvorePistas);
                    return;
                } else {
                    printf("Não há caminho à direita!\n");
                }
                break;
                
            case 's':
            case 'S':
                printf("Saindo da exploração...\n");
                return;
                
            case 'p':
            case 'P':
                printf("\n=== PISTAS COLETADAS ATÉ AGORA ===\n");
                if (*arvorePistas == NULL) {
                    printf("Nenhuma pista coletada ainda.\n");
                } else {
                    exibirPistas(*arvorePistas);
                }
                break;
                
            default:
                printf("Opção inválida! Use 'e' para esquerda, 'd' para direita, 'p' para ver pistas ou 's' para sair.\n");
                break;
        }
    }
}

/**
 * Libera a memória alocada para a árvore de pistas
 */
void liberarArvorePistas(PistaBST* raiz) {
    if (raiz != NULL) {
        liberarArvorePistas(raiz->esquerda);
        liberarArvorePistas(raiz->direita);
        free(raiz);
    }
}

/**
 * Libera a memória alocada para a tabela hash
 */
void liberarTabelaHash(TabelaHash* hashTable) {
    for (int i = 0; i < hashTable->tamanho; i++) {
        NoHash* atual = hashTable->tabela[i];
        while (atual != NULL) {
            NoHash* proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
    }
    free(hashTable->tabela);
    free(hashTable);
}

/**
 * Função principal - Monta o mapa, tabela hash e inicia a exploração
 */
int main() {
    printf("=== DETECTIVE QUEST - SISTEMA DE INVESTIGAÇÃO COMPLETO ===\n");
    printf("Bem-vindo(a) detetive! Resolva o caso coletando pistas e acusando o culpado.\n");
    
    // Árvore para armazenar as pistas coletadas
    PistaBST* arvorePistas = NULL;
    
    // Cria e popula a tabela hash com associações pista-suspeito
    TabelaHash* hashTable = criarTabelaHash();
    
    // Inserindo associações pista-suspeito na tabela hash
    inserirNaHash(hashTable, "Porta principal destrancada", "Senhor Green");
    inserirNaHash(hashTable, "Copo de vinho pela metade na mesa", "Dona White");
    inserirNaHash(hashTable, "Arranhão recente no chão", "Coronel Mustard");
    inserirNaHash(hashTable, "Livro sobre venenos aberto na mesa", "Professor Plum");
    inserirNaHash(hashTable, "Pegadas de barro recentes", "Senhorita Scarlet");
    inserirNaHash(hashTable, "Faca desaparecida do bloco de facas", "Coronel Mustard");
    inserirNaHash(hashTable, "Cadeira desalinhada na cabeceira", "Dona White");
    inserirNaHash(hashTable, "Documento importante sumiu da gaveta", "Professor Plum");
    inserirNaHash(hashTable, "Relógio de parede parado às 21:47", "Senhorita Scarlet");
    inserirNaHash(hashTable, "Garrafa com líquido suspeito", "Senhor Green");
    inserirNaHash(hashTable, "Cinzas de documento queimado", "Professor Plum");
    
    // Montagem do mapa da mansão (árvore binária) com pistas
    Sala* hallEntrada = criarSala("Hall de Entrada", "Porta principal destrancada");
    Sala* salaEstar = criarSala("Sala de Estar", "Copo de vinho pela metade na mesa");
    Sala* corredor = criarSala("Corredor Principal", "Arranhão recente no chão");
    Sala* biblioteca = criarSala("Biblioteca", "Livro sobre venenos aberto na mesa");
    Sala* jardim = criarSala("Jardim de Inverno", "Pegadas de barro recentes");
    Sala* cozinha = criarSala("Cozinha", "Faca desaparecida do bloco de facas");
    Sala* salaJantar = criarSala("Sala de Jantar", "Cadeira desalinhada na cabeceira");
    Sala* escritorio = criarSala("Escritório Secreto", "Documento importante sumiu da gaveta");
    Sala* quarto = criarSala("Quarto Principal", "Relógio de parede parado às 21:47");
    Sala* despensa = criarSala("Despensa", "Garrafa com líquido suspeito");
    Sala* varanda = criarSala("Varanda", "Cinzas de documento queimado");
    
    // Construção da árvore (conexões entre salas)
    hallEntrada->esquerda = salaEstar;
    hallEntrada->direita = corredor;
    
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;
    
    corredor->esquerda = cozinha;
    corredor->direita = salaJantar;
    
    biblioteca->esquerda = escritorio;
    biblioteca->direita = quarto;
    
    cozinha->esquerda = despensa;
    salaJantar->direita = varanda;
    
    // Inicia a exploração a partir do Hall de Entrada
    explorarSalas(hallEntrada, &arvorePistas);
    
    // Fase final de acusação
    verificarSuspeitoFinal(arvorePistas, hashTable);
    
    // Liberação da memória
    liberarArvorePistas(arvorePistas);
    liberarTabelaHash(hashTable);
    
    printf("\nFim do jogo. Obrigado por jogar Detective Quest!\n");
    
    return 0;
}