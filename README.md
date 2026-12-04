# Sistema de Cadastro de Livros em C
 
Projeto final da disciplina: um cadastro de livros com menu no terminal.
 
## Funcionalidades
- Cadastrar livro (não aceita código repetido)
- Listar todos os livros
- Buscar livro pelo código
- Editar livro
- Remover livro
 
## Dados de cada livro
| Campo  | Tipo         |
|--------|--------------|
| codigo | `int`        |
| titulo | `char[100]`  |
| autor  | `char[60]`   |
| ano    | `int`        |
| preco  | `float`      |
 
## Como compilar e rodar
É preciso ter o `gcc` instalado.
 
    gcc ProjFinal.c -o ProjFinal -Wall
 
No Windows (PowerShell):
 
    .\ProjFinal.exe
 
No Linux ou Mac:
 
    ./ProjFinal
 
## Como usar
Digite o número da opção e aperte Enter:
 
    1 - Cadastrar
    2 - Listar
    3 - Buscar
    4 - Editar
    5 - Remover
    0 - Sair
 
No preço, use ponto (exemplo: `29.90`).
 
## Conceitos usados
Condicionais, laços, funções, strings, ponteiros, `struct` e alocação
dinâmica (`malloc`, `realloc` e `free`). O vetor começa com 5 posições
e dobra de tamanho quando enche.
 
## Limitação
Os livros ficam só na memória: ao sair do programa, os dados são perdidos.
 
