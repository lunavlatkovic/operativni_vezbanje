#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct poruka
{
    long tip;
    int broj;
};

int main(int argc, char *argv[]){
    //prvo dete odredjuje zbir cifara primljenog broja i rez ispisuje na izlazu
    //ako nije primljeno 2 argumenta, fajl za pokretanje i red poruke, izadji
    if (argc != 2)
        return 1;
    //ucitamo broj za red poruke
    int red=atoi(argv[1]); //pretvaramo iz text u intiger prvi argument
    struct poruka p;

    //dok primamo neki broj i dok taj broj nije 0 
    while(msgrcv(red, &p, sizeof(p.broj), 1, 0) >= 0 && p.broj != 0){
        int temp=p.broj; //ucitamo broj u privremenu prom
        int suma=0;
        while(temp>0){
            suma+=temp%10; //sumi dodajemo cifru po cifru od ostatka deljenja sa 10 tj cifre od pozadi na napred
            temp/=10; //temp smanjujemo za tu cifru svaki put
        }
        printf("Broj %d: zbir cifara %d\n", p.broj, suma); //ispisujemo br i zbir
    }
    return 0;
}