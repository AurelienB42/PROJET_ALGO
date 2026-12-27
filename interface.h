/* interface.h
 * Responsable : BERHAULT Aurélien */

#ifndef INTERFACE_H
#define INTERFACE_H

#include "boissons.h"

#define CODE_MIN 1000        /* le code proprietaire a 4 chiffres */
#define CODE_MAX 9999
#define QUANTITE_MAX 100     /* nombre maximum de boissons par saisie */

/* Demande un entier entre min et max, redemande tant que c'est invalide */
int lire_entier(int min, int max);

/* Demande le stock de chaque boisson (au demarrage) */
void saisir_stocks(Boisson catalogue[]);

/* Fait choisir le code proprietaire (au demarrage) et le renvoie */
int saisir_code(void);

/* Demande le code. Renvoie 1 s'il est bon, sinon 0 */
int verifier_code(int code_proprietaire);

/* Affiche les boissons (1 a 5) puis les choix 8 et 9 */
void afficher_menu(Boisson catalogue[]);

/* Ajoute des boissons au stock (proprietaire) */
void approvisionner(Boisson catalogue[]);

/* Menu proprietaire (choix 9).
   Renvoie 1 s'il faut arreter la machine, sinon 0 */
int menu_proprietaire(Boisson catalogue[]);

#endif
