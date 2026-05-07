#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

/// ======================================================
/// STRUCT DA ÁRVORE DE SALAS
/// ======================================================

typedef struct Sala {

    char nome[50];
    char pista[100];

    struct Sala* esquerda;
    struct Sala* direita;

} Sala;


/// ======================================================
/// STRUCT DA BST DE PISTAS
/// ======================================================

typedef struct PistaNode {

    char pista[100];

    struct PistaNode* esquerda;
    struct PistaNode* direita;

} PistaNode;


/// ======================================================
/// STRUCT DA TABELA HASH
/// ======================================================

typedef struct HashNode {

    char pista[100];
    char suspeito[50];

    struct HashNode* prox;

} HashNode;

HashNode* tabelaHash[TAM_HASH];


/// ======================================================
/// FUNÇÃO HASH
/// ======================================================

int funcaoHash(char chave[]) {

    int soma = 0;

    for (int i = 0; chave[i] != '\0'; i++) {
        soma += chave[i];
    }

    return soma % TAM_HASH;
}


/// ======================================================
/// criarSala()
/// Cria dinamicamente um cômodo.
/// ======================================================

Sala* criarSala(char nome[], char pista[]) {

    Sala* novaSala = (Sala*) malloc(sizeof(Sala));

    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);

    novaSala->esquerda = NULL;
    novaSala->direita = NULL;

    return novaSala;
}


/// ======================================================
/// inserirPista()
/// Insere uma pista na BST em ordem alfabética.
/// ======================================================

PistaNode* inserirPista(PistaNode* raiz, char pista[]) {

    if (raiz == NULL) {

        PistaNode* novo = (PistaNode*) malloc(sizeof(PistaNode));

        strcpy(novo->pista, pista);

        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    if (strcmp(pista, raiz->pista) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    }
    else if (strcmp(pista, raiz->pista) > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }

    return raiz;
}


/// ======================================================
/// exibirPistas()
/// Exibe as pistas coletadas em ordem alfabética.
/// ======================================================

void exibirPistas(PistaNode* raiz) {

    if (raiz != NULL) {

        exibirPistas(raiz->esquerda);

        printf("- %s\n", raiz->pista);

        exibirPistas(raiz->direita);
    }
}


/// ======================================================
/// inserirNaHash()
/// Associa uma pista a um suspeito.
/// ======================================================

void inserirNaHash(char pista[], char suspeito[]) {

    int indice = funcaoHash(pista);

    HashNode* novo = (HashNode*) malloc(sizeof(HashNode));

    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);

    novo->prox = tabelaHash[indice];

    tabelaHash[indice] = novo;
}


/// ======================================================
/// encontrarSuspeito()
/// Busca o suspeito relacionado a uma pista.
/// ======================================================

char* encontrarSuspeito(char pista[]) {

    int indice = funcaoHash(pista);

    HashNode* atual = tabelaHash[indice];

    while (atual != NULL) {

        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }

        atual = atual->prox;
    }

    return NULL;
}


/// ======================================================
/// contarPistasSuspeito()
/// Conta quantas pistas apontam para um suspeito.
/// ======================================================

int contarPistasSuspeito(PistaNode* raiz, char suspeito[]) {

    if (raiz == NULL) {
        return 0;
    }

    int contador = 0;

    char* suspeitoEncontrado = encontrarSuspeito(raiz->pista);

    if (suspeitoEncontrado != NULL &&
        strcmp(suspeitoEncontrado, suspeito) == 0) {

        contador = 1;
    }

    return contador +
           contarPistasSuspeito(raiz->esquerda, suspeito) +
           contarPistasSuspeito(raiz->direita, suspeito);
}


/// ======================================================
/// explorarSalas()
/// Controla a navegação pela mansão.
/// ======================================================

void explorarSalas(Sala* atual, PistaNode** arvorePistas) {

    char opcao;

    while (atual != NULL) {

        printf("\n====================================\n");
        printf("Voce esta em: %s\n", atual->nome);

        if (strlen(atual->pista) > 0) {

            printf("PISTA ENCONTRADA: %s\n", atual->pista);

            *arvorePistas = inserirPista(
                *arvorePistas,
                atual->pista
            );
        }

        printf("\nEscolha um caminho:\n");

        if (atual->esquerda != NULL) {
            printf("[e] Ir para esquerda\n");
        }

        if (atual->direita != NULL) {
            printf("[d] Ir para direita\n");
        }

        printf("[s] Encerrar exploracao\n");

        printf("Opcao: ");
        scanf(" %c", &opcao);

        if (opcao == 'e') {

            if (atual->esquerda != NULL) {
                atual = atual->esquerda;
            }
            else {
                printf("Nao existe sala a esquerda!\n");
            }

        }
        else if (opcao == 'd') {

            if (atual->direita != NULL) {
                atual = atual->direita;
            }
            else {
                printf("Nao existe sala a direita!\n");
            }

        }
        else if (opcao == 's') {

            printf("\nExploracao encerrada!\n");
            break;
        }
        else {

            printf("Opcao invalida!\n");
        }
    }
}


