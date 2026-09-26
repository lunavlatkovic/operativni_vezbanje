#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

int S;
int N;

pthread_mutex_t mutex;
pthread_cond_t ima_musterija;

//stanje frizera
int musterija_kod_frizera=-1; //index musterije tj niit koja se sisa

//cekaonica-FIFO
int *red;
int u_cekaonici=0; //koliko cekaju 
int max_u_cekaonici=0; //koliko su najvise cekali 

//statistika
int osisane=0;
int otisle=0;

//br musterija koje su stigle u salon
int dosle=0;

//STATUS
int *status;
// STATUS SVAKЕ MUSTERIJE 
// 0 - jos nije obradjena 
// 1 - ceka u cekaonici 
// 2 - trenutno se sisa 
// 3 - osisana 
// 4 - otisla jer nema mesta

void *musterija(void *arg){
    int id=*(int *)arg;

    //musterija stize nakon 0-2 sekunde
    sleep(rand() %3);

    pthread_mutex_lock(&mutex);
    dosle++;

    //slucaj 1- FRIZER JE SLOBODAN
    if(musterija_kod_frizera==-1){
        musterija_kod_frizera=id;
        status[id]=2; //za tu nit stavimo da je trenutno u statusu 2 tj da se sisa posle joj menjamo status kad zavrsi
        //status je niz od sve niti i za svaku belezi trenutno u kom je stanju
        
        //budimo frizera ako spava
        pthread_cond_signal(&ima_musterija);
    }

    //slucaj 2- FRIZER JE ZAUZET ALI IMA MESTA U CEKAONICI
    else if(u_cekaonici<S){
        red[u_cekaonici]=id; //stavljamo prvog u nizu tu musteriju
        u_cekaonici++;

        status[id]=1; //stavljamo status na cekanju
        printf("Musterija %d ceka (u cekaonici: %d/%d)\n", id, u_cekaonici, S);
        //provera max ljudi u cekaonici
        if (u_cekaonici > max_u_cekaonici) { 
            max_u_cekaonici = u_cekaonici; 
        }
    }

    //slucaj 3- FRIZER ZAUZET I NEMA MESTA U CEKAONICI
    else{
        printf("Musterija %d otisla - nema mesta\n", id);
        status[id]=4;
        otisle++;
    }

    //budimo frizera da proveri stanje musterija
    pthread_cond_signal(&ima_musterija);
    /* 
    * MUŠTERIJA NE ZAVRŠAVA NIT ODMAH. 
    * Ako je prihvacena, ceka dok frizer 
    * ne zavrsi njeno sisanje. 
    * Ako je otisla, status je odmah 4 
    * i odmah izlazi iz petlje. 
    */

    while(status[id]!=3 && status[id]!=4){
        pthread_cond_wait(&ima_musterija, &mutex); //uspavamo musterije dok ne bude njihov red da ne trose vreme za dz
        //fja automatski otkljuca mutex kad zaspi i ponovo zakljuca kad se probudi
    }

    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *frizer(void *arg){
    while(1){
        pthread_mutex_lock(&mutex);

        /* Ako nema mušterije kod frizera, nema nikoga u čekaonici i 
        *nisu još sve mušterije stigle(kad stignu sve i sve se zavrsi treba da se ugasi a ne da spava), 
        frizer spava. */
        while(musterija_kod_frizera==-1 && u_cekaonici==0 && dosle<N){
            printf("Frizer spava\n"); 
            pthread_cond_wait(&ima_musterija, &mutex);
        }

        // Ako su sve mušterije stigle i nema više nikoga za šišanje, frizer završava rad. 
        if(musterija_kod_frizera==-1 && u_cekaonici==0 && dosle==N){
            pthread_mutex_unlock(&mutex); 
            break;
        }

        // Uzimamo mušteriju koja je trenutno kod frizera 
        int id = musterija_kod_frizera; 
        pthread_mutex_unlock(&mutex);

        //SISANJE
        printf("Musterija %d se sisa\n", id);
        // Sisanje traje 1-3 sekunde 
        sleep(1 + rand() % 3);
        pthread_mutex_lock(&mutex);

        //Sisanje je završeno.  
        status[id] = 3; 
        osisane++;
        printf("Musterija %d zavrsila.\n", id);

        // Frizer je sada slobodan 
        musterija_kod_frizera = -1;

        //uziamnej sledece musterije iz cekaonice
        if(u_cekaonici>0){
            //FIFO
            int sledeca=red[0];
            for(int i=0; i<u_cekaonici-1 ; i++){
                red[i]=red[i+1];
            }
            u_cekaonici--;
            //sledeca musterija ide kod friz pa menjamo status
            musterija_kod_frizera=sledeca;
            status[sledeca]=2;
        }

        /* * Budimo: 
        * 1. upravo ošišanu mušteriju 
        * 2. eventualnu sledeću mušteriju 
        * 3. frizera ako treba ponovo da proveri stanje */

        pthread_cond_broadcast(&ima_musterija); 
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}


int main(int argc, char *argv[]){
    
    if (argc != 3) { 
        printf("Upotreba: %s S N\n", argv[0]); 
        return 1; 
    }

    S = atoi(argv[1]); 
    N = atoi(argv[2]);

    if (S < 0 || N <= 0) { 
        printf("S mora biti >= 0, a N mora biti > 0.\n"); 
        return 1; 
    }

    // FIFO red cekaonice 
    red = malloc(S * sizeof(int));

    if (S > 0 && red == NULL) { 
        printf("Greska pri alokaciji memorije.\n"); 
        return 1; 
    }
    // Status svake musterije 
    status = malloc((N + 1) * sizeof(int));

    if (status == NULL) { 
        printf("Greska pri alokaciji memorije.\n"); 
        free(red); 
        return 1; 
    }

    // Svi statusi na pocetku su 0 
    for (int i = 0; i <= N; i++) { 
        status[i] = 0; 
    }
    srand(time(NULL));
    // Inicijalizacija mutex-a i condition variable 
    pthread_mutex_init(&mutex, NULL); 
    pthread_cond_init(&ima_musterija, NULL);

    // Niti 
    pthread_t nit_frizer; 
    pthread_t *niti_musterije = malloc(N * sizeof(pthread_t)); 
    int *id_musterije = malloc(N * sizeof(int)); 
    if (niti_musterije == NULL || id_musterije == NULL) { 
        printf("Greska pri alokaciji memorije.\n"); 
        free(red); 
        free(status); 
        free(niti_musterije); 
        free(id_musterije); 
        pthread_mutex_destroy(&mutex); 
        pthread_cond_destroy(&ima_musterija); 
        return 1;
    }

    //pokretanje frizera
    pthread_create( &nit_frizer, NULL, frizer, NULL );
    //pokretanje musterija
    for(int i=0; i<N; i++){
        id_musterije[i]=i+1;
        pthread_create( &niti_musterije[i], NULL, musterija, &id_musterije[i] );
    }

    //cekamo sve musterije
    for (int i = 0; i < N; i++) { 
        pthread_join( niti_musterije[i], NULL ); 
    }

    //cekamo frizera
    pthread_join(nit_frizer, NULL);

    //statistika
    printf("\n--- KRAJ ---\n"); 
    printf("Osisano: %d\n", osisane); 
    printf("Otislo: %d\n", otisle); 
    printf("Maksimalno u cekaonici: %d/%d\n", max_u_cekaonici, S);

    //OSLOBADJANJE RESURSA
    free(red);
    free(status);
    free(niti_musterije);
    free(id_musterije);

    pthread_mutex_destroy(&mutex); 
    pthread_cond_destroy(&ima_musterija);

    return 0;
}