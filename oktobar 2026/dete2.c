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

int main(){
    //dete 2 dobija rec koja nije broj i ispisuje na izlazu i u fajl sa blanko znakovima bez novog reda
    int msqid=msgget(KEY, 0666);
    if(msqid==-1){
        exit(1);
    }
    FILE *f=fopen("reci.txt", "w");
    if(!f){
        exit(1);
    }
    struct poruka buf;

    while(1){
        msgrcv(msqid, &buf, sizeof(buf)-sizeof(long), 2, 0);
        //provera za kraj da ne bi ostalo zarobljeno mora i ovde iako je cifra, da bi znalo kad da se ugasi
        // Prekid ako je uneto "0"
        if (strcmp(buf.cifre, "0") == 0) {
            break;
        }
        printf("Dete 2- Primljena rec: %s\n", buf.cifre);

        //upis u fajl 
        fprintf(f, "%s ", buf.cifre); //upisujemo sa blanko znak bez novog reda
        fflush(f); //da se odma upise a ne tek na kraju 
    }

    fclose(f);

    return 0;
}