//RODITELJ NEK BUDE
//u zadatak se trazi da procesi budu u posebnim fajlovima implementirani a pokrecu se preko execv/execl
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ctype.h> //rad sa karakterima, fja isdigit da proveri da li se rec sastoji od cifara
#include <sys/types.h> //za pid_t npr 
#include <sys/ipc.h> //za ipc_creat za red podataka
#include <sys/msg.h> //za fje reda poruka msgsnd, msgctl, msgget
#include <unistd.h> //za fork execl

//struktura poruke u sva 3 fajla
#define MAX_REC 10 //rec mora da ima 9 cifre al stavimo 10 ajde za svaki slucaj
#define KEY 20202

//struktura poruke u sva 3 fajla
struct poruka
{
    long tip;
    char cifre[MAX_REC]; //rec ali od cifre
};

//pomocna fja koja proverava da li je uneti stirng broj
int je_broj(char s[]){
    if(strlen(s)==0) return 0; //nije uneto vljd nmp
    for(int i=0; s[i]!='\0'; i++){ //idemo dok ne proverimo da li je karakter drugaciji od nultog karaktera
        if(!isdigit(s[i])){
            return 0; //ako nije cifra vraca netacno tj 0
        }
    }
    return 1; //ako ne nadje nista onda vraca 1 tj tacno tj cifre su sve
}

int main(){
    int msqid=msgget(KEY, 0666 | IPC_CREAT); //kreirako red poruka
    if (msqid == -1) {
        perror("msgget greška");
        exit(1);
    }
    struct poruka buf;

    int pid1=fork(); //kreiramo prvo dete
    if(pid1==0){
        //pokrecemo kod deteta uz pomoc execl
        execl("./dete1", "dete1", NULL);
        perror("execl deteta 1 nije uspeo");
        exit(1);
    }

    int pid2=fork(); //kreiramo drugo dete
    if(pid2==0){
        //pokrecemo kod deteta uz pomoc execl
        execl("./dete2", "dete2", NULL);
        perror("execl deteta 2 nije uspeo");
        exit(1);
    }

    //roditelj
    while(1){
        printf("Unesite rec (max 9 karaktera, 0 za prekid programa): ");
        scanf("%s", buf.cifre); 

        //provera duzine
        if (strlen(buf.cifre) > 9) {
            printf("Unos je predugačak! Pokušajte ponovo.\n");
            continue;
        }
        //provera da li je rec iskljucivo od cifara
        if(je_broj(buf.cifre)){
            buf.tip=1; //AKO JE REC CIFRA ONDA SALJEMO PRVOM DETETU znaci ako vrati 1 je tacno
        } else {
            buf.tip=2;
        }
        //slanje poruku u red
        msgsnd(msqid, &buf, sizeof(buf)-sizeof(long), 0);

        //saljemo poruku 0 deci da bi se ugasila 
        if(strcmp(buf.cifre, "0")==0){
            buf.tip=1;
            msgsnd(msqid, &buf, sizeof(buf) - sizeof(long), 0);
            buf.tip=2;
            msgsnd(msqid, &buf, sizeof(buf) - sizeof(long), 0);
            
            break; // da se i roditelj izvuce iz while
        }
    }
    wait(NULL);
    wait(NULL);
    msgctl(msqid, IPC_RMID, NULL);
    printf("Roditelj je završio sa radom.\n");

    return 0;
}
