#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main(int argc,char *argv[]){
    int s=system(argv[1]);
    if (s == -1) {
        perror("system");
    }
    else if (WIFEXITED(s)) {
        int code = WEXITSTATUS(s);
        printf("Exit code: %d\n", code);
    }
    else if (WIFSIGNALED(s)) {
        printf("Terminated by signal: %d\n", WTERMSIG(s));
    }
    const char fileName[]="hello.txt";
    int fd=open(fileName,0);
    char data[255];
    ssize_t byte=read(fd,data,sizeof(data));
    fflush(stdout);
    write(STDOUT_FILENO,data,byte);
    // printf("%s",data);
    char newfileName[]="hello2.txt";
    int newfile=open(newfileName,O_CREAT|O_RDWR,0644);
    write(newfile,data,byte);
    close(fd);
    close(newfile);
    return 0;
}
