#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFOR_SIZE 100
void send_string(int fd, char* str){
	size_t len = strlen(str) + 1;
	write(fd, &len, sizeof(len));
	write(fd,str,len);
}
void read_string(int fd, char* buffor){
	size_t len;
	read(fd, &len, sizeof(len));
	read(fd, buffor, len);
}
int main(int argc, char* argv[]){
	int fd[2];
	pid_t pid;
	
	if(pipe(fd) == -1){
		perror("Blad pipe");
		exit(EXIT_FAILURE);
	}
	
	pid = fork();
	if(pid == -1){
		perror("Blad fork");
		exit(EXIT_FAILURE);
	}
	else if(pid == 0){
		close(fd[1]);

		char command[BUFFOR_SIZE];
		char option[BUFFOR_SIZE];
		char target[BUFFOR_SIZE];

		read_string(fd[0], command);
		read_string(fd[0], option);
		read_string(fd[0], target);

		close(fd[0]);
		execlp(command, command, option, target, (char *)NULL);
		
		exit(EXIT_SUCCESS);
	}
	else{
		close(fd[0]);
		send_string(fd[1], argv[1]);
		send_string(fd[1], argv[2]);
		send_string(fd[1], argv[3]);

		close(fd[1]);
		waitpid(pid,NULL,0);
	}
	return 0;
}
