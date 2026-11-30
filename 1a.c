#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFOR_SIZE 100

int main(){	
	int fd[2];
	pid_t pid;
	char bufor[BUFFOR_SIZE];

	if(pipe(fd) == -1) {
		return -1;
	}
	pid = fork();

	if(pid == 0) {
		close(fd[1]);

		int n = read(fd[0], bufor, sizeof(bufor));

		if(n < 0) {
			exit(EXIT_FAILURE);
		}
		bufor[n] = '\0';
		printf("[Dziecko %d] Odczytalo: %s\n", getpid(), bufor);

		close(fd[0]);
		exit(EXIT_SUCCESS);
	}
	else {
		close(fd[0]);
		fgets(bufor, sizeof(bufor), stdin);

		if(write(fd[1], bufor, strlen(bufor)) < 0) {
			perror("Blad write (rodzic)");
		}
		close(fd[1]);

		if (waitpid(pid, NULL, 0) == -1) {
			perror("blad waitpid");
			exit(EXIT_FAILURE);
		}
	}
	return 0;

}
