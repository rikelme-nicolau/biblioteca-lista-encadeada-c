#include <stdio.h>
#include <stdlib.h>

struct elemento {
    struct elemento* proximo;
    int valor;
};

struct lista {
    struct elemento* primeiro;
    int n;
};

struct elemento* nova_lista(int valor) {
    struct elemento* p;
    p = malloc(sizeof(struct elemento));

    if (p == NULL) {
        return NULL;
    }

    (*p).valor = valor;
    (*p).proximo = NULL;
    return p;
}

struct elemento* inserir_inicio(struct lista* l, int valor) {
    struct elemento* p;
    p = nova_lista(valor);

    if (p == NULL) {
        return NULL;
    }

    (*p).proximo = (*l).primeiro;
    (*l).primeiro = p;
    (*l).n += 1;
    return p;
}

struct elemento* busca_por_indice(struct lista* l, int idx) {
    struct elemento* p;

    if (idx < 0 || idx >= (*l).n) {
        return NULL;
    }

    p = (*l).primeiro;
    for (int i = 0; i < idx; i++) {
        p = (*p).proximo;
    }

    return p;
}

struct elemento* inserir_por_indice(struct lista* l, int idx, int valor) {
    struct elemento* p;
    struct elemento* anterior;

    if (idx < 0 || idx > (*l).n) {
        return NULL;
    }

    if (idx == 0) {
        return inserir_inicio(l, valor);
    }

    anterior = busca_por_indice(l, idx - 1);
    p = nova_lista(valor);

    if (p == NULL) {
        return NULL;
    }

    (*p).proximo = (*anterior).proximo;
    (*anterior).proximo = p;
    (*l).n += 1;
    return p;
}

struct elemento* lista_append(struct lista* l, int valor) {
    return inserir_por_indice(l, (*l).n, valor);
}

int remover_inicio(struct lista* l) {
    struct elemento* p;

    if ((*l).primeiro == NULL) {
        return 0;
    }

    p = (*l).primeiro;
    (*l).primeiro = (*p).proximo;
    free(p);
    (*l).n -= 1;
    return 1;
}

int remover_por_indice(struct lista* l, int idx) {
    struct elemento* p;
    struct elemento* anterior;

    if (idx < 0 || idx >= (*l).n) {
        return 0;
    }

    if (idx == 0) {
        return remover_inicio(l);
    }

    anterior = busca_por_indice(l, idx - 1);
    p = (*anterior).proximo;
    (*anterior).proximo = (*p).proximo;
    free(p);
    (*l).n -= 1;
    return 1;
}

int remover_final(struct lista* l) {
    return remover_por_indice(l, (*l).n - 1);
}

void lista_print(struct lista* l) {
    struct elemento* p;
    p = (*l).primeiro;

    while (p != NULL) {
        printf("%p %d %p\n", (void*)p, (*p).valor, (void*)(*p).proximo);
        p = (*p).proximo;
    }
}

void liberar_lista(struct lista* l) {
    while ((*l).primeiro != NULL) {
        remover_inicio(l);
    }
}

struct elemento* busca_por_valor(struct lista* l, int valor) {
    struct elemento* p;
    p = (*l).primeiro;

    while (p != NULL) {
        if ((*p).valor == valor) {
            return p;
        }
        p = (*p).proximo;
    }

    return NULL;
}

int remover_por_valor(struct lista* l, int valor) {
    struct elemento* p;
    struct elemento* anterior;
    p = (*l).primeiro;
    anterior = NULL;

    while (p != NULL) {
        if ((*p).valor == valor) {
            if (anterior == NULL) {
                return remover_inicio(l);
            }

            (*anterior).proximo = (*p).proximo;
            free(p);
            (*l).n -= 1;
            return 1;
        }

        anterior = p;
        p = (*p).proximo;
    }

    return 0;
}

int alterar_por_indice(struct lista* l, int idx, int valor) {
    struct elemento* p;
    p = busca_por_indice(l, idx);

    if (p == NULL) {
        return 0;
    }

    (*p).valor = valor;
    return 1;
}

int lista_vazia(struct lista* l) {
    return (*l).primeiro == NULL;
}

int lista_tamanho(struct lista* l) {
    return (*l).n;
}

void lista_inverter(struct lista* l) {
    struct elemento* p;
    struct elemento* anterior;
    struct elemento* proximo;

    p = (*l).primeiro;
    anterior = NULL;

    while (p != NULL) {
        proximo = (*p).proximo;
        (*p).proximo = anterior;
        anterior = p;
        p = proximo;
    }

    (*l).primeiro = anterior;
}

void lista_ordenar(struct lista* l) {
    struct elemento* p;
    struct elemento* q;
    int aux;

    p = (*l).primeiro;
    while (p != NULL) {
        q = (*p).proximo;

        while (q != NULL) {
            if ((*p).valor > (*q).valor) {
                aux = (*p).valor;
                (*p).valor = (*q).valor;
                (*q).valor = aux;
            }
            q = (*q).proximo;
        }

        p = (*p).proximo;
    }
}

struct elemento* lista_maior(struct lista* l) {
    struct elemento* p;
    struct elemento* maior;
    p = (*l).primeiro;
    maior = p;

    while (p != NULL) {
        if ((*p).valor > (*maior).valor) {
            maior = p;
        }
        p = (*p).proximo;
    }

    return maior;
}

struct elemento* lista_menor(struct lista* l) {
    struct elemento* p;
    struct elemento* menor;
    p = (*l).primeiro;
    menor = p;

    while (p != NULL) {
        if ((*p).valor < (*menor).valor) {
            menor = p;
        }
        p = (*p).proximo;
    }

    return menor;
}

int lista_contar_valor(struct lista* l, int valor) {
    struct elemento* p;
    int cont = 0;
    p = (*l).primeiro;

    while (p != NULL) {
        if ((*p).valor == valor) {
            cont += 1;
        }
        p = (*p).proximo;
    }

    return cont;
}
