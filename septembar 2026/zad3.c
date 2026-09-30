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

#define KEY 20202

struct poruka{
    long tip;
    int broj;
};

int main(){
    //kreiranje reda poruka
    int msqid=msgget(KEY, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget greška");
        exit(1);
    }
    struct poruka buf;
    int izbor;

    //kreiranje prvog deteta
    pid_t pid1=fork();
    if (pid1 < 0) {
        perror("Greska fork 1");
        exit(1);
    }

    if(pid1==0){
        //pokrecemo kod deteta uz excecl
        execl("./dete1", "dete1", NULL);
        perror("execl deteta 1 nije uspeo");
        exit(1);
    }
    //kreiranje drugog deteta
    pid_t pid2=fork();
    if(pid2==0){
        //pokrecemo kod deteta uz excecl
        execl("./dete2", "dete2", NULL);
        perror("execl deteta 2 nije uspeo");
        exit(1);
    }
    
    //kod za roditelj
    while(1){
        printf("Unesite broj: ");
        scanf("%d", &buf.broj); 

        // Ako je unet broj 0, gasimo oba deteta slanjem nule i tipa 1 i 2
        if (buf.broj == 0) {
            buf.tip = 1;
            msgsnd(msqid, &buf, sizeof(buf) - sizeof(long), 0);
            
            buf.tip = 2;
            msgsnd(msqid, &buf, sizeof(buf) - sizeof(long), 0);
            break;
        }

        printf("Unesite 1 (za proces 1) ili 2 (za proces 2): ");
        scanf("%d", &izbor);

        buf.tip = izbor;
        // Šaljemo poruku u red poruka
        if (msgsnd(msqid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
            perror("Greska pri slanju poruke");
        }

    }
    // Čekamo da se deca završe i brišemo red poruka
    wait(NULL);
    wait(NULL);
    msgctl(msqid, IPC_RMID, NULL);
    printf("Roditelj je završio sa radom.\n");

    return 0;
}