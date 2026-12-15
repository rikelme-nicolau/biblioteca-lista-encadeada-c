# Biblioteca de Lista Encadeada em C

Biblioteca de lista simplesmente encadeada desenvolvida em C para armazenar e manipular números inteiros. A implementação utiliza alocação dinâmica de memória, ponteiros e estruturas (`struct`).

O projeto foi desenvolvido para a disciplina de Programação Avançada e disponibiliza 20 funções reutilizáveis, além de um programa interativo para demonstrar seu funcionamento.

## Arquivos do projeto

| Arquivo | Descrição |
| --- | --- |
| `lista.c` | Implementação das estruturas e das funções da biblioteca. |
| `main.c` | Programa interativo para testar as operações da lista. |
| `README.md` | Documentação do projeto. |

## Estruturas de dados

### Elemento

```c
struct elemento {
    struct elemento* proximo;
    int valor;
};
```

- `proximo`: ponteiro para o próximo elemento da lista.
- `valor`: número inteiro armazenado no elemento.

O último elemento aponta para `NULL`.

### Lista

```c
struct lista {
    struct elemento* primeiro;
    int n;
};
```

- `primeiro`: ponteiro para o primeiro elemento da lista.
- `n`: quantidade de elementos armazenados.

Uma lista com três elementos pode ser representada da seguinte maneira:

```text
primeiro
    |
    v
  [10] ---> [20] ---> [30] ---> NULL

n = 3
```

## Inicialização

Uma lista vazia deve ser inicializada antes da utilização das funções:

```c
struct lista l;

l.primeiro = NULL;
l.n = 0;
```

As funções que recebem `struct lista* l` esperam o endereço de uma lista já inicializada. Os índices começam em zero e os valores podem ser repetidos.

## Documentação das funções

Nas tabelas, `l` representa um ponteiro para a lista, `idx` representa o índice e `valor` representa um número inteiro.

### Criação e inserção

| Função e parâmetros | Retorno | Descrição |
| --- | --- | --- |
| `nova_lista(int valor)` | `struct elemento*` | Aloca um elemento isolado, inicializa seu valor e define seu próximo elemento como `NULL`. Retorna `NULL` se a alocação falhar. |
| `inserir_inicio(struct lista* l, int valor)` | `struct elemento*` | Insere um elemento no início da lista. Retorna o elemento inserido ou `NULL` em caso de falha. |
| `lista_append(struct lista* l, int valor)` | `struct elemento*` | Insere um elemento no final da lista. Retorna o elemento inserido ou `NULL` em caso de falha. |
| `inserir_por_indice(struct lista* l, int idx, int valor)` | `struct elemento*` | Insere um elemento na posição indicada. Retorna `NULL` se o índice for inválido ou a alocação falhar; caso contrário, retorna o elemento inserido. |

Os índices válidos para inserção vão de `0` até `n`, inclusive.

### Busca e consulta

| Função e parâmetros | Retorno | Descrição |
| --- | --- | --- |
| `busca_por_indice(struct lista* l, int idx)` | `struct elemento*` | Retorna o elemento na posição indicada ou `NULL` caso o índice seja inválido. |
| `busca_por_valor(struct lista* l, int valor)` | `struct elemento*` | Retorna a primeira ocorrência do valor informado ou `NULL` caso não seja encontrado. |
| `lista_vazia(struct lista* l)` | `int` | Retorna `1` se a lista estiver vazia ou `0` caso contrário. |
| `lista_tamanho(struct lista* l)` | `int` | Retorna a quantidade de elementos armazenados. |
| `lista_maior(struct lista* l)` | `struct elemento*` | Retorna o primeiro elemento com o maior valor ou `NULL` se a lista estiver vazia. |
| `lista_menor(struct lista* l)` | `struct elemento*` | Retorna o primeiro elemento com o menor valor ou `NULL` se a lista estiver vazia. |
| `lista_contar_valor(struct lista* l, int valor)` | `int` | Retorna quantas vezes o valor aparece na lista. |

### Alteração

| Função e parâmetros | Retorno | Descrição |
| --- | --- | --- |
| `alterar_por_indice(struct lista* l, int idx, int valor)` | `int` | Substitui o valor do elemento na posição indicada. Retorna `1` em caso de sucesso ou `0` se o índice for inválido. |

### Remoção

