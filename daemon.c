#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<sys/time.h>
#include<stdlib.h>
#include<fcntl.h>
#include<sys/stat.h>
void dae(){
    pid_t pid = fork();
    if(pid >0){
        exit(0);
    }
    if(pid<0){
        exit(1);
    }
    if(pid == 0){
        setsid();
        pid = fork();
        if(pid >0){
            exit(0);
        }
        if(pid<0){
            exit(1);
        }

        umask(0);
        chdir("/");

        long max_fd = sysconf(_SC_OPEN_MAX);
        for(long fd = 0; fd < max_fd ;fd++){
            close(fd);
        }

        int black_hole = open("/dev/null", O_RDWR);
        dup2(black_hole , 1);
        dup2(black_hole , 2);
    }
}
int main(){
    dae();  
     while(1){
        sleep(1);
     }
}