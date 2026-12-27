/* interface.c : module 3 "Interface"
 * Responsable : BERHAULT Aurélien */

#include <stdio.h>
#include "interface.h"

/* Demande un nombre entier entre min et max.
   Redemande tant que la saisie n'est pas valide. */
int lire_entier(int min, int max) {
    int nombre = 0;
    int resultat;
    char c;

    do {
        printf("Entrez un nombre entre %d et %d : ", min, max);
        resultat = scanf("%d", &nombre);

        /* Vide le tampon : lit ce qui reste jusqu'a la touche Entree */
        do {
            scanf("%c", &c);
        } while (c != '\n');

        if (resultat != 1 || nombre < min || nombre > max) {
            printf("Saisie invalide, recommencez.\n");
        }
    } while (resultat != 1 || nombre < min || nombre > max);

    return nombre;
}

/* Demande le stock de depart de chaque boisson. */
void saisir_stocks(Boisson catalogue[]) {
    int quantite;

    printf("\n=== Stocks de depart ===\n");
    for (int i = 0; i < NB_BOISSONS; i++) {
        printf("%s\n", catalogue[i].nom);
        quantite = lire_entier(0, QUANTITE_MAX);
        boissons_definir_stock(catalogue, i, quantite);
    }
}

/* Fait choisir le code proprietaire.
   Le code est renvoye : c'est main qui le garde dans une variable. */
int saisir_code(void) {
    printf("\n=== Choix du code proprietaire (4 chiffres) ===\n");
    return lire_entier(CODE_MIN, CODE_MAX);
}

/* Demande le code et le compare au bon code.
   Renvoie 1 s'il est bon, sinon 0. */
int verifier_code(int code_proprietaire) {
    int code;

    printf("\n=== Code proprietaire ===\n");
    code = lire_entier(CODE_MIN, CODE_MAX);

    if (code == code_proprietaire) {
        return 1;
    }
    printf("Code incorrect.\n");
    return 0;
}

/* Affiche ce que voit le client : les boissons puis les choix 8 et 9. */
void afficher_menu(Boisson catalogue[]) {
    boissons_afficher_menu(catalogue);
    printf("8. Etat de la caisse (proprietaire)\n");
    printf("9. Menu proprietaire\n");
}

/* Le proprietaire choisit une boisson et la quantite a ajouter. */
void approvisionner(Boisson catalogue[]) {
    int numero;
    int quantite;

    boissons_afficher_menu(catalogue);
    printf("\nQuelle boisson ?\n");
    numero = lire_entier(1, NB_BOISSONS);

    printf("Combien en ajouter ?\n");
    quantite = lire_entier(1, QUANTITE_MAX);

    /* Le menu va de 1 a 5 mais le tableau de 0 a 4 : numero - 1 */
    boissons_approvisionner(catalogue, numero - 1, quantite);
    printf("Nouveau stock de %s : %d\n",
           catalogue[numero - 1].nom, catalogue[numero - 1].stock);
}

/* Menu reserve au proprietaire. Le code est verifie avant, dans main.
   Reste affiche tant qu'on ne choisit pas 0 (retour) ou 3 (arret).
   Renvoie 1 s'il faut arreter la machine, sinon 0. */
int menu_proprietaire(Boisson catalogue[]) {
    int choix;

    do {
        printf("\n=== Menu proprietaire ===\n");
        printf("1. Approvisionner\n");
        printf("2. Afficher les stocks\n");
        printf("3. Arreter la machine\n");
        printf("0. Retour\n");
        choix = lire_entier(0, 3);

        if (choix == 1) {
            approvisionner(catalogue);
        } else if (choix == 2) {
            boissons_afficher_stocks(catalogue);
        }
    } while (choix != 0 && choix != 3);

    if (choix == 3) {
        return 1;
    }
    return 0;
}
