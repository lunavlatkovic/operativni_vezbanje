#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct poruka
{
    long tip;
    int broj;
};

int main(int argc, char *argv[]){
    //drugo dete bro upisuje u novi red fajla i sumira sve te brojeve i dodaje ga sumi i nakon svakog prijema ispisuje sumu
    //ako nije primljeno 2 argumenta, fajl za pokretanje i red poruke, izadji
    if (argc != 2)
        return 1;
    //ucitamo broj za red poruke
    int red=atoi(argv[1]); //pretvaramo iz text u intiger prvi argument
    
    //cim imamo rad sa fjalovima odma ih pravimo
    FILE *f = fopen("sumabrojeva.txt", "w"); //otvaramo fajl, naziv dajemo i on je za writing
    if (f == NULL) //ako se nije napravio fajl odma brismeo red
    {
        msgctl(red, IPC_RMID, NULL);
        return 1;
    }
    struct poruka p; //ako se jeste napravio fajl idemo dalje, pravimo strukturu poruke i promeljivu suma za racunanje
    long suma = 0;

    while(msgrcv(red, &p, sizeof(p.tip), 2, 0)>=0 && p.broj!=0){
        fprintf(f, "%d\n", p.broj); //file printf u fajl upisujemo broj u novi red
        suma+=p.broj; //broj dodajemo sumi svih brojeva
        printf("Broj %d: trenutna suma %ld\n", p.broj, suma); //ispisujemo na konzoli broj i sumu
    }

    fclose(f); //uvek zatvaramo fajl
    return 0;
}