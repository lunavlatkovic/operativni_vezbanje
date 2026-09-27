//rad sa fajlovima
//dva data voda jer je dvosmerna komunikacija
//slanje argumenata tako sto ih pakujemo u jedno
//trazenje kljucne reci npr preko strstr(trazi podstring u stringu), strcmp(uporedjuje)
#include <stdio.h>
#include <stdlib.h> //za urpavljanje memorijom, konverzija tipova itd standard library
#include <sys/wait.h> //wait
#include <unistd.h> //fork, pipe, read, write, close
#include <string.h> //rad sa stringovima, niz karaktera

#define MAX_BUF 80

//struktura preko koje dete salje rez roditelju, tehnicki ni ne mora moze dva put samo da se procita al aj
struct Rezultat{
    int redni_broj;
    int broj_ponavljanja;
};

int main(){
    //treba nam 2 za naizmenicnu konverzaciju
    int pd1[2];
    int pd2[2];

    int pid=fork(); //napravili smo dete

    if(pid!=0){
        //RODITELJ
        //pise u pd1, cita iz pd2
        close(pd1[0]);
        close(pd2[1]);

        char putanja[MAX_BUF];
        char kljucna_rec[MAX_BUF];

        printf("Unesite putanju do tekstualne datoteke: ");
        scanf("%s", putanja);
        printf("Unesite kljucnu rec: ");
        scanf("%s", kljucna_rec);

        write(pd1[1], putanja, MAX_BUF);
        write(pd1[1], kljucna_rec, MAX_BUF);

        struct Rezultat rez;
        
        //cita se svaka linija posebno i svaka se salje posebno sa brojem ponavljanja,
        //mi ne znamo klk linija ima tkd u while stavimo da nam se cita dok se salje
        //za velicinu OBAVEZNO MORA SIZEOF jer je ovo struktura
        while(read(pd2[0], &rez, sizeof(struct Rezultat))>0){
            if(rez.redni_broj==-1)
                break;
        }
        
        
    }

    return 0;
}
