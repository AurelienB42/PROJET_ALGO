#include <stdio.h>
#include "caisse.h"
#include "boissons.h"
#include "interface.h"
#include "stats.h"

int main() {
	Boisson catalogue[NB_BOISSONS];
	Caisse caisse[6];
	int stop = 0;
	int code_proprio;

	// Initialisation
	boissons_init(catalogue);
	caisse_init(caisse);
	saisir_stocks(catalogue);
	code_proprio = saisir_code();

	//Code principal
	int choix;
	do {
		afficher_menu(catalogue);
		choix = lire_entier(1, 9);
		switch (choix) {
		case 1:
			service(catalogue, caisse, choix - 1);
			break;
		case 2:
			service(catalogue, caisse, choix - 1);
			break;
		case 3:
			service(catalogue, caisse, choix - 1);
			break;
		case 4:
			service(catalogue, caisse, choix - 1);
			break;
		case 5:
			service(catalogue, caisse, choix - 1);
			break;
		case 6: 
			printf("Choix invalide");
			break;
		case 7: 
			printf("Choix invalide");
			break;
		case 8:
			if (verifier_code(code_proprio)) {
				caisse_etat(code_proprio, code_proprio, caisse);
			}
			break;
		case 9: 
			if (verifier_code(code_proprio)) {
				stop = menu_proprietaire(catalogue);
			}
			break;
		}
	} while (stop == 0);
	
	
	printf("\n Merci et aurevoir !");
	return 0;
}