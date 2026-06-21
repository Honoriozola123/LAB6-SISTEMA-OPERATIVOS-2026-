#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_SIZE 256

int main(int argc, char *argv[])
{ if (argc != 3) {
      printf("Uso: %s <ficheiro_origem> <ficheiro_destino>\n", argv[0]);
      return -1;
   }
   int fd = open(argv[1], O_RDONLY);
   if (fd < 0){
      printf("open error: %s\n", strerror(errno));
      return -1;
   }

   int fd_out = open(argv[2], O_CREAT | O_TRUNC | O_WRONLY, S_IRUSR | S_IWUSR);
   if (fd_out < 0){
      printf("open error: %s\n", strerror(errno));
      return -1;
   }

   char buffer[MAX_SIZE];
   int bytes_read = read(fd, buffer, MAX_SIZE);

   while (bytes_read > 0) {
      write(fd_out, buffer, bytes_read);
      bytes_read = read(fd, buffer, MAX_SIZE);
   }

   close(fd);
   close(fd_out);

   return 0;
}
