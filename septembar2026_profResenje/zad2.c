#include <stdio.h>
#include <stdlib.h>
#include <string.h> //za unos recenice
#include <unistd.h> //procesi, datavodi
#include <sys/wait.h> //za wait kojim roditeljski rpoces ceka dete da zavsi
#include <ctype.h> //fje za klasifikaciju karaktera, da prepozna cifre u stringu

//dva procesa pomocu fork(), dva datavoda pipe jer je komunikaicja dvosmerna 
//pd1: roditelj->dete 
//pd2: dete->roditelj

#define SIZE 80 //za recenicu

int main(int argc, char *argv[]){

    //prvo ucitavamo rec od korisnika u bafer
    char recenica[SIZE];
     printf("Unesite recenicu: ");
    if (fgets(recenica, SIZE, stdin) == NULL) //fgets cita recenicu do kraja, scanf samo rec
        return 0; //ako ne uspe nista da procita treba da prekine rad
    //pre nego da pravimo procese, cim vidimo da treba medj da salju podatke, pravimo pipe pre forka
    //da bi i roditelj i dete nasledili iste deskriptore
    int pd1[2], pd2[2]; //2 niza od po 2 elementa
    //pd1[0] ce biti za citanje a pd1[1] pisanje i to nam treba i za pd2 jer je to za suprotan smer
    if (pipe(pd1) < 0 || pipe(pd2) < 0) //proverava odma da li je uspelo pravljenje datavoda 
        return 1; //ako nije odma vraca gresku i puca

    //pre forka se radi flush da se baferovan ispis ne bi duplirao kad se proces klonira
    //tj da se ne klonira ovo unesite recenicu jer nema potrebe za tim, fork radi tako sto klonira ceo proces roditelj
    //flush radi: izgurni odmah sve što trenutno stoji u stdout baferu na ekran pre nego što pozovemo fork()
    fflush(stdout);
    int pid=fork(); //uradimo forkovanje
    if(pid<0)
        return 1; //ako fork nije proso vraca gresku
    //pid ako je 0 to je proces dete
    if(pid==0){
        //prvo pisemo sta dete radi, broji svako pojavljivanje cifre u reci i vraca broj
        //prvo zatvorimo krajeve datavoda koje dete ne koristi
        close(pd1[1]); //ovo je roditelj salje detetu pisanje, dete iz ovaj datavod samo cita 0 ali ne pise 1
        close(pd2[0]); //ovo je datavod deteta gde dete cita, dete samo upisuje u svoj datavod 1 a ne cita iz njega 0
        char rec[SIZE]; //korisitmo da uzmemo rec
        while(read(pd1[0], rec, SIZE) > 0){ //dok citamo reci iz datavoda dok ne zatvori, kad roditelj zatvroi tad vraca 0
            int broj=0;
            for(int i=0; rec[i]!='\0'; i++) //za svaki karakter u reci dok ne stigne do space
            {
                if(isdigit((unsigned char)rec[i]))
                    broj++; //ako karakter jeste cifra, broj cifara se poveca
            }
            //kad prodjemo kroz sve karaktere u jednu rec i izbrojimo sve cifre u toj reci, saljemo broj roditelju
            //jer u zadatku kaze da se unese cela recenica pa se rec po rec salje i broje cifre i vracaju
            write(pd2[1], &broj, sizeof(int)); 
        }
        close(pd1[0]);
        close(pd2[1]);
        return 0;
    }
    //ovde sad pisemo sta roditelj radi
    //on prvo zatvara sta on ne koristi
    close(pd1[0]);
    close(pd2[1]);
    char* rec=strtok(recenica, " \t\r\n"); //razbija na rec po rec, treba nam pokazivac na rec * jer char rec bi bio samo jedan karakter
    //kad iammo char* rec u rec se nalazi cela rec a ne jedan karakter
    int broj;
    while(rec!=NULL){
        write(pd1[1], rec, strlen(rec)+1); //saljemo rec i \0 na kraju da bi bio validan string
        if(read(pd2[0], &broj, sizeof(broj)) > 0){ //kad procitamo, upismeo broj u promenljivu, citamo dok se ne zatvori rec po rec
            printf("Rec %s - broj cifara: %d.\n", rec, broj);
            rec=strtok(NULL, " \t\r\n"); //da sad uzme drugu rec u recenici
        } else {
            rec=NULL;
        }
    }
    close(pd1[1]);
    close(pd2[0]);
    wait(NULL);

    return 0;
}