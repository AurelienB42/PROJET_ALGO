//MODULE 1 : CAISSE
//caisse.c
//Responsable : COURRIAS CLEMENT

#ifndef CAISSE_H_INCLUDED
#define CAISSE_H_INCLUDED
#include "boissons.h"


//D�finition de la structure Caisse
typedef struct{
    int valeur; //Valeur des pi�ces en centimes(exemple : pour 2 euro, valeur = 200)
    int stock;  //Stock de pi�ces dans la caisse (exemple : si 2 pi�ces de 2 euro, stock = 2)
}Caisse;

void caisse_init(Caisse caisse[]);                                  //Proc�dure d'initialisation du fond de caisse
void caisse_etat(int code, int code_proprietaire, Caisse caisse[]); //Proc�dure d'affichage du fond de caisse sous forme (valeur pi�ce : stock)
int encaissement(int prix);                                         //Fonction de calcul de la somme donn�e
void rendu(int paiement, Caisse caisse[]);                          //Proc�dure de calcul de la somme � rendre
void service(Boisson catalogue[], Caisse caisse[], int choix);      //Proc�dure de service de la boisson

#endif // CAISSE_H_INCLUDED
