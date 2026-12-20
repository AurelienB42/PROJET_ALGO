/*
 * boissons.h
 * Responsable : BRAUN Carla
 */

#ifndef BOISSONS_H
#define BOISSONS_H

#define NB_BOISSONS 5       /* nombre de boissons du catalogue */
#define TAILLE_NOM 15       /* taille maximale d'un nom */

typedef struct {
    char nom[TAILLE_NOM];   /* le nom, par exemple "cappuccino" */
    int prix;               /* prix en centimes */
    int stock;              /* nombre de boissons restantes */
} Boisson;

/* Remplit le catalogue (noms et prix du sujet), stocks a 0 */
void boissons_init(Boisson catalogue[]);

/* Renvoie 1 si l'indice est entre 0 et NB_BOISSONS - 1, sinon 0 */
int boissons_indice_valide(int indice);

/* Renvoie 1 si la boisson existe et que son stock est > 0, sinon 0 */
int boissons_disponible(Boisson catalogue[], int indice);

/* Fixe le stock d'une boisson (au demarrage).
   Renvoie 1 si OK, 0 si indice invalide ou quantite negative */
int boissons_definir_stock(Boisson catalogue[], int indice, int quantite);

/* Ajoute des boissons au stock (approvisionnement).
   Renvoie 1 si OK, 0 si indice invalide ou quantite <= 0 */
int boissons_approvisionner(Boisson catalogue[], int indice, int quantite);

/* Retire une boisson du stock (apres une vente).
   Renvoie 1 si OK, 0 si indice invalide ou stock vide */
int boissons_servir(Boisson catalogue[], int indice);

/* Affiche le menu : numero (1 a 5), nom, prix, et (epuise) si besoin */
void boissons_afficher_menu(Boisson catalogue[]);

/* Affiche les stocks (pour le proprietaire) */
void boissons_afficher_stocks(Boisson catalogue[]);

/* Affiche un montant en centimes sous la forme 1,20 EUR */
void boissons_afficher_prix(int centimes);

#endif
