#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#define LEITURA 0
#define ESCRITA 1
#define BUF_SIZE 512

int main(int argc, char *argv[])
{
   char buffer[BUF_SIZE];
   int pipe_A[2];
   int n;

   if (pipe(pipe_A) < 0) {
      printf("Erro ao criar pipe: %s\n", strerror(errno));
      return -1;
   }

   pid_t pid = fork();
   if (pid < 0) {
      printf("Erro no fork: %s\n", strerror(errno));
      return -1;
   }

   if (pid == 0) {
      // FILHO = receptor
      close(pipe_A[ESCRITA]);   // não vai escrever, só ler

      n = read(pipe_A[LEITURA], buffer, BUF_SIZE);
      while (n > 0) {
         write(1, buffer, n);          // escreve no ecrã o que recebeu
         n = read(pipe_A[LEITURA], buffer, BUF_SIZE);
      }

      close(pipe_A[LEITURA]);
   }
   else {
      // PAI = emissor
      close(pipe_A[LEITURA]);   // não vai ler, só escrever

      n = read(0, buffer, BUF_SIZE);    // lê do teclado
      while (n > 0) {
         write(pipe_A[ESCRITA], buffer, n);   // escreve no pipe
         n = read(0, buffer, BUF_SIZE);
      }

      close(pipe_A[ESCRITA]);
   }

   return 0;
}
