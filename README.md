# Sistema de Semana Universitária

Trabalho de Estrutura de Dados (UECE, 2026.2), escrito em C.

## Compilação e execução

Requisitos: Linux com `gcc` e `make`.

```bash
make clean
make
./bin/eventos < testes/t01.in
```

Para conferir um teste com a saída esperada:

```bash
./bin/eventos < testes/t01.in | diff - testes/t01.out
```

Se nada for exibido pelo `diff`, o teste passou.

## Comandos

```
CRIAR a c titulo
INSCREVER a m nome
CANCELAR a m
AUMENTAR a d
BUSCAR a
INSCRITOS a
ESPERA a
LISTAR
ARVORE
HISTORICO
RELATORIO
FIM
```

## Limitações conhecidas

- A validação de parâmetros é incompleta: argumentos excedentes e valores como `2abc` são aceitos.
- Linhas de entrada são lidas em um buffer de 100 caracteres.
- Não há proteção contra estouro de inteiros.
- O `Makefile` não cria a pasta `bin/` nem especifica o padrão C11.
- Não há remoção de atividades nem persistência de dados.