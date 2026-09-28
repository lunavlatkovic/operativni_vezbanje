#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_REC 10 //rec mora da ima 9 cifre al stavimo 10 ajde za svaki slucaj
#define KEY 20202

//struktura poruke u sva 3 fajla
struct poruka
{
    long tip;
    char cifre[MAX_REC]; //rec ali od cifre
};

//dete 1 uzima broj i dodaje sumi i ispisuje trenutnu sumu i sam taj broj
int main(){

    int msqid=msgget(KEY, 0666);
    if(msqid==-1){
        exit(1);
    }
    struct poruka buf;
    int suma=0;
    
    while(1){
        msgrcv(msqid, &buf, sizeof(buf)-sizeof(long), 1, 0);
        //ako stigne 0 gasimo
        if(strcmp(buf.cifre, "0")==0){
            break;
        }
        int broj=atoi(buf.cifre); //pretvaramo string u broj
        suma+=broj;

        printf("Dete 1- Primljen broj: %d, Trenutna suma: %d\n", broj, suma);
    }

    return 0;
}