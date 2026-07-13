#include <stdio.h>
#include "etat.h"
#include "actions.h"
#include "saisie.h"

/* ------------------------------ Etat global --------------------------------
 * Ces variables sont declarees "extern" dans etat.h et utilisees par
 * actions.c et scheduler.c ; elles sont definies une seule fois ici.
 * ---------------------------------------------------------------------------
 */
FileAttente fileVIP;
FileAttente fileOrdinaire;
int compteurVIPConsecutifs = 0;
Statistiques stats = {0, 0, 0, 0};

int main(void) {
    file_initialiser(&fileVIP);
    file_initialiser(&fileOrdinaire);

    int choix;
    do {
        afficher_menu();
        choix = lire_entier("Votre choix : ");
        switch (choix) {
            case 1: action_accueil_client();        break;
            case 2: action_prendre_ticket();         break;
            case 3: action_ajouter_client();         break;
            case 4: action_appeler_prochain();       break;
            case 5: action_afficher_statistiques();  break;
            case 6: action_gerer_vip();              break;
            case 7: action_gerer_ordinaires();       break;
            case 8:
                printf("\nFermeture du systeme. A bientot.\n");
                break;
            default:
                printf("Choix invalide, veuillez reessayer.\n");
        }
    } while (choix != 8);

    liberer_toutes_les_files();
    return 0;
}
