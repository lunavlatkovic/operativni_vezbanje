#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h> //pauza
#include <time.h> //za rendom br nam treba vreme

//vozila prelaze iz dva smera
#define LEFT_TO_RIGHT 0 //definisemo oznake za smerove
#define RIGHT_TO_LEFT 1

//svaka nit je jedno vozilo kome se smer dodeljuje slucajno:
typedef struct
{
    int id;
    int smer;
} Vozilo; //informaicje koje nam trebaju za vozilo/nit

//ovde idu jos stavri koje se dele izmedju niti i cuvaju statistiku
//mutex je mutual exclusion, mutex otkljucava ista nit koja ga je zakljucala
//semafor je drugacije, on je koa brojac slobodnih mesta, jenda nit moze da ceka a druga damenja vrednost

//razlika izmejdu mutex i semafor:
//mutex stiti zajednicke podatke od istovremenog menjanja, dok se semafor koristi za brojanje resursa ili redosled dogadjaja
pthread_mutex_t mutex=PTHREAD_MUTEX_INITIALIZER; //gotova pocetna vrednost 
pthread_cond_t cond=PTHREAD_COND_INITIALIZER;

int vozilaNaMostu=0; //jos nijedno nije uslo na most
int trenutniSmer=-1; //jos nema ni jedan dodeljen

int maxVozila=0; //max vozila na mostu istovremeno
int lNaD=0; //ukupan broj prelaska iz smer levo na desno
int dNaL=0; 

//sad pravimo fju vozilo_niti koju ce svaka nit da radi u zavisnosti koje je vozilo

void *vozilo_niti(void *arg){
    Vozilo *vozilo=(Vozilo *)arg; //argument pretvaramo u tip vozilo

    //prvo zakljucamo mutex da bi pogledali zajednicke promenljive vozila na mostu i trenutni smer
    pthread_mutex_lock(&mutex);
    //u while, vozilo ceka dok god ima nekog na mostu ko ide u suprotnom smeru
    //kad vozilo hoce da  udje na most ono otkljuca mutex da bi se stanje proverilo, ali ako nisu istog smera ne moze da udje na most
    //pa postavlja cond na cekanje koji uspava tu nit, a probudi mutex i ceka dok ne dobije signal da se uslov promenio
    //kad treba da sidej sa mosta tad se mutex opet zakljuca, promeni se stanje i otkljuca se
    while(vozilaNaMostu>0 && trenutniSmer!=vozilo->smer){
        pthread_cond_wait(&cond, &mutex);
    }

    //ako je most free
    if(vozilaNaMostu==0){
        trenutniSmer=vozilo->smer;
    }
    //nebitno dal je most free ili ne ovde se povecava kad se dodje do ove linije koda
    vozilaNaMostu++; //poveca se br vozila na mostu

    //da pratimo max vozila na mostu istovremeno
    if(vozilaNaMostu>maxVozila){
        maxVozila=vozilaNaMostu;
    }

    //pri ulasku se ispisuje poruka Vozilo X (smer L->D) ušlo na most (trenutno na mostu: K)
    //vozilo prelazi most slucajno vreme u intervalu 1 do 2 sekunde
    //pri izlasku ispisuje Vozilo X (smer L->D) prešlo most

    //ovo je sve idalje pod kriticnom sekcijom, jos vozilo ulazi na most
    //u konstantu smer se ispisuje L->D ako je smer vozila left to right i dl ako je obrnuto
    const char *smer=(vozilo->smer ==LEFT_TO_RIGHT) ? "L->D" : "D->L"; 
    //sad ispisujemo ovu konstantu
    printf("Vozilo %d (smer %s) uslo na most (trenutno na mostu: %d)\n", vozilo->id, smer, vozilaNaMostu);

    //sad je tek jedno vozilo uslo, moze da se otkljuca mutex da ili udju dr vozila istog smera ili se uspavaju vozila suprotnog
    pthread_mutex_unlock(&mutex);

    sleep(1+rand()%2); //rand %2 daje rendom ili 0 ili 1 tkd plus 1 i dobija se opseg od 1 do 2 sekunde
    //kad prodju ove sekunde treba da zakljucamo, promenimo stanje globalnih promenljivih i otkljucamo opet
    pthread_mutex_lock(&mutex);
    vozilaNaMostu--;
    printf("Vozilo %d (smer %s) preslo most\n", vozilo->id, smer); //koristimo smer a ne vozilo->smer da bi se ispisalo L->D ili obrnuto a ne 0 ili 1

    if(vozilo->smer ==LEFT_TO_RIGHT)
        lNaD++; //brojimo koliko vozila su izla levo na desno
    else
        dNaL++;
    
    //ako sva vozila tog smera prodju onda saljemo signal da moze vozila koja cekaju da prodju
    if(vozilaNaMostu==0)
    {
        trenutniSmer=-1;
        pthread_cond_broadcast(&cond);
    }

    //otkljucamo mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}


int main(int argc, char *argv[]){
    //provera da li se prosledila 2 argumenta jedan za pokretanje koda, drugi za broj vozila
    if(argc!=2){
        fprintf(stderr, "Upotreba %s N\n", argv[0]); //stderr je za greske da bude popup, argv[0] je da ispise naziv fajla
        //Upotreba ./zad1 N 
        return 1;
    }

    //uzimamo argument koji je string i prevedemo ga u broj i stavimo ga u N
    //ascii to intiger
    int N = atoi(argv[1]);

    if (N <= 0) {
        fprintf(stderr, "N mora biti pozitivan ceo broj.\n");
        return 1;
    }

    //alociramo nizove za niti i za strukturu podataka vozilo koje ce da cuva podatke za svaku nit tj svaki auto
    pthread_t *niti=(pthread_t *)malloc(N* sizeof(pthread_t)); //zauzmi mesta n puta nit
    Vozilo *vozila=(Vozilo *)malloc(N* sizeof(Vozilo)); //tip strukture vozilo

    srand((unsigned int)time(NULL));

    //prog kreira n niti tj vozila
    int i=0;
    int status=0;
    while(i<N && status==0){
        vozila[i].id=i+1; //id prvog vozila je 1
        vozila[i].smer=rand() % 2;
        //pokrece novu nit koja izvrsava fju, upisuje njen id u niti[i] i prolsejduje pokazivac vozila[i]
        status=pthread_create(&niti[i], NULL, vozilo_niti, &vozila[i]); 
        if(status==0)
            i++; //ako je status 0 nit se spesno napravila pa je sad broj niti za jedan veci
    }

    //ceka da zavrse sve niti
    for (int j = 0; j < i; j++)
        pthread_join(niti[j], NULL);


    //ispisuje poruke koje se traze u zadatku
    printf("\nMaksimalan broj vozila istovremeno na mostu: %d\n", maxVozila);
    printf("Ukupan broj prelazaka L->D: %d\n", lNaD);
    printf("Ukupan broj prelazaka D->L: %d\n", dNaL);

    //oslobadnjamo memoriju
    free(niti);
    free(vozila);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    
    //ako je napravila tacno onoliko niti koliko je korisnik uneo, 
    //vraca 0 (sto nama i treba, 0 na izlazu znaci da je sve proslo kako treba),
    // ako nije onda 1 
    return i != N; 
}