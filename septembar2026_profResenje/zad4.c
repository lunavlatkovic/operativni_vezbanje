#include <stdio.h>
#include <stdlib.h> //alokacija memorije i exit
#include <string.h> //za uporedjiavnje stringova
#include <dirent.h> //za citanje sadrzaja direktorijuma
#include <sys/stat.h> //struktura stat, makroi

//kad citam zadatak ako cujem direktorijum i njegovi poddirektorijumi znamo da nam treba rekurzivni obilazak stabla direktorijuma
//opendir, readdir, closedir + rekurzivni poziv kad se naidje na poddirektorijum

//pronalazi sve datoteke sa datom ekstenzijom za to nam treba provera tipa stavke, velicina u bajtovima, i ime posle tacke strrchr

//ukupan broj datoteka i ukupna velicina u bajtovima, za to nam treba dva brojaca

//Putanja do direktorijuma i ekstenzija prosleđuju se programu kao argumenti komandne linije
// za to se koristi argc i argv[1], argv[2], a prvo provera if (argc != 3)

//globalni zbog rekurzije da se podaci pamte pri svakom ulasku u fju i na kraju ispisu u mainu
int broj=0; //br datoteka sa tom ekstenzijom 
long velicina=0; //ukupna velicina u bajtovima

//vodi jer fja ne vraca nis vec samo upisuje u globalne prom 
//const su jer string ne menjamo samo citamo putaju i ekstenziju
//pokazivaci su jer su stringovi pa moramo tako da prosledimo, da je int to moze i obicno
void *processdir(const char *dir, const char *ekstenzija){

    DIR *dp=opendir(dir); //otvara stream direkotrijuma sa ove putanje dir da bi citali stavke iz njega
    if(dp==NULL){
        exit(1); //ako otvaranje direktorijuma nije uspelo 
    }
    //petlja za citanje stvaki iz direktorijuma rekurzivno
    struct dirent *stavka; //pokazivac na strukturu koja predstavlja jednu stavku u direktorijumu
    while((stavka=readdir(dp))!=NULL) //readdir cita stavku u direkotorijumu i vraca pokazivac na struct dirent, kad vise nema stavki vraca NULL
    {
        const char *ime=stavka->d_name; //uzimamo ime trenutne stavke iz direktorijuma 
        //provera da li je isti dir ili roditeljski jer u njih necemo da se vracamo, da ne bude beskonacna rekurzija
        //ovim uslovom ih preskacemo i pretrazujemo samo stavke u daljim folderima
        if(strcmp(ime, ".") !=0 && strcmp(ime, "..")!=0) //"."-pokazuje na isti taj direktorijum, ".."-pokazuje na roditeljski
        {
            //formiranje pune putanje i dinamicka alokacija memorije
            //n racunamo ovako jer je to putanja direoktirjuma plus prva stavka koju proveravamo plus / plus \0 za kraj 
            //n nam je kolko karaktera nam treba za celu putanju
            int n=strlen(dir)+ strlen(ime)+2;
            //alociramo memoriju da upismeo naziv putanje
            char *putanja=(char *)malloc(n*sizeof(char));
            sprintf(putanja, "%s/%s", dir, ime); //ovo znaci u putanju mesto, upisi direktorijum i prvu stavku, i ima taman tolko mesta

            struct stat st; //pravimo strukturu u koju ce da se upise status fajlova
            if(lstat(putanja, &st)==0){ //ako je proslo i upisalo se
                const char *tacka=strrchr(ime, '.'); //strrchr trazi poslednje pojavljivanje tacke u imenu, dabi videli tip fajla
                if(S_ISDIR(st.st_mode)){
                    processdir(putanja,ekstenzija); //ako je direktorijum rekurzivno pozivmo i saljemo sad novu putanju i ekstenziju
                }
                else if(S_ISREG(st.st_mode) && tacka!=NULL && strcmp(tacka+1, ekstenzija)==0){ //tacka pokazuje na karatker . a nam atreba karakter posle
                    printf("%s %ld bajtova\n", putanja, (long)st.st_size);
                    broj++;
                    velicina += st.st_size;
                }
            }
            free(putanja);
        }
    }
    closedir(dp);
    return NULL;
}

int main(int argc, char *argv[]){
    if (argc != 3)
        return 1;

    char *dir=realpath(argv[1], NULL);
    if (dir == NULL)
        return 1;

    //ekstenzija se zadaje bez tacke
    processdir(dir, argv[2]);
    free(dir);
    printf("Ukupan broj datoteka: %d\nUkupna velicina: %ld bajtova\n", broj, velicina);
    return 0;
}

