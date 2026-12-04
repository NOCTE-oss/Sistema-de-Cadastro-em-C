/*
 * Projeto Final: Sistema de Cadastro em C
 * Tema: Cadastro de Livros
 *
 * Integrantes:
 *   - Enzo Ferreira
 *   - David Machado
 *   - Joao Gabriel
 *   - Ryan Fukuda
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Livro {
    int codigo;
    char titulo[100];
    char autor[60];
    int ano;
    float preco;
};


struct Livro *ampliar_vetor(struct Livro *livros, int *capacidade);
void cadastrar_livro(struct Livro *livros, int *quantidade);
void listar_livros(struct Livro *livros, int quantidade);
void buscar_livro(struct Livro *livros, int quantidade);
void editar_livro(struct Livro *livros, int quantidade);
void remover_livro(struct Livro *livros, int *quantidade);

int main() {

    struct Livro *livros;
    struct Livro *temp;
    int quantidade = 0;
    int capacidade = 5;
    int opcao;
    int caractere;

    livros = malloc(capacidade * sizeof *livros);
    if (livros == NULL) {
        printf("Sem memoria!\n");
        return 1;
    }

    do {
        printf("\n--- Cadastro de livros ---\n");
        printf("1 - Cadastrar\n");
        printf("2 - Listar\n");
        printf("3 - Buscar\n");
        printf("4 - Editar\n");
        printf("5 - Remover\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            if (feof(stdin)) {
                printf("\nEntrada encerrada.\n");
                break;
            }
            printf("Opcao invalida. Digite um numero.\n");
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            continue;
        }
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }

        switch (opcao) {
            case 1:
                if (quantidade == capacidade) {
                    temp = ampliar_vetor(livros, &capacidade);
                    if (temp == NULL) {
                        printf("Nao foi possivel ampliar a memoria.\n");
                        break;
                    }
                    livros = temp;
                }
                cadastrar_livro(livros, &quantidade);
                break;
            case 2:
                listar_livros(livros, quantidade);
                break;
            case 3:
                buscar_livro(livros, quantidade);
                break;
            case 4:
                editar_livro(livros, quantidade);
                break;
            case 5:
                remover_livro(livros, &quantidade);
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    free(livros);
    return 0;
}


struct Livro *ampliar_vetor(struct Livro *livros, int *capacidade) {
    int nova_capacidade = *capacidade * 2;
    struct Livro *temp = realloc(livros, nova_capacidade * sizeof *livros);

    if (temp == NULL) {
        return NULL;
    }

    *capacidade = nova_capacidade;
    return temp;
}

void cadastrar_livro(struct Livro *livros, int *quantidade) {
    struct Livro novo;
    int i, tam;

    printf("\n--- Cadastrar livro ---\n");

    printf("Codigo: ");
    while (scanf("%d", &novo.codigo) != 1 || novo.codigo <= 0) {
        printf("Codigo invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    
    for (i = 0; i < *quantidade; i++) {
        if (livros[i].codigo == novo.codigo) {
            printf("Ja existe um livro com esse codigo.\n");
            return;
        }
    }

    printf("Titulo: ");
    fgets(novo.titulo, 100, stdin);
    tam = strlen(novo.titulo);
    if (tam > 0 && novo.titulo[tam - 1] == '\n') {
        novo.titulo[tam - 1] = '\0';
    }

    printf("Autor: ");
    fgets(novo.autor, 60, stdin);
    tam = strlen(novo.autor);
    if (tam > 0 && novo.autor[tam - 1] == '\n') {
        novo.autor[tam - 1] = '\0';
    }

    printf("Ano: ");
    while (scanf("%d", &novo.ano) != 1 || novo.ano <= 0) {
        printf("Ano invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    printf("Preco: ");
    while (scanf("%f", &novo.preco) != 1 || novo.preco < 0) {
        printf("Preco invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    livros[*quantidade] = novo;
    (*quantidade)++;

    printf("Livro cadastrado!\n");
}


void listar_livros(struct Livro *livros, int quantidade) {
    int i;

    printf("\n--- Lista de livros ---\n");

    if (quantidade == 0) {
        printf("Nenhum livro cadastrado.\n");
    }

    for (i = 0; i < quantidade; i++) {
        printf("\nCodigo: %d\n", livros[i].codigo);
        printf("Titulo: %s\n", livros[i].titulo);
        printf("Autor: %s\n", livros[i].autor);
        printf("Ano: %d\n", livros[i].ano);
        printf("Preco: %.2f\n", livros[i].preco);
    }
}

/* Procura um livro pelo codigo e mostra seus dados */
void buscar_livro(struct Livro *livros, int quantidade) {
    int codigo, i;
    int achou = 0;

    printf("\n--- Buscar livro ---\n");

    printf("Codigo: ");
    while (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    for (i = 0; i < quantidade; i++) {
        if (livros[i].codigo == codigo) {
            printf("\nCodigo: %d\n", livros[i].codigo);
            printf("Titulo: %s\n", livros[i].titulo);
            printf("Autor: %s\n", livros[i].autor);
            printf("Ano: %d\n", livros[i].ano);
            printf("Preco: %.2f\n", livros[i].preco);
            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Livro nao encontrado.\n");
    }
}


void editar_livro(struct Livro *livros, int quantidade) {
    int codigo, i, tam;
    int pos = -1;

    printf("\n--- Editar livro ---\n");

    printf("Codigo: ");
    while (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    for (i = 0; i < quantidade; i++) {
        if (livros[i].codigo == codigo) {
            pos = i;
        }
    }

    if (pos == -1) {
        printf("Livro nao encontrado.\n");
        return;
    }

    printf("Novo titulo: ");
    fgets(livros[pos].titulo, 100, stdin);
    tam = strlen(livros[pos].titulo);
    if (tam > 0 && livros[pos].titulo[tam - 1] == '\n') {
        livros[pos].titulo[tam - 1] = '\0';
    }

    printf("Novo autor: ");
    fgets(livros[pos].autor, 60, stdin);
    tam = strlen(livros[pos].autor);
    if (tam > 0 && livros[pos].autor[tam - 1] == '\n') {
        livros[pos].autor[tam - 1] = '\0';
    }

    printf("Novo ano: ");
    while (scanf("%d", &livros[pos].ano) != 1 || livros[pos].ano <= 0) {
        printf("Ano invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    printf("Novo preco: ");
    while (scanf("%f", &livros[pos].preco) != 1 || livros[pos].preco < 0) {
        printf("Preco invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    printf("Livro editado!\n");
}


void remover_livro(struct Livro *livros, int *quantidade) {
    int codigo, i;
    int pos = -1;

    printf("\nRemover livro\n");

    printf("Codigo: ");
    while (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido. Digite de novo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    for (i = 0; i < *quantidade; i++) {
        if (livros[i].codigo == codigo) {
            pos = i;
        }
    }

    if (pos == -1) {
        printf("Livro nao encontrado.\n");
        return;
    }

    for (i = pos; i < *quantidade - 1; i++) {
        livros[i] = livros[i + 1];
    }
    (*quantidade)--;

    printf("Livro removido!\n");
}

