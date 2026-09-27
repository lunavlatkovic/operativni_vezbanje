#include <stdio.h> //print i scan
#include <stdlib.h> //niti? nzm
#include <unistd.h> //pauza
#include <sys/wait.h> //pauza
#include <time.h> //rand vreme

int main(){
    int pd[2]; //za datavod niz od 2 el gde je 0 za citanje 1 za pisanje
    //roditelj generise brojeve i upisuje zanci njemu 0 ne treba pa to zatvara, a dete proces samo cita
    pipe(pd); //otvara datavod, fja vraca 0 ako uspe da napravi datavod

    int pid=fork(); //ovim pravimo dete proces koji se od roditelja razlikuje na osnovu pid tj id-a
    //dete ima 0, roditelj 1
    
    //roditelj
    if(pid!=0){
        close(pd[0]); //ne treba mu citanje
        srand(time(NULL));

        int neparni_uzastopni=0; //ovo nam treba da viidmo ako ih odstampa 3 da se tu zaustavi

        //stampa dok ne budu njih 3
        while(neparni_uzastopni<3){
            int broj=rand() % 100; //0 do 99
            write(pd[1], &broj, sizeof(int)); //upisi u datavod za pisanje, tja broj, velicine int

            if(broj%2!=0){
                neparni_uzastopni++;
            }
            else
                neparni_uzastopni=0; //uvek resetujemo jer mora budu uzastopni
        }
        //zatvaramo pisanje na krjau
        close(pd[1]);
        wait(NULL); //cekamo dete
    }
    //dete
    else{
        close(pd[1]); //zatvara pisanje, njemu treba samo citanje
        int broj;
        while(read(pd[0], &broj, sizeof(int))>0){ //read fja vrcaa broj koliko podatka se citaju, kad prestane da se upisuju i ono nema sta da cita vraca 0
            if(broj%2==0){
                printf("Paran broj: %d\n", broj);
            }
        }
        close(pd[0]);
    }

    return 0;
}
