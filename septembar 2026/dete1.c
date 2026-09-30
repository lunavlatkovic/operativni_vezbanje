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

struct poruka{
    long tip;
    int broj;
};

//pomocna fja za racunanje zbira cifara broja
int zbir(int broj){
    int zbir=0;
    if(broj<0) broj=-broj; //ako je broj negativan
    while(broj>0){
        zbir+=broj%10; //kad delimo s 10 ostatak nam je poslednja cifra i nju dodajemo zbiru
        broj/=10; //onda broj delimo s 10 da sklonimo poslednju cifru, pa opet dodajemo cifru zbiru i sve tako dok ne rpodjemo sve cifre i ostatak bude 0
    }
    return zbir;
}

int main(){
    int msqid=msgget(KEY, 0666);
    if(msqid==-1){
        exit(1);
    }
    struct poruka buf;
    int suma;

    while(1){
        msgrcv(msqid, &buf, sizeof(buf)-sizeof(long), 1,0);
        //ako je broj 0, gasimo
        if (buf.broj == 0) {
            break;
        }

        suma=zbir(buf.broj); //prosledimo broj fji i upismeo u sumu
        printf("[Proces 1] Primljen broj: %d, zbir cifara je: %d\n", buf.broj, suma);
    }
    printf("Prvo dete završava sa radom.\n");
    return 0;
}