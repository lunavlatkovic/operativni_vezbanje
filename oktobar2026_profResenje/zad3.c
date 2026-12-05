#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

struct poruka
{
    long tip;
    char tekst[10]; //najvise 9 karaktera i poslednji onaj 0 za zavrsetak
};

int main(int argc, char *argv[]){

    int red= msgget(IPC_PRIVATE, IPC_CREAT | 0600); //ovo se pravi kao...globalno za sve fajlove il kako se to vec kaze
    if(red<0){
        return 1;
    }

    char id[32]; //id od reda da bi ga prosledili deci kao argument
    sprintf(id, "%d", red); //u id znaci upisemo id reda

    for(int i=0; i<2; i++){
        int pid=fork();
        if(pid<0){
            msgctl(red, IPC_RMID, NULL); //ako nije uspelo mora obrisemo red prvo pa onda izadjemo
            return 1;
        }
        if(pid==0){
            if(i==0)//prvo dete, njegov kod iz drugog fajla pokrecemo
                execl("./zad3a", "./zad3a", id, NULL); //prosledjujemo mu red poruka kao argument
            else 
                execl("./zad3b", "./zad3b", id, NULL);
            msgctl(red, IPC_RMID, NULL);
            _exit(1);
        }
    }

    //sta roditelj radi
    //trazi od kor da unese rec
    struct poruka p;
    printf("Unesite rec od 9 znakova(0 za kraj)\n");
    int kraj=0;
    while(!kraj){
        strcpy(p.tekst, "0"); //sluzi nam da ocisti polje ako korisnik nista ne unese
        scanf("%s", p.tekst);
        kraj=strcmp(p.tekst, "0")==0; //uporedjujemo sta je uneto, ako je uneta 0 ona je jednaka s 0 pa postaje izraz 1 (true) i izlazi iz petlje
        if(!kraj){
            p.tip=1;
            //prolazimo kroz ceo tekst i svatimo tip 1, ako nije broj onda menjamo tip na 2
            for(int i=0; p.tekst[i]!='\0'  && p.tip==1; i++){
                if(!isdigit((unsigned char)p.tekst[i])){
                    p.tip=2;
                }
            }
            if(msgsnd(red, &p, strlen(p.tekst)+1, 0)<0){
                msgctl(red, IPC_RMID, NULL); //ako ne prodje slanje brisemo red
                return 1;
            }
        }
    }
    //sad mora posaljemo 0 za kraj na oba da se ugase
    p.tip=1;
    if(msgsnd(red, &p, sizeof("0"), 0)<0){
        msgctl(red, IPC_RMID, NULL);
        return 1;
    }
    p.tip=2;
    if(msgsnd(red, &p, sizeof("0"), 0)<0){
        msgctl(red, IPC_RMID, NULL);
        return 1;
    }
    wait(NULL);
    wait(NULL);

    msgctl(red, IPC_RMID, NULL);

    return 0;
}