| Função e parâmetros | Retorno | Descrição |
| --- | --- | --- |
| `remover_inicio(struct lista* l)` | `int` | Remove o primeiro elemento. |
| `remover_final(struct lista* l)` | `int` | Remove o último elemento. |
| `remover_por_indice(struct lista* l, int idx)` | `int` | Remove o elemento na posição indicada. |
| `remover_por_valor(struct lista* l, int valor)` | `int` | Remove a primeira ocorrência do valor informado. |

Todas as funções de remoção retornam `1` quando a operação é realizada e `0` quando não é possível realizá-la. A memória do elemento removido é liberada.

### Operações complementares

| Função e parâmetros | Retorno | Descrição |
| --- | --- | --- |
| `lista_inverter(struct lista* l)` | `void` | Inverte a ordem dos elementos, modificando seus ponteiros. |
| `lista_ordenar(struct lista* l)` | `void` | Organiza os valores em ordem crescente, trocando os valores entre os elementos sem alterar seus endereços. |
| `lista_print(struct lista* l)` | `void` | Imprime, para cada elemento, seu endereço de memória, seu valor e o endereço do próximo elemento. |
| `liberar_lista(struct lista* l)` | `void` | Libera todos os elementos, deixando a lista vazia e com quantidade igual a zero. |

## Complexidade das operações

Considerando `n` como a quantidade de elementos, as complexidades de tempo no pior caso são:

| Complexidade | Operações |
| --- | --- |
| O(1) | `nova_lista`, `inserir_inicio`, `remover_inicio`, `lista_vazia`, `lista_tamanho` |
| O(n) | `lista_append`, `inserir_por_indice`, `busca_por_indice`, `busca_por_valor`, `alterar_por_indice`, `remover_final`, `remover_por_indice`, `remover_por_valor`, `lista_inverter`, `lista_maior`, `lista_menor`, `lista_contar_valor`, `lista_print`, `liberar_lista` |
| O(n²) | `lista_ordenar` |

A lista ocupa O(n) de memória.

## Exemplo de utilização

A biblioteca pode ser utilizada em outros programas C. Nesta versão, o arquivo `lista.c` é incluído diretamente no programa.

```c
#include <stdio.h>
#include "lista.c"

int main(void) {
    struct lista l;
    struct elemento* p;

    l.primeiro = NULL;
    l.n = 0;

    if (inserir_inicio(&l, 10) == NULL ||
        lista_append(&l, 30) == NULL ||
        inserir_por_indice(&l, 1, 20) == NULL) {
        liberar_lista(&l);
        return 1;
    }

    p = busca_por_indice(&l, 1);

    if (p != NULL) {
        printf("Valor encontrado: %d\n", (*p).valor);
    }

    printf("Quantidade: %d\n", lista_tamanho(&l));

    liberar_lista(&l);

    return 0;
}
```

Saída esperada:

```text
Valor encontrado: 20
Quantidade: 3
```

## Compilação e execução

### Requisitos

- Compilador C com suporte ao padrão C99, como GCC.
- Os arquivos `main.c` e `lista.c` devem estar no mesmo diretório.

No terminal, execute:

```bash
gcc -std=c99 -Wall -Wextra main.c -o programa
./programa
```

Não é necessário adicionar `lista.c` ao comando de compilação, pois ele já está incluído em `main.c`.

## Programa de demonstração

O programa inicia com cinco valores e apresenta um menu dividido em categorias:

```text
========== LISTA ENCADEADA ==========
Lista atual: 10 20 30 40 50
Quantidade: 5

1 - Inserir
2 - Buscar
3 - Alterar
4 - Remover
5 - Outros
0 - Sair

Escolha uma categoria:
```

Cada categoria permite acessar as operações correspondentes. A lista e sua quantidade são atualizadas após cada operação. A opção 0 retorna ao menu principal quando estiver em um submenu e encerra o programa quando estiver no menu principal.

## Gerenciamento de memória

A biblioteca utiliza alocação dinâmica de memória para criar e remover elementos durante a execução do programa.

- **Alocação:** a função `nova_lista()` utiliza `malloc(sizeof(struct elemento))` para reservar memória para um novo elemento.
- **Remoção:** as funções de remoção reorganizam os ponteiros da lista, liberam a memória do elemento removido com `free()` e diminuem a quantidade de elementos.
- **Liberação completa:** a função `liberar_lista()` chama `remover_inicio()` repetidamente até que todos os elementos sejam liberados. Ao final, `primeiro` aponta para `NULL` e `n` é igual a zero.

Esse gerenciamento permite que a lista cresça ou diminua durante a execução e evita que os elementos permaneçam alocados desnecessariamente após sua remoção.
