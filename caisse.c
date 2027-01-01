//MODULE 1 : CAISSE
//caisse.c
//Responsable : COURRIAS CLEMENT

#include <stdio.h>
#include <stdlib.h>
#include "caisse.h"
#include "boissons.h"

//Saut de ligne pour la lisibilit�
void saut_ligne()
{
    printf("/**********************************************************/\n");
}

//Proc�dure d'initialisation du fond de caisse
void caisse_init(Caisse caisse[])
{
    saut_ligne();

    Caisse piece;

    //Stock des pieces de 2 euros
    printf("Entrer le nombre de piece de 2 euros : ");
    scanf("%d", &piece.stock);
    piece.valeur = 200;
    caisse[0] = piece; //Initialise � l'indice 0 les pi�ces de 2 euro

    //Stock des pieces de 1 euros
    printf("Entrer le nombre de piece de 1 euro : ");
    scanf("%d", &piece.stock);
    piece.valeur = 100;
    caisse[1] = piece; //Initialise � l'indice 1 les pi�ces de 1 euro

    //Stock des pieces de 0.50 euros
    printf("Entrer le nombre de piece de 50 centimes : ");
    scanf("%d", &piece.stock);
    piece.valeur = 50;
    caisse[2] = piece; //Initialise � l'indice 2 les pi�ces de 0.50 euro

    //Stock des pieces de 0.20 euros
    printf("Entrer le nombre de piece de 20 centimes : ");
    scanf("%d", &piece.stock);
    piece.valeur = 20;
    caisse[3] = piece; //Initialise � l'indice 3 les pi�ces de 0.20 euro

    //Stock des pieces de 0.10 euros
    printf("Entrer le nombre de piece de 10 centimes : ");
    scanf("%d", &piece.stock);
    piece.valeur = 10;
    caisse[4] = piece; //Initialise � l'indice 4 les pi�ces de 0.10 euro

    //Stock des pieces de 0.05 euros
    printf("Entrer le nombre de piece de 5 centimes : ");
    scanf("%d", &piece.stock);
    piece.valeur = 5;
    caisse[5] = piece; //Initialise à l'indice 5 les pieces de 0.05 euro
}

//Procedure d'affichage du fond de caisse sous forme (valeur pi�ce : stock)
//Si le code rentre est le code propri�taire, alors affiche le fond de caisse
void caisse_etat(int code, int code_proprietaire, Caisse caisse[])
{
    saut_ligne();

    if(code == code_proprietaire)
    {
        for(int i=0; i<6; i++)
        {
            printf("Nombre de pieces de %d euros : %d \n", caisse[i].valeur, caisse[i].stock); //Affiche le stock de chaque pi�ces ligne par ligne
        }
    }
    else
    {
        printf("Code Incorrect\n");
    }
}

//Fonction de calcul de la somme donn�e
//Encaisse les pi�ces une par une jusqu'a ce que la somme donn�e soit sup�rieur ou �gal au prix de la boisson
int encaissement(int prix)
{
    int choix = 0, somme = 0;
    printf("Pour payer avec 2 euro          tapez 1\n");
    printf("Pour payer avec 1 euro          tapez 2\n");
    printf("Pour payer avec 50 centimes     tapez 3\n");
    printf("Pour payer avec 20 centimes     tapez 4\n");
    printf("Pour payer avec 10 centimes     tapez 5\n");
    printf("Pour payer avec 5 centimes      tapez 6\n");
    while(somme < prix)
    {
        scanf("%d", &choix);
        switch(choix)
        {
        case 1:
            somme = somme + 200; //Ajoute 2 euro
            break;
        case 2:
            somme = somme + 100; //Ajoute 1 euro
            break;
        case 3:
            somme = somme + 50; //Ajoute 0.50 euro
            break;
        case 4:
            somme = somme + 20; //Ajoute 0.20 euro
            break;
        case 5:
            somme = somme + 10; //Ajoute 0.10 euro
            break;
        case 6:
            somme = somme + 5; //Ajoute 0.05 euro
            break;
        default:
            printf("Erreur de saisie\n");
            break;
        }
        printf("somme donnee : %d \n", somme); //Affiche la somme total donn�e � chaque nouvelle pi�ce
    }
    return somme;
}

//Proc�dure de calcul de la somme � rendre
//Prend en param�tre la somme � rendre et le fond de caisse
int rendu(int somme_a_rendre, int paiement, Caisse caisse[])
{
    saut_ligne();

    Caisse rendu[6]; //Initialisation d'un fond de caisse pour si remboursement impossible
    int pieces, somme_rendu = 0;
    //Parcours de chaque pi�ces
    for(int i=0; i<6; i++)
    {
        pieces = 0;

        //Si la pi�ce est en stock et est inf�rieur ou egal � la somme � rendre
        //L'ajoute � la somme rendue
        while(caisse[i].stock>0 && somme_a_rendre/caisse[i].valeur>0)
        {
            somme_a_rendre = somme_a_rendre - caisse[i].valeur; //Soustrait la somme � rendre par la pi�ce qui viens d'�tre rendue
            pieces = pieces + 1;                                //Augmente de 1 le compteur de la m�me pi�ce � rendre
            caisse[i].stock = caisse[i].stock - 1;              //Soustrait de 1 le stock de la pi�ce acuelle
            somme_rendu = somme_rendu + caisse[i].valeur;       //Augmente la somme rendue de la valeur de la pi�ces actuelle
        }
        rendu[i].stock = pieces; //Ajoute au nouveau fond de caisse le nombre de pi�ces rendue

    }

    //Rend le surplus de monnaie si possible
    //Sinon rend la monnaie encaiss�e avant
    if(somme_a_rendre == 0)
    {
        printf("Paiement effectue, voici votre rendu de monnaie : %d centimes\n", somme_rendu);
        return 1;
    }
    else
    {
        for(int i=0; i<6; i++)
        {
            caisse[i].stock = caisse[i].stock + rendu[i].stock; //Remet les pi�ces rendues dans le fond de caisse d'origine gr�ce au fond de caisse cr�e (rendu)
        }
        printf("Paiement reffuse, rendu de monnaie impossible voici le remboursement : %d centimes\n", paiement);
        return 0;
    }
}

//Proc�dure de service de la boisson
//Prend en param�tre le catalogue des boissons, le fond de caisse et le choix du client
void service(Boisson catalogue[], Caisse caisse[], int choix)
{
    saut_ligne();

    int paiement, somme_a_rendre;

    //Si la boisson demand�e est en stock, lance la proc�dure de vente (encaissement, calcul de rendu)
    //Sinon affiche l'indisponibilit�e de la boisson
    if(catalogue[choix].stock > 0)
    {
        paiement = encaissement(catalogue[choix].prix);  //Encaissement
        somme_a_rendre = paiement-catalogue[choix].prix; //Calcul de la somme � rendre
        if(rendu(somme_a_rendre, paiement, caisse)==1) //Calcul du rendu de monnaie
        {
            catalogue[choix].stock = catalogue[choix].stock-1;
        }
    }
    else
    {
        printf("Boisson indisponible\n");
    }
}

