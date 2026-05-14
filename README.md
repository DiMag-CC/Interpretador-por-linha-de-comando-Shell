# Shell - Interpretador por Linha de Comando

## Sistema Operacional
Ubuntu 24 (WSL2 - Windows Subsystem for Linux)

## Arquivos

- **main.c** — Contém o loop principal do shell, leitura de comandos e modo batch.
- **functions.c** — Contém todas as funções de execução. Também define as variáveis globais.
- **functions.h** — Header com includes, definição da struct, declarações das variáveis globais e protótipos de todas as funções.

## Como Compilar

```bash
make
```

Ou manualmente:

```bash
gcc main.c functions.c -o shell
```

## Como Executar

### Modo interativo
```bash
./shell
```

O shell exibe o prompt `user@HostName:dir$` e aguarda comandos do usuário.

### Modo batch
```bash
./shell arquivo.txt
```

O shell lê e executa os comandos do arquivo linha por linha, imprimindo cada comando antes de executar. O arquivo deve ter extensão `.txt`.

## Como Testar

### Comandos básicos
```bash
myPrompt seq> ls
myPrompt seq> date
myPrompt seq> pwd
myPrompt seq> echo hello world
myPrompt seq> exit
```

### Múltiplos comandos com ponto e vírgula
```bash
myPrompt seq> ls ; date ; pwd
```

### Redirecionamento
```bash
myPrompt seq> date > saida.txt
myPrompt seq> cat saida.txt
myPrompt seq> ls >> saida.txt
myPrompt seq> cat < saida.txt
```

### Pipe
```bash
myPrompt seq> ls | sort
myPrompt seq> ls -la | sort -k 5n
```

### Mudar de diretório
```bash
myPrompt seq> cd ..
myPrompt seq> cd /tmp
```

### Estilo de execução
```bash
myPrompt seq> style parallel
myPrompt par> ls ; date ; pwd
myPrompt par> style sequential
myPrompt seq> ls ; date ; pwd
```

### Background e fg
```bash
myPrompt seq> sleep 10 &
myPrompt seq> ls
myPrompt seq> fg 1
```

### Modo batch
```bash
./shell teste.txt
```

### Erros tratados
```bash
./shell teste.txt extra   # erro: argumentos demais
./shell teste.xxx         # erro: extensão inválida
./shell naoexiste.txt     # erro: arquivo não encontrado
myPrompt seq> fg 99       # erro: job não encontrado
myPrompt seq> fg abc      # erro: id no formato incorreto
```

## Makefile

| Target | Descrição |
|--------|-----------|
| `make` ou `make all` | Compila o projeto |
| `make run` | Compila e executa o shell |
| `make clean` | Remove o binário compilado |