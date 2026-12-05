#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <stdlib.h>


struct poruka
{
    long tip;
    char tekst[10]; //najvise 9 karaktera i poslednji onaj 0 za zavrsetak
};

int main(int argc, char *argv[]){
    if(argc!=2){
        return 1;
    }
    int red=atoi(argv[1]); //primamo red

    FILE *f=fopen("reci.txt", "w"); //za upis u fajl
    if(f==NULL){
        msgctl(red, IPC_RMID, NULL); //mormao ovde da orbisemo jer u mian nemamo ovaj slucaj obezbedjen
        return 1;
    }

    struct poruka p;

    while(msgrcv(red, &p, sizeof(p.tekst), 2, 0)>=0 && strcmp(p.tekst, "0")!=0){
        printf("Rec %s\n", p.tekst); //ispis
        fprintf(f, "%s ", p.tekst); //u f upisujemo tekst i blanko znak
    }
    
    fclose(f);
    return 0;
}