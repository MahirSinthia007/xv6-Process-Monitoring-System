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
        fprintf(2, "Usage: psfilter <state>\n");
        printf("States: 1 - USED, 2 - SLEEPING, 3 - RUNNABLE, 4 - RUNNING, 5 - ZOMBIE\n");
        exit(1);

    }

    int state = parse_int(argv[1]);
    if (state < 1 || state > 5){
        printf("Error: Invalid process state.\n");
        exit(1);
    }
    int count = 0;
    count = psfilter(state);

    if(count == -1){
        printf("Invalid state.\n");
        exit(1);
    }


    if(count == 0){
    printf("No matching processes found.\n");
}

    printf("Total matching processes: %d\n", count);

    exit(0);
}
