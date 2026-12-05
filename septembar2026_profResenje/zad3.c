#include <stdio.h>
#include <unistd.h> //procesi
#include <sys/ipc.h> //za system v poruke
#include <sys/msg.h>
#include <sys/wait.h>


//cim vidimo koriscenje sistema V poruka i broj kojim se odredjuje kom procesu se salje, 
//znamo da moramo da definisemo strukturu te poruke

struct poruka
{
    long tip; //long je uvekkk prvo polje u system V podacima
    int broj;
};

int main(int argc, char *argv[]){
    //prvo pravimo red poruka 
    int red=msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (red < 0) //provera dal se napravio
        return 1;
    //posto su deca u posebni fajlovi ne mogu direktno da vide red, pa red pretvorimo u text i saljemo ga kao argument komandne linije
    char id[32];
    sprintf(id, "%d", red); //uzme broj iz red i upise kao text u id
    //ovo id cemo posle koristiti kao argument kad pokrecemo neki fajl dete tj rpoces dete

    //cim vidimo kreiraj dva procesa deteta ciji su prog implementriani u posebnim fajlovima i pokrecu se pomocu execv/execl naredbe
    //u petlji uradimo fork, da ne bi kucali dva puta isti tekst koristimo for petlju
    for(int i=0; i<2; i++){
        int pid=fork();
        if(pid<0){ //ako ne uspe da se napravi proces
            msgctl(red, IPC_RMID, NULL); //brisemo red poruka, remove identifier
            return 1;
        }
        if(pid==0){ //ako se napravio porces dodatni 
            if(i==0) //ako je prvi rpoces u pitanju (prvo izvrsenje petlje)
                execl("./zad3a", "/zad3a", id, NULL); //pokrecemo program koji je u prvom fajlu tj prvo dete
                //1.putanja, 2.argv[0], argv[1], kraj liste
                //1. argument je sta da pokrene na disku
                //2. argument je kad se pokrece jel da se kuca naredba i main prima dva arguemnta epa ovo je prvi
                //3. argument prosledjujemo id tj red poruka da se pomocu njega razmenjuju podaci
            else
                execl("./zad3b", "./zad3b", id, NULL);
            
            //ako execl ne uspe opet brisemo red poruka i izlazimo 
            msgctl(red, IPC_RMID, NULL); //brismeo na kraju red poruka
            _exit(1);
        }
    }

    //sad kad smo napravili dva procesa i pokrenuli ih pisemo kod koji korisnik treba da unosi
    //korisnik unosi ceo br a zatim broj 1 ili 2 u zavisnosti kom programu oce da ga prosledi
    struct poruka p; //napravimo poruku iz nase sturkture
    int tip;

    printf("Unesite broj pa tip 1/2; broj 0 zavrsava unos.\n");
    int kraj=0;
    while(!kraj){ //!kraj je u pocetku 1, kad korisnik unese 0, kraj smo u kodu na dole stvaili da postane 1 pa !1 ce da vrati 0 i izaci ce
        p.broj=0; //na pocetku je u poruci broj 0
        scanf("%d", &p.broj); //na tu adresu upisujemo vrednost
        //ako je korisnik uneo 0, pitanje ce postati true tj 1 pa ce kraj postati 1
        kraj=p.broj==0; //prvo se proveri da li je uneto 0, ako jeste postaje 1 ako nije ostaje 0, ne treba nam da br upisemo u kraj vec samo 1 i 0
        if(!kraj){ //ako nije uneto 0
            tip=0; 
            scanf("%d", &tip); //ucitavamo tip u obicnu promenljivu prvo da vidimo dal je uneta ispravna vrednost ili 1 ili 2
            if(tip==1 || tip==2){
                //ako je uneta tacna vrednost tj nes od ovoga
                p.tip=tip;
                if(msgsnd(red, &p, sizeof(p.broj), 0)<0){ //ako ne uspe da se posalje, saljemo red(int), id nam je trebalo samo za execl fju
                    msgctl(red, IPC_RMID, NULL); //brisemo red i izlazimo
                    return 1;
                }
            }
        }
    }

    //zavrsena razmena brojeva, sad ulazimo u deo ako je korisnik uneo 0, gde moramo i to da posaljemo da bi zaustavili porcese
    p.tip=1;
    if(msgsnd(red, &p, sizeof(p.broj), 0) < 0){ //psoaljemo i taj broj 0, ako ne uspe da se posalje poslednji broj 0 onda brismoe sami red
        msgctl(red, IPC_RMID, NULL); 
        return 1;
    }
    p.tip=2;
    if(msgsnd(red, &p, sizeof(p.broj), 0) < 0){ //psoaljemo i taj broj 0, ako ne uspe da se posalje onda brisemo red
        msgctl(red, IPC_RMID, NULL); 
        return 1;
    }
    
    wait(NULL); //cekamo prvi proces
    wait(NULL); //cekamo drugi rpoces

    msgctl(red, IPC_RMID, NULL); //ako su uspele da se posalju 0 i zavrsili su se procesi, onda brismeo red

    return 0;
}

