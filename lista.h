#ifndef LISTA_H
#define LISTA_H

struct elemento {
    struct elemento* proximo;
    int valor;
};

struct lista {
    struct elemento* primeiro;
    int n;
};

struct elemento* nova_lista(int valor);
struct elemento* inserir_inicio(struct lista* l, int valor);
struct elemento* busca_por_indice(struct lista* l, int idx);
struct elemento* inserir_por_indice(struct lista* l, int idx, int valor);
struct elemento* lista_append(struct lista* l, int valor);
int remover_inicio(struct lista* l);
int remover_por_indice(struct lista* l, int idx);
int remover_final(struct lista* l);
void lista_print(struct lista* l);
void liberar_lista(struct lista* l);
struct elemento* busca_por_valor(struct lista* l, int valor);
int remover_por_valor(struct lista* l, int valor);
int alterar_por_indice(struct lista* l, int idx, int valor);
int lista_vazia(struct lista* l);
int lista_tamanho(struct lista* l);
void lista_inverter(struct lista* l);
void lista_ordenar(struct lista* l);
struct elemento* lista_maior(struct lista* l);
struct elemento* lista_menor(struct lista* l);
int lista_contar_valor(struct lista* l, int valor);

#endif
