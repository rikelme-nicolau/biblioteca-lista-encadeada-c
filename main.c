#include <stdio.h>
#include "lista.h"

void mostrar_lista(struct lista* l) {
    struct elemento* p;
    printf("\n========== LISTA ENCADEADA ==========\n");
    printf("Lista atual: ");
    p = (*l).primeiro;
    while (p != NULL) {
        printf("%d ", (*p).valor);
        p = (*p).proximo;
    }
    if (lista_vazia(l)) {
        printf("(vazia)");
    }

    printf("\nQuantidade: %d\n\n", lista_tamanho(l));
}

int menu(void) {
    int categoria, opcao, inicio, total;

    printf("1 - Inserir\n");
    printf("2 - Buscar\n");
    printf("3 - Alterar\n");
    printf("4 - Remover\n");
    printf("5 - Outros\n");
    printf("0 - Sair\n");
    printf("\nEscolha uma categoria: ");

    if (scanf("%d", &categoria) != 1 || categoria == 0) {
        return 0;
    }

    switch (categoria) {
        case 1:
            printf("\n--- Inserir ---\n");
            printf("1 - Inserir no inicio\n");
            printf("2 - Inserir no final\n");
            printf("3 - Inserir por indice\n");
            inicio = 1;
            total = 3;
            break;

        case 2:
            printf("\n--- Buscar ---\n");
            printf("1 - Buscar por indice\n");
            printf("2 - Buscar por valor\n");
            inicio = 4;
            total = 2;
            break;

        case 3:
            printf("\n--- Alterar ---\n");
            printf("1 - Alterar por indice\n");
            inicio = 6;
            total = 1;
            break;

        case 4:
            printf("\n--- Remover ---\n");
            printf("1 - Remover do inicio\n");
            printf("2 - Remover do final\n");
            printf("3 - Remover por indice\n");
            printf("4 - Remover por valor\n");
            inicio = 7;
            total = 4;
            break;

        case 5:
            printf("\n--- Outros ---\n");
            printf("1 - Inverter lista\n");
            printf("2 - Ordenar lista\n");
            printf("3 - Mostrar maior valor\n");
            printf("4 - Mostrar menor valor\n");
            printf("5 - Contar ocorrencias de um valor\n");
            printf("6 - Mostrar enderecos dos elementos\n");
            printf("7 - Limpar lista\n");
            inicio = 11;
            total = 7;
            break;

        default:
            printf("Categoria invalida.\n");
            return -1;
    }

    printf("0 - Voltar\n");
    printf("\nEscolha uma opcao: ");
    if (scanf("%d", &opcao) != 1) {
        return 0;
    }

    if (opcao == 0) {
        return -1;
    }

    if (opcao < 1 || opcao > total) {
        printf("Opcao invalida.\n");
        return -1;
    }

    // Converte a opcao do submenu na operacao correspondente.
    return inicio + opcao - 1;
}

int executar(struct lista* l, int opcao) {
    struct elemento* p;
    int valor, idx;

    // As posicoes da lista comecam em zero.
    switch (opcao) {
        case 1:
            printf("Valor: ");
            if (scanf("%d", &valor) != 1) return 0;
            if (inserir_inicio(l, valor) == NULL) {
                printf("Nao foi possivel inserir.\n");
            }
            break;

        case 2:
            printf("Valor: ");
            if (scanf("%d", &valor) != 1) return 0;
            if (lista_append(l, valor) == NULL) {
                printf("Nao foi possivel inserir.\n");
            }
            break;

        case 3:
            printf("Indice e valor: ");
            if (scanf("%d %d", &idx, &valor) != 2) return 0;
            if (inserir_por_indice(l, idx, valor) == NULL) {
                printf("Nao foi possivel inserir.\n");
            }
            break;

        case 4:
            printf("Indice: ");
            if (scanf("%d", &idx) != 1) return 0;
            p = busca_por_indice(l, idx);
            if (p != NULL) {
                printf("Valor encontrado: %d\n", (*p).valor);
            } else {
                printf("Indice invalido.\n");
            }
            break;

        case 5:
            printf("Valor: ");
            if (scanf("%d", &valor) != 1) return 0;
            p = busca_por_valor(l, valor);
            if (p != NULL) {
                printf("Valor encontrado: %d\n", (*p).valor);
            } else {
                printf("Valor nao encontrado.\n");
            }
            break;

        case 6:
            printf("Indice e novo valor: ");
            if (scanf("%d %d", &idx, &valor) != 2) return 0;
            if (alterar_por_indice(l, idx, valor) == 0) {
                printf("Indice invalido.\n");
            }
            break;

        case 7:
            if (remover_inicio(l) == 0) {
                printf("Lista vazia.\n");
            }
            break;

        case 8:
            if (remover_final(l) == 0) {
                printf("Lista vazia.\n");
            }
            break;

        case 9:
            printf("Indice: ");
            if (scanf("%d", &idx) != 1) return 0;
            if (remover_por_indice(l, idx) == 0) {
                printf("Indice invalido.\n");
            }
            break;

        case 10:
            printf("Valor: ");
            if (scanf("%d", &valor) != 1) return 0;
            if (remover_por_valor(l, valor) == 0) {
                printf("Valor nao encontrado.\n");
            }
            break;

        case 11:
            lista_inverter(l);
            break;

        case 12:
            lista_ordenar(l);
            break;

        case 13:
            p = lista_maior(l);
            if (p != NULL) {
                printf("Maior valor: %d\n", (*p).valor);
            } else {
                printf("Lista vazia.\n");
            }
            break;

        case 14:
            p = lista_menor(l);
            if (p != NULL) {
                printf("Menor valor: %d\n", (*p).valor);
            } else {
                printf("Lista vazia.\n");
            }
            break;

        case 15:
            printf("Valor: ");
            if (scanf("%d", &valor) != 1) return 0;
            printf("Ocorrencias: %d\n", lista_contar_valor(l, valor));
            break;

        case 16:
            lista_print(l);
            break;

        case 17:
            liberar_lista(l);
            break;

        default:
            printf("Opcao invalida.\n");
    }

    return 1;
}

int main(void) {
    struct lista l;
    int opcao;

    l.primeiro = NULL;
    l.n = 0;

    for (int valor = 10; valor <= 50; valor += 10) {
        if (lista_append(&l, valor) == NULL) {
            liberar_lista(&l);
            return 1;
        }
    }

    while (1) {
        mostrar_lista(&l);
        opcao = menu();

        if (opcao == 0) {
            break;
        }

        if (opcao > 0 && executar(&l, opcao) == 0) {
            break;
        }
    }

    liberar_lista(&l);
    return 0;
}
