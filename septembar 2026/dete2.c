#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ctype.h> //rad sa karakterima, fja isdigit da proveri da li se rec sastoji od cifara
#include <sys/types.h> //za pid_t npr 
#include <sys/ipc.h> //za ipc_creat za red podataka
#include <sys/msg.h> //za fje reda poruka msgsnd, msgctl, msgget
#include <unistd.h> //za fork execl

#define KEY 20202

struct poruka
{
    long tip;
    int broj;
};

int main(){
    int msqid=msgget(KEY, 0666);
    if(msqid==-1){
        exit(1);
    }
    struct poruka buf;
    int zbir=0;
    FILE *f=fopen("rez.txt", "w");
    if (f == NULL) {
        perror("Greska pri otvaranju fajla");
        exit(1);
    }
    while(1){
        msgrcv(msqid, &buf, sizeof(buf)-sizeof(long), 2, 0);

        // Ako primimo 0, prekidamo rad
        if (buf.broj == 0) {
            break;
        }

        fprintf(f, "%d\n", buf.broj);
        fflush(f);

        zbir+=buf.broj; //ovde ne sabiramo cifree vec cele brojeve
        printf("[Proces 2] Primljen broj: %d, trenutna suma je: %d\n", buf.broj, zbir);
    }
    fclose(f);
    printf("Drugo dete završava sa radom.\n");
    return 0;
}
