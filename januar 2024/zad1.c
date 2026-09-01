#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>

#define MAX_LEN 100

int *niz=NULL; //nzm....jer pise da redovi imaju raz duzine
int n;
int izracunataSuma;
int kraj=0;

sem_t citanje, suma;

void *sumiraj(void *arg)
{
    while(1)
    {
        sem_wait(&suma);
        if(kraj)    
            break;
        izracunataSuma=0;
        for(int i=0; i<n; i++)
            izracunataSuma+=niz[i];
        sem_post(&citanje);
    }
    return NULL;
}
int main()
{
    pthread_t t;
    sem_init(&citanje, 0, 1); //prvo mora se ucitaju pre sumiranja zato je ova prva
    sem_init(&suma, 0, 0);

    pthread_create(&t, NULL, (void *)sumiraj, NULL);

    FILE *f=fopen("ulaz.txt", "r");

    if(f==0)
    {
        printf("neuspesno otvaranje fajla");
        exit(1);
    }

    char linija[MAX_LEN];

    while(!feof(f))
    {
        fgets(linija, MAX_LEN, f); //u liniju upisi max tolko iz fajla f
        sem_wait(&citanje); //citanje ceka da se izracuna suma

        //prvo moramo da obrisemo prethodni niz pa da citamo dalje, al ofc za prvi krug to preskacemo
        //zato pravimo ovako s if
        if(niz!=NULL)
        {
            printf("Suma: %d\n", izracunataSuma); //ispis izracunatog reda
            free(niz); //brisemo prethdni niz da se moz cuva sledeci
        }
        
        //racunanje br elementa
        n=0;
        int i=0;
        while(linija[i] != '\0') //\0 je znak za kraj stringa
        {
            if(linija[i] == ' ')
                n++; //brojimo space ove da viidmo klk elementa ima
            ++i;
        }
        ++n; //kolko space ima plus 1 je kolko ima broja u redu

        //alokacija sad mem za niz brojeva
        niz=(int *)malloc(sizeof(int) * n); //malloc nadje u mem mesto za tolko el i da ADRESU tkd nju upisemo
        char *str=strtok(linija," "); //strtok cepa strign na osnovu space jer smo mu to mi rekli i daje lokaciju DO prvog
        i=0;
        while(str!=NULL)
        {
            niz[i++]=atoi(str); //fja uzima txt i pretvara u broj
            str=strtok(NULL, " ");//daje lokaciju do gde je stigo kao
        }
        sem_post(&suma);
    }

    kraj=1;
    fclose(f);
    pthread_join(t, NULL);  
    sem_destroy(&citanje);
    sem_destroy(&suma);

    return 0;
}