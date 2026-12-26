#include "kernel/syscall.h"
#include "kernel/types.h"
#include "user/user.h"

static int parse_int(char *s){
    int v=0;
    int INT_MAX = 2147483647;

    if (*s=='\0'){
        return -1;
    }

    for (;*s != '\0';s++){
        if (*s <'0' || *s>'9'){
            return -1;

        }

        int digit = *s - '0';
        if (v > (INT_MAX - digit)/10){
            return -1;
        }
        v = v*10 + digit;
    }

    return v;   

}

int main(int argc, char *argv[]){

    if (argc >=3 || argc <2){
        fprintf(2, "Usage: psinfo <pid>\n");
        exit(1);

    }

    int pid = parse_int(argv[1]);
    if(pid <= 0){
       printf("Error: Invalid PID.\n");
       exit(1);
    }
    if(psinfo(pid) == -1){
        printf("Error: Process not found.\n");
        exit(1);
    }

    exit(0);
}