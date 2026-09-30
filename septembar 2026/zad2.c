#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LEN 256 //duzina recenice

int main(){
    char recenica[MAX_LEN];
    printf("unesite recenicu: ");
    //fgets cita celu recenicu dok ne dodje do novog reda, scanf do blanko znaka
    if (fgets(recenica, sizeof(recenica), stdin) == NULL) { //stdin je tastatura
        perror("Greska pri unosu");
        exit(1);
    }

    //uklanjanje noovog reda na kraju recenice
    //strcspn nam sluzi da nadjemo indeks na kom se javlja novi red i zamenimo ga znakom za kraj recenice \0
    recenica[strcspn(recenica, "\n")]='\0';

    //DVA DATAVODA 
    //prvi gde main salje rec drugom rpocesu
    //drugi gde drugi proces salje broj prvom
    int pipe1[2], pipe2[2]; //dva datavoda sa dva elementa jedan za citanje drugi za pisanje 0 i 1
    //provera da li su kreirani
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("Greska pri kreiranju datavoda");
        exit(1);
    }

    //KREIRANJE PROCESA DETETA
    pid_t pid=fork();
    if (pid < 0) {
        perror("Greska pri kreiranju procesa");
        exit(1);
    }

    //DETE
    if(pid==0){
        //zatvaramo krajevi koji nam ne trebaju
        close(pipe1[1]);
        close(pipe2[0]);

        char rec[MAX_LEN]; //prima rec po rec od roditelja
        //citamo rec po rec
        while((read(pipe1[0], rec, sizeof(rec)))>0){
            int brCifara=0;
            for(int i=0; rec[i]!='\0'; i++){
                if(isdigit(rec[i])){
                    brCifara++;
                }
            }
            //za jednu rec smo nasli broj cifara u njoj sad to vracamo roditelju
            write(pipe2[1], &brCifara, sizeof(brCifara));
        }

        close(pipe1[0]);
        close(pipe2[1]);
        exit(0);
    } else {
        //RODITELJ
        //zatvaramo krajeve koji nam ne trebaju
        close(pipe1[0]); 
        close(pipe2[1]);

        //rastavljamo recenicu na reci 
        char *token=strtok(recenica, " ");
        while(token!=NULL){
            write(pipe1[1], token, strlen(token)+1);

            int brCifara;
            read(pipe2[0], &brCifara, sizeof(brCifara));

            printf("Rec %s ima %d cifara.\n", token, brCifara);

            // Prelazimo na narednu reč
            token = strtok(NULL, " ");
        }

        close(pipe1[1]);
        close(pipe2[0]);

        wait(NULL);
    }

    return 0;
}