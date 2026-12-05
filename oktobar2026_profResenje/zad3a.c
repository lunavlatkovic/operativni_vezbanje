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
    
    //ceo broj koji primi dodaje prethodnoj sumi primljenih i ispisuje br i sumu na izlazu
    if(argc!=2){
        return 1; //ako nije poslat red poruka kao arguemnt
    }
    int red=atoi(argv[1]); //u red upisujemo prvi argument

    struct poruka p;
    long suma=0;

    //dok primamo nesto, i dok nije 0 
    while(msgrcv(red, &p, sizeof(p.tekst), 1, 0)>=0 && strcmp(p.tekst, "0")!=0){
        int broj=atoi(p.tekst); //pretvaramo u int broj
        suma+=broj;
        printf("Broj %d: trenutna suma %ld\n", broj, suma);
    }

    return 0;
}