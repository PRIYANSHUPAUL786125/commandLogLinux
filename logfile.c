#include <stdio.h>
#include<stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
int main(int argc,char *argv[]){
    if(argc<4){
        fprintf(stderr, "usage: %s <exit_code> <cwd> <command>\n", argv[0]);
        return 1;
    }
    time_t timer;
    char buffer[26];
    struct tm* tm_info;

    timer = time(NULL);
    tm_info = localtime(&timer);

    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    // puts(buffer);
char *home = getenv("HOME");
if (home == NULL) {
    perror("HOME");
    return 1;
}

char fileName[512];
snprintf(fileName, sizeof(fileName), "%s/commands.log", home);
    int fd=open(fileName,O_WRONLY | O_CREAT | O_APPEND,0644);
    char logEntry[1024];

int len = snprintf(logEntry, sizeof(logEntry),
    "[%s] | cwd=%s | exit=%s | command=%s\n",
    buffer, argv[2], argv[1], argv[3]);
    if (fd == -1) {
    perror("open");
    return 1;
}

ssize_t written = write(fd, logEntry, len);

if (written == -1) {
    perror("write");
    close(fd);
    return 1;
}

close(fd);
    return 0;
}
