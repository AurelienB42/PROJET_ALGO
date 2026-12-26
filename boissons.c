/*boissons.c : module 2 "Boissons"
 * Responsable : BRAUN Carla */

#include <stdio.h>      
#include <string.h>     
#include "boissons.h"

/* ------------------------------------------------------------------
 * boissons_init : prepare le catalogue au lancement du programme.
 * Comme un tableau est passe par adresse, les modifications faites ici
 * sont visibles dans main.
 * ------------------------------------------------------------------ */
void boissons_init(Boisson catalogue[])
{
    int i;

    /* Case 0 : cappuccino a 0,80 EUR = 80 centimes.*/
    strcpy(catalogue[0].nom, "Cappuccino");
    catalogue[0].prix = 80;

    /* Case 1 : expresso a 0,70 EUR */
    strcpy(catalogue[1].nom, "Expresso");
    catalogue[1].prix = 70;

    /* Case 2 : chocolat a 1,20 EUR */
    strcpy(catalogue[2].nom, "Chocolat");
    catalogue[2].prix = 120;

    /* Case 3 : the citron a 1,10 EUR */
    strcpy(catalogue[3].nom, "The citron");
    catalogue[3].prix = 110;

    /* Case 4 : potage a 1,80 EUR */
    strcpy(catalogue[4].nom, "Potage");
    catalogue[4].prix = 180;

    /* Au debut, il n'y a aucune boisson en stock : on met tous les
       stocks a 0. Le proprietaire les saisira ensuite. */
    for (i = 0; i < NB_BOISSONS; i++) {
        catalogue[i].stock = 0;
    }
}

/* ------------------------------------------------------------------
 * boissons_indice_valide : verifie qu'une case du tableau existe.
 * Les cases vont de 0 a 4. Lire catalogue[7] sortirait du tableau
 * et ferait planter le programme : on teste donc avant.
 * Renvoie 1 (vrai) ou 0 (faux).
 * ------------------------------------------------------------------ */
int boissons_indice_valide(int indice)
{
    if (indice >= 0 && indice < NB_BOISSONS) {
        return 1;
    }
    return 0;
}

/* ------------------------------------------------------------------
 * boissons_disponible : peut-on servir cette boisson ?
 * Oui si l'indice existe ET s'il reste au moins une boisson.
 * ------------------------------------------------------------------ */
int boissons_disponible(Boisson catalogue[], int indice)
{
    /* D'abord l'indice : si on lisait catalogue[indice] avec un mauvais
       indice, on sortirait du tableau. */
    if (boissons_indice_valide(indice) == 0) {
        return 0;
    }
    if (catalogue[indice].stock > 0) {
        return 1;
    }
    return 0;
}

/* ------------------------------------------------------------------
 * boissons_definir_stock : fixe le stock d'une boisson (au demarrage).
 * Renvoie 1 si c'est fait (0 accepte), 0 si la valeur est refusee 
 *(negative) : l'interfacepourra ainsi redemander la saisie.
 * ------------------------------------------------------------------ */
int boissons_definir_stock(Boisson catalogue[], int indice, int quantite)
{
    if (boissons_indice_valide(indice) == 0 || quantite < 0) {
        return 0;
    }
    catalogue[indice].stock = quantite;
    return 1;
}

/* ------------------------------------------------------------------
 * boissons_approvisionner : AJOUTE des boissons au stock existant. 
 * Ici on ajoute, on ne remplace pas. Il faut ajouter au moins 1 boisson.
 * ------------------------------------------------------------------ */
int boissons_approvisionner(Boisson catalogue[], int indice, int quantite)
{
    if (boissons_indice_valide(indice) == 0 || quantite <= 0) {
        return 0;
    }
    catalogue[indice].stock = catalogue[indice].stock + quantite;
    return 1;
}

/* ------------------------------------------------------------------
 * boissons_servir : retire UNE boisson du stock apres une vente.
 * Si le stock est vide, on ne retire rien et on renvoie 0 (pas negatif).
 * ------------------------------------------------------------------ */
int boissons_servir(Boisson catalogue[], int indice)
{
    /* boissons_disponible verifie deja l'indice ET le stock */
    if (boissons_disponible(catalogue, indice) == 0) {
        return 0;
    }
    catalogue[indice].stock = catalogue[indice].stock - 1;
    return 1;
}

/* ------------------------------------------------------------------
 * boissons_afficher_prix : affiche un montant en centimes en euros.
 * ------------------------------------------------------------------ */
void boissons_afficher_prix(int centimes)
{
    printf("%d,%02d EUR", centimes / 100, centimes % 100);
}

/* ------------------------------------------------------------------
 * boissons_afficher_menu : affiche la liste que voit le client.
 * On affiche i + 1 car le client compte a partir de 1, alors que le
 * tableau commence a 0 : l'interface devra faire choix - 1.
 * ------------------------------------------------------------------ */
void boissons_afficher_menu(Boisson catalogue[])
{
    int i;

    printf("\n=== Boissons ===\n");
    for (i = 0; i < NB_BOISSONS; i++) {
        printf("%d. %s : ", i + 1, catalogue[i].nom);
        boissons_afficher_prix(catalogue[i].prix);
        /* Si le stock est vide, on previent le client */
        if (catalogue[i].stock == 0) {
            printf(" (epuise)");
        }
        printf("\n");
    }
}

/* ------------------------------------------------------------------
 * boissons_afficher_stocks : affiche le stock de chaque boisson.
 * Reservee au proprietaire
 * ------------------------------------------------------------------ */
void boissons_afficher_stocks(Boisson catalogue[])
{
    int i;

    printf("\n=== Stocks ===\n");
    for (i = 0; i < NB_BOISSONS; i++) {
        printf("%s : %d\n", catalogue[i].nom, catalogue[i].stock);
    }
}
