#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define SIZE 80

//kao rez vraca rb linije gde se pojavila rec i broj pojavljiavanja
struct Rezultat {
    int linija;
    int broj;
};

struct Zahtev {
    char putanja[SIZE];
    char rec[SIZE];
};

int main(int argc, char *argv[]){
    struct Zahtev zahtev;
    int pd1[2], pd2[2]; //datavodi
    if(pipe(pd1)<0 || pipe(pd2)<0)
        return 1;
    int pid=fork(); //pravimo dete
    if(pid<0)   
        return 1;
    if(pid==0){
        close(pd1[1]); //dete cita iz pd1 pa zatvara za pisanje
        close(pd2[0]); //pise u pd2 pa ga zatvara za citanje
        if(read(pd1[0], &zahtev, sizeof(zahtev))!=sizeof(zahtev))
            return 1; //ako nije lepo procitalo
        
        char linija[SIZE+2];
        FILE *f=fopen(zahtev.putanja, "r");
        if(f==NULL)
            return 1;
        
        int red=0;
        while(fgets(linija, sizeof(linija), f)!=NULL){
            red++;
            int pojave=0;
            char* tekucaRec=strtok(linija, " \t\r\n");
            while(tekucaRec){
                if (!strcmp(tekucaRec, zahtev.rec))
                    pojave++;
                tekucaRec = strtok(NULL, " \t\r\n");
            }
            struct Rezultat rezultat;
            rezultat.linija = red;
            rezultat.broj = pojave;
            write(pd2[1], &rezultat, sizeof(rezultat));
        }
        fclose(f);
        close(pd1[0]);
        close(pd2[1]);
        return 0;
    }
     close(pd1[0]);
    close(pd2[1]);
    printf("Unesite putanju, zatim kljucnu rec u narednom redu:\n");
    scanf("%s %s", zahtev.putanja, zahtev.rec);
    write(pd1[1], &zahtev, sizeof(zahtev));
    close(pd1[1]);
    struct Rezultat rezultat;
    while(read(pd2[0], &rezultat, sizeof(rezultat))==sizeof(rezultat)){
        printf("Linija %d - broj pojavljivanja reci %s: %d\n", rezultat.linija, zahtev.rec, rezultat.broj);
    }
    close(pd2[0]);
    wait(NULL);

    return 0;
}