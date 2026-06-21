SO — Laboratório #6: Entradas/Saídas em Unix

Repositório da disciplina de Sistemas Operativos (FCN/UAN), referente ao Laboratório #6 — Introdução às Entradas/Saídas em Unix.

Autor: Honório Zola
Data: Junho de 2026

Objectivos


Familiarização com os mecanismos de E/S em Unix: open, read, write, close.
Redirecção de E/S com dup.
Comunicação entre processos com pipe e fork.


Estrutura do repositório

.
├── open-write/
│   └── open-write.c        # Escrita básica num ficheiro
├── open-read/
│   └── open-read.c         # Leitura integral de um ficheiro (ciclo while)
├── redir/
│   └── redir.c              # Redirecção de saída com dup
├── mycp/
│   └── mycp.c               # Comando mycp <origem> <destino>
├── pipe/
│   └── mypipe.c             # Comunicação emissor/receptor com pipe + fork
└── docs/
    └── Memorando_Lab6.docx  # Relatório/memorando do laboratório


Nota: ajusta os nomes das pastas acima conforme a organização real que usaste no repositório.



Compilação e execução

Todos os programas foram desenvolvidos e testados em ambiente WSL2 / Ubuntu, com gcc e as flags -g -Wall -std=c99.

1. Acesso a ficheiros (open-write / open-read)

bashgcc -g -Wall -std=c99 open-write.c -o open-write
gcc -g -Wall -std=c99 open-read.c -o open-read

./open-write     # cria test.txt com "Hello World!"
./open-read      # lê e imprime o conteúdo de test.txt

2. Redirecção com dup (redir)

bashgcc -g -Wall -std=c99 redir.c -o redir
./redir
cat test.txt     # a mensagem foi redireccionada para o ficheiro

3. Comando mycp

bashgcc -g -Wall -std=c99 mycp.c -o mycp
./mycp <ficheiro_origem> <ficheiro_destino>

# exemplo:
./mycp test.txt copia.txt
diff test.txt copia.txt    # sem diferenças = cópia correcta

4. Pipes — emissor/receptor (mypipe)

bashgcc -g -Wall -std=c99 mypipe.c -o mypipe

# modo interactivo (Ctrl+D para terminar):
./mypipe

# modo não-interactivo, para testes reprodutíveis:
echo "ola mundo" | ./mypipe

Conceitos-chave implementados


Leitura integral de ficheiros: uso de um ciclo while (read(...) > 0) em vez de uma única chamada a read, com write(fd, buffer, n) em vez de printf("%s", buffer) — seguro tanto para texto como para dados binários, já que read() não garante terminador '\0'.
Redirecção via dup: close(1) seguido de dup(fd) faz com que o descritor 1 (STDOUT) passe a apontar para o ficheiro aberto em fd.
Pipes + fork: o pipe é criado antes do fork(), para que ambos os processos resultantes herdem os mesmos descritores; cada processo fecha a extremidade do pipe que não utiliza (boa prática de segurança e correcção).


Relatório

O memorando completo do laboratório (introdução, experiências realizadas, desafios, referências) está disponível em
