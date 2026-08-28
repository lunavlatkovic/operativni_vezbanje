#include <stdio.h> //za print i scanf
#include <stdlib.h> //niti isto
#include <pthread.h> //za niit
#include <semaphore.h> //za sinhornizaciju niti
#include <string.h>
#include <sys/wait.h>
#include <unistd.h> //treba nam za pauzu sto se trazi u zadatku

//prvo definisemo semafore i globalne prom koje cemo da koristimo
#define MAX_LEN 128 //makroi tj kao konstanta neka da zna klk elemnta da cita u jendoj liniji
sem_t glavna, ispis; //dva semafora

//sad pisemo fju za drugu nit
void *ispisNLinija(void *arg) //vrcaa pokazivac, prima neki argumen
{
    int *n=(int *)arg; //preimenuje arg u n??? al u n je sad adresa vljd?
    char linija[MAX_LEN]; //niz karaktera da smestimo procitane linije iz fajla 

    FILE *f= fopen("data.txt", "r"); //otvaramo fajl za citanje

    while(1) //beskonacna petlja koja ceka signale 1. niti
    {
        sem_wait(&ispis); //cekaj dok se ispis semafor ne otvori

        if(*n==99)
            break; //prekida se ispis kad se upise 99 

        // rewind vraca kursor citanja na pocetak fajla jer se uvek ispisuju PRVE N LINIJE 
        // tako da nam treba da se vrati na pocetak posle unetog broja
        // ekvivalent je fseek(f, 0, SEEK_SET);
		// jos jedna solucija je da se fajl otvara i zatvara svaki put
        rewind(f);

        int i=0;
        while(i< *n && !feof(f)) //cita linije od i do n do kraja fajla
        {
            fgets(linija, MAX_LEN, f); //cita jednu liniju iz otvorenog fajla f, max velicina ta i upisuje u promenljivu linija
            printf("%s", linija); //stapma liniju na ekran
            sleep(1); //spava sekundu izmejdu linija, to se trazi u zad
            ++i;
        }

        sem_post(&glavna); //kad se ispisu sve linije otvara se glavna nit opet
    }
    fclose(f);

    return NULL;
}


int main(){
    int n;
    sem_init(&glavna, 0, 1); //inicijalizujemo sem za glavnu i to na 1 sto znaci da je on prvi otvoren kao
    sem_init(&ispis, 0, 0); //inic ispis sem na 0 sto znaci da on ceka 

    pthread_t t; //promeljiva t je licna karta nase nove niti?
    pthread_create(&t, NULL, (void *)ispisNLinija, &n); //ovo pokrece drugu nit, &t-adresa nase niti,
    //drugi null je da budu podrazumevana podesavanja niti, trece je ime fje koju nit izvrsava
    //&n je adresa da zna uvek koji broj je unet

    do{
        sem_wait(&glavna); //glavna pita jle slobodno, prvi put jeste
        printf("\nuneti N:\n");
        scanf("%d", &n);

        sem_post(&ispis); //posto je unet broj, pali se durga nit da moz da radi 
    } while(n != 99);

    pthread_join(t, NULL); //glavna nit ceka da se druga nit ugasi da bi ugasila program
    sem_destroy(&glavna);
    sem_destroy(&ispis);

    return 0;    
}