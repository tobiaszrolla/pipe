#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        fprintf(stderr, "Uzycie: %s program1 program2\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd[2];

    if (pipe(fd) == -1) {
        perror("Blad pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid1 = fork();

    if (pid1 == -1) {
        perror("Blad fork");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);

        execlp(argv[1], argv[1], (char *)NULL);

        exit(EXIT_SUCCESS);
    }

    pid_t pid2 = fork();

    if (pid2 == -1) {
        perror("Blad fork");
        exit(EXIT_FAILURE);
    }

    if (pid2 == 0) {

        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        execlp(argv[2], argv[2], (char *)NULL);

        exit(EXIT_SUCCESS);
    }


    close(fd[0]);
    close(fd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    return 0;
}