/// ======================================================
/// verificarSuspeitoFinal()
/// Realiza o julgamento final.
/// ======================================================

void verificarSuspeitoFinal(PistaNode* arvorePistas) {

    char suspeito[50];

    printf("\n====================================\n");
    printf("SUSPEITOS DISPONIVEIS:\n");
    printf("- Mordomo\n");
    printf("- Cozinheira\n");
    printf("- Jardineiro\n");

    printf("\nQuem e o culpado? ");
    scanf(" %[^\n]", suspeito);

    int quantidade = contarPistasSuspeito(
        arvorePistas,
        suspeito
    );

    printf("\n====================================\n");

    if (quantidade >= 2) {

        printf("ACUSACAO CONFIRMADA!\n");
        printf("%s possui %d pistas contra si.\n",
               suspeito,
               quantidade);
    }
    else {

        printf("PROVAS INSUFICIENTES!\n");
        printf("%s possui apenas %d pista(s).\n",
               suspeito,
               quantidade);
    }
}



/// ======================================================
/// MAIN
/// ======================================================

int main() {

    /// ==========================================
    /// INICIALIZAÇÃO DA HASH
    /// ==========================================

    for (int i = 0; i < TAM_HASH; i++) {
        tabelaHash[i] = NULL;
    }


    /// ==========================================
    /// CRIAÇÃO DAS SALAS
    /// ==========================================

    Sala* hall = criarSala(
        "Hall de Entrada",
        "Pegadas de lama"
    );

    Sala* biblioteca = criarSala(
        "Biblioteca",
        "Livro rasgado"
    );

    Sala* cozinha = criarSala(
        "Cozinha",
        "Faca ensanguentada"
    );

    Sala* jardim = criarSala(
        "Jardim",
        "Luva preta"
    );

    Sala* escritorio = criarSala(
        "Escritorio",
        "Carta secreta"
    );

    Sala* porao = criarSala(
        "Porao",
        "Corrente quebrada"
    );

    Sala* quarto = criarSala(
        "Quarto Principal",
        "Janela aberta"
    );


    /// ==========================================
    /// MONTAGEM DA ÁRVORE BINÁRIA
    /// ==========================================

    hall->esquerda = biblioteca;
    hall->direita = cozinha;

    biblioteca->esquerda = escritorio;
    biblioteca->direita = jardim;

    cozinha->esquerda = porao;
    cozinha->direita = quarto;


    /// ==========================================
    /// CRIAÇÃO DA HASH DE PISTAS/SUSPEITOS
    /// ==========================================

    inserirNaHash("Pegadas de lama", "Jardineiro");
    inserirNaHash("Livro rasgado", "Mordomo");
    inserirNaHash("Faca ensanguentada", "Cozinheira");
    inserirNaHash("Luva preta", "Jardineiro");
    inserirNaHash("Carta secreta", "Mordomo");
    inserirNaHash("Corrente quebrada", "Mordomo");
    inserirNaHash("Janela aberta", "Cozinheira");


    /// ==========================================
    /// BST DE PISTAS
    /// ==========================================

    PistaNode* arvorePistas = NULL;


    /// ==========================================
    /// INÍCIO DO JOGO
    /// ==========================================

    printf("====================================\n");
    printf(" DETECTIVE QUEST - JULGAMENTO FINAL\n");
    printf("====================================\n");

    explorarSalas(hall, &arvorePistas);


    /// ==========================================
    /// PISTAS COLETADAS
    /// ==========================================

    printf("\n====================================\n");
    printf("PISTAS COLETADAS\n");
    printf("====================================\n");

    exibirPistas(arvorePistas);


    /// ==========================================
    /// JULGAMENTO FINAL
    /// ==========================================

    verificarSuspeitoFinal(arvorePistas);


    printf("\nFim do jogo!\n");

    return 0;
}