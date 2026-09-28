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

    if (pipe(pd1) < 0 || pipe(pd2) < 0) {
        perror("Greska pri kreiranju datavoda");
        exit(1);
    }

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
            if(rez.redni_broj==-1) //kad procita ceo fajl salje -1 
                break;
            printf("Linija %d: kljucna rec se ponavlja %d puta.\n", rez.redni_broj, rez.broj_ponavljanja);
        }

        close(pd1[1]);
        close(pd2[0]);
        wait(NULL);
        
    } else{
        //DETE
        //cita iz pd1, pise u pd2
        close(pd1[1]);
        close(pd2[0]);

        char putanja[MAX_BUF]; // da primi putanju
        char kljucna_rec[MAX_BUF];

        read(pd1[0], putanja, MAX_BUF);
        read(pd1[0], kljucna_rec, MAX_BUF);

        FILE *f=fopen(putanja, "r"); //otvaramo fajl za citanje samo
        
        char linija[MAX_BUF];
        int redni_broj=0;

        //cita red po red i upisuje u promenljivu linija iz fajla f sa max velicinom 80
        while(fgets(linija, sizeof(linija), f)!=NULL){
            redni_broj++; //povecavamo redni broj
            int brojac_ponavljanja=0; //kolko puta se u jednoj liniji pojavila kljucna rec ce da broji

            char *temp=linija; //sluzi nam da pamti do gde smo stigli u redu dok smo pretrazivali
            //strstr TRAZI DRUGI ELEMENT UNUTAR PRVOG
            while((temp=strstr(temp, kljucna_rec))!=NULL){
                brojac_ponavljanja++;
                temp+=strlen(kljucna_rec); //strstr ce nam staviti temp da POCINJE tu gde nadje rec
                //da bi mi nastvaili dalje da pretrazujemo mormao temp da pomerimo da preskocimo kljucnu rec pa da nastavimo pretrazivanje
            }
            struct Rezultat rez;
            rez.redni_broj=redni_broj;
            rez.broj_ponavljanja=brojac_ponavljanja;
    
            write(pd2[1], &rez, sizeof(struct Rezultat));
        }

        //saljemo za kraj -1 da znamo da nema vise redova i da je kraj fajla
        struct Rezultat kraj={-1, -1};
        write(pd2[1], &kraj, sizeof(struct Rezultat));

        fclose(f);
        close(pd1[0]);
        close(pd2[1]);
        exit(0);
    }

    return 0;
}
