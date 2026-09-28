#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h> //definise osnovne tipove podataka
#include <sys/ipc.h> //za medjusobnu komunikaciju procesa
#include <sys/msg.h> //za redove poruka
#include <sys/wait.h> //za wait
#include <unistd.h> //fork

#define KEY 20202 //sluzi za red poruka
#define MAX_IME 64
#define MAX_PREZIME 64

//uvek pravimo kad radimo s red poruka, UVEK je rvi element tip tipa long
struct student_msg
{
    long tip; //sluzi da prepozna koja poruka je namenjena kome 
    int index;
    char ime[MAX_IME];
    char prezime[MAX_PREZIME];
};

int main(){
    int msgid=msgget(KEY, 0666 | IPC_CREAT); //identifikator reda poruka, uvek se pise
    //ipc creat pravi red poruka sa kljucem key
    //0666-dozvole pristupa,prva 6-dozvole za vlasnika za r i w, druga 6-za grupu, treca za korisnike

    struct student_msg buf; //deklaracija da je buf tipa struktura 

    //prvo dete proces
    int pid1=fork();

    //DETE 1 JE KAD JE PID1 JEDNAKO 0
    if(pid1==0){
        //dete 1 ce da sluzi za staru akreditaciju
        FILE *f=fopen("stara_akreditacija.txt", "w"); //za upis stare akreditacije u fajl
        if(!f){
            exit(1);
        }
        //treba nam broj primljenih studenta
        int brojac=0;
        while(1){
            //dok primamo poruke, brojimo koliko su i upisujemo ih
            msgrcv(msgid, &buf, sizeof(buf)-sizeof(long), 1, 0); 
            //primamo poruku iz reda poruke koji smo napravili ovaj msgid, dajemo mu bafer gde da upise, 
            //velicina samo kljucnog dela poruke, zato oduzimamo long
            //1 je TIP PORUKE, ovde je 1 za staru akreditaciju, 0 je ako nema poruke tipa 1 da se proces uspava
            if(buf.index==10000){
                break;
            }
            fprintf(f, "%d %s %s\n", buf.index, buf.ime, buf.prezime);
            brojac++;
        }
        fclose(f);
        printf("Stara akreditacija: primljeno %d poruka\n", brojac);
        exit(0);
    }
    //drugi proces pravimo
    int pid2=fork();
    //DETE 2
    if(pid2==0){
        //dete 2 ce da sluzi za novu akreditaciju
        FILE *f=fopen("nova_akreditacija.txt", "w");
        if(!f){
            exit(1);
        }
        int brojac=0;
        while(1){
            msgrcv(msgid, &buf, sizeof(buf)-sizeof(long), 2, 0);
            if(buf.index==10000){
                break;
            }
            fprintf(f, "%d %s %s\n", buf.index, buf.ime, buf.prezime);
            brojac++;
        }
        fclose(f);
        printf("Nova akreditacija: primljeno %d poruka\n", brojac);
        exit(0);
    }

    //RODITELJ
    while(1){
        printf("Unesite broj indexa: ");
        scanf("%d", &buf.index);
        //ako je 10000 mora bude kraj pa saljemo poruku sa 10000 da se ugase u procesima
        if(buf.index==10000){
            //saljemo kraj oba deteta
            buf.tip=1;
            msgsnd(msgid, &buf, sizeof(buf)-sizeof(long), 0);
            //opet odvajamo tip, 4. podatak ovde je zastvica koja kaze podrazumevano ponasanje
            buf.tip=2;
            msgsnd(msgid, &buf, sizeof(buf)-sizeof(long), 0);
            break;
        }
        printf("Unesite ime: ");
        scanf("%s", buf.ime);
        printf("Unesite prezime: ");
        scanf("%s", buf.prezime);
        if (buf.index < 17000)
            buf.tip = 1;
        else
            buf.tip = 2;

        msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0);
    }
    wait(NULL);
    wait(NULL);

    msgctl(msgid, IPC_RMID, NULL); //brisanje toka poruka


    return 0;
}
