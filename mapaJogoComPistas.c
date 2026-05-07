#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/// ===============================
/// STRUCT DA MANSÃO
/// ===============================

typedef struct Sala {
    char nome[50];
    char pista[100];

    struct Sala* esquerda;
    struct Sala* direita;

} Sala;

/// ===============================
/// STRUCT DA BST DE PISTAS
/// ===============================

typedef struct PistaNode {
    char pista[100];

    struct PistaNode* esquerda;
    struct PistaNode* direita;

} PistaNode;


/// =======================================================
/// criarSala()
/// Cria dinamicamente uma sala com nome e pista.
/// =======================================================

Sala* criarSala(char nome[], char pista[]) {

    Sala* novaSala = (Sala*) malloc(sizeof(Sala));

    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);

    novaSala->esquerda = NULL;
    novaSala->direita = NULL;

    return novaSala;
}


/// =======================================================
/// inserirPista()
/// Insere uma pista na BST em ordem alfabética.
/// =======================================================

PistaNode* inserirPista(PistaNode* raiz, char pista[]) {

    // Cria novo nó
    if (raiz == NULL) {

        PistaNode* novo = (PistaNode*) malloc(sizeof(PistaNode));

        strcpy(novo->pista, pista);

        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    // Inserção ordenada alfabeticamente
    if (strcmp(pista, raiz->pista) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    }
    else if (strcmp(pista, raiz->pista) > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }

    return raiz;
}


/// =======================================================
/// exibirPistas()
/// Exibe as pistas em ordem alfabética.
/// Percurso EM ORDEM da BST.
/// =======================================================

void exibirPistas(PistaNode* raiz) {

    if (raiz != NULL) {

        exibirPistas(raiz->esquerda);

        printf("- %s\n", raiz->pista);

        exibirPistas(raiz->direita);
    }
}


/// =======================================================
/// explorarSalasComPistas()
/// Controla a exploração da mansão.
/// Coleta pistas automaticamente.
/// =======================================================

void explorarSalasComPistas(Sala* atual, PistaNode** arvorePistas) {

    char opcao;

    while (atual != NULL) {

        printf("\n====================================\n");
        printf("Voce esta em: %s\n", atual->nome);

        // Verifica se existe pista
        if (strlen(atual->pista) > 0) {

            printf("PISTA ENCONTRADA: %s\n", atual->pista);

            // Adiciona na BST
            *arvorePistas = inserirPista(*arvorePistas, atual->pista);
        }

        printf("\nEscolha um caminho:\n");

        if (atual->esquerda != NULL) {
            printf("[e] Ir para esquerda\n");
        }

        if (atual->direita != NULL) {
            printf("[d] Ir para direita\n");
        }

        printf("[s] Sair da exploracao\n");

        printf("Opcao: ");
        scanf(" %c", &opcao);

        // Navegação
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



/// ===============================
/// MAIN
/// ===============================

int main() {

    /// ==========================================
    /// CRIANDO O MAPA DA MANSÃO
    /// ==========================================

    Sala* hall = criarSala(
        "Hall de Entrada",
        "Pegadas de lama no tapete"
    );

    Sala* biblioteca = criarSala(
        "Biblioteca",
        "Livro rasgado na estante"
    );

    Sala* cozinha = criarSala(
        "Cozinha",
        "Faca com manchas suspeitas"
    );

    Sala* escritorio = criarSala(
        "Escritorio",
        "Carta misteriosa escondida"
    );

    Sala* jardim = criarSala(
        "Jardim",
        "Luva preta perto das flores"
    );

    Sala* porao = criarSala(
        "Porao",
        "Corrente quebrada no chao"
    );

    Sala* quarto = criarSala(
        "Quarto Principal",
        "Janela aberta durante a chuva"
    );


    /// ==========================================
    /// MONTANDO A ÁRVORE BINÁRIA DA MANSÃO
    /// ==========================================

    hall->esquerda = biblioteca;
    hall->direita = cozinha;

    biblioteca->esquerda = escritorio;
    biblioteca->direita = jardim;

    cozinha->esquerda = porao;
    cozinha->direita = quarto;


    /// ==========================================
    /// ÁRVORE BST DE PISTAS
    /// ==========================================

    PistaNode* arvorePistas = NULL;


    /// ==========================================
    /// INÍCIO DA EXPLORAÇÃO
    /// ==========================================

    printf("====================================\n");
    printf(" DETECTIVE QUEST - COLETA DE PISTAS\n");
    printf("====================================\n");

    explorarSalasComPistas(hall, &arvorePistas);


    /// ==========================================
    /// EXIBIÇÃO FINAL DAS PISTAS
    /// ==========================================

    printf("\n====================================\n");
    printf("PISTAS COLETADAS EM ORDEM ALFABETICA\n");
    printf("====================================\n");

    exibirPistas(arvorePistas);

    printf("\nFim do jogo!\n");

    return 0;
}