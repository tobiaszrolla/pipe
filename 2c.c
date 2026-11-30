#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_ARGS 20

void spawn_proc(int in_fd, int out_fd, char **cmd) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        if (in_fd != STDIN_FILENO)
            dup2(in_fd, STDIN_FILENO);

        if (out_fd != STDOUT_FILENO)
            dup2(out_fd, STDOUT_FILENO);

        if (in_fd != STDIN_FILENO)
            close(in_fd);

        if (out_fd != STDOUT_FILENO)
            close(out_fd);

        execvp(cmd[0], cmd);
        perror("execvp");
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Użycie: %s <cmd1> [arg...] . <cmd2> ...\n", argv[0]);
        return 1;
    }

    char *cmd[MAX_ARGS];
    int arg_idx = 0;
    int input_fd = STDIN_FILENO;

    for (int i = 1; i < argc; i++) {
        int separator = strcmp(argv[i], "|") == 0;
        int last = i == argc - 1;

        if (!separator) {
            if (arg_idx >= MAX_ARGS - 1) {
                fprintf(stderr, "Za dużo argumentów\n");
                return 1;
            }

            cmd[arg_idx++] = argv[i];
        }

        if (separator || last) {
            if (arg_idx == 0) {
                fprintf(stderr, "Pusta komenda\n");
                return 1;
            }

            cmd[arg_idx] = NULL;

            int pipe_fd[2];
            int out_fd = STDOUT_FILENO;

            if (separator) {
                if (pipe(pipe_fd) == -1) {
                    perror("pipe");
                    return 1;
                }

                out_fd = pipe_fd[1];
            }

            spawn_proc(input_fd, out_fd, cmd);

            if (input_fd != STDIN_FILENO)
                close(input_fd);

            if (separator) {
                close(pipe_fd[1]);
                input_fd = pipe_fd[0];
            }

            arg_idx = 0;
        }
    }

    while (wait(NULL) > 0);

    return 0;
}
