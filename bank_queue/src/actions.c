#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "actions.h"
#include "etat.h"
#include "ticket.h"
#include "journal.h"
#include "saisie.h"
#include "scheduler.h"

void action_accueil_client(void) {
    printf("\n=== Accueil du client ===\n");
    printf("Bienvenue a l'agence UBA Cameroun.\n");
    printf("Merci de patienter, un ticket va vous etre attribue.\n");
}

void action_prendre_ticket(void) {
    char nom[TAILLE_NOM];
    lire_chaine("Nom du client : ", nom, TAILLE_NOM);
    Categorie cat = lire_categorie();
    Ticket *t = ticket_creer(nom, cat);
    file_enfiler((cat == VIP) ? &fileVIP : &fileOrdinaire, t);
    journal_ecrire("ARRIVEE", t, 0);
    printf("Ticket #%d attribue a %s (%s).\n",
           t->identifiant, t->nom, (cat == VIP) ? "VIP" : "Ordinaire");
}

void action_ajouter_client(void) {
    /* Fonctionnellement equivalente a la prise de ticket, mais pensee pour
       un ajout manuel effectue par l'agent (ex. client oriente au guichet) */
    printf("\n=== Ajout manuel d'un client ===\n");
    action_prendre_ticket();
}

void action_appeler_prochain(void) {
    Ticket *t = scheduler_prochain_client(&fileVIP, &fileOrdinaire, &compteurVIPConsecutifs);
    if (t == NULL) {
        printf("\nAucun client en attente. Les deux files sont vides.\n");
        return;
    }
    long attente = (long) difftime(time(NULL), t->horodatage);
    printf("\n>>> Appel du client : Ticket #%d - %s (%s) - attente = %lds\n",
           t->identifiant, t->nom, (t->categorie == VIP) ? "VIP" : "Ordinaire",
           attente);
    stats_enregistrer_traitement(&stats, t, attente);
    journal_ecrire("APPEL", t, attente);
    free(t);
}

void action_afficher_statistiques(void) {
    stats_afficher(&stats, &fileVIP, &fileOrdinaire);
}

static void sous_menu_gestion(FileAttente *f, const char *libelle) {
    int choix;
    do {
        printf("\n--- Gestion des clients %s ---\n", libelle);
        printf("1. Afficher la file %s\n", libelle);
        printf("2. Vider la file %s (annuler tous les tickets en attente)\n", libelle);
        printf("0. Retour au menu principal\n");
        choix = lire_entier("Votre choix : ");
        switch (choix) {
            case 1:
                file_afficher(f, libelle);
                break;
            case 2: {
                int n = 0;
                Ticket *t;
                while ((t = file_defiler(f)) != NULL) {
                    journal_ecrire("ANNULATION", t, 0);
                    free(t);
                    n++;
                }
                printf("%d ticket(s) annule(s) dans la file %s.\n", n, libelle);
                break;
            }
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

void action_gerer_vip(void) {
    sous_menu_gestion(&fileVIP, "VIP");
}

void action_gerer_ordinaires(void) {
    sous_menu_gestion(&fileOrdinaire, "Ordinaire");
}

void liberer_toutes_les_files(void) {
    Ticket *t;
    while ((t = file_defiler(&fileVIP)) != NULL) free(t);
    while ((t = file_defiler(&fileOrdinaire)) != NULL) free(t);
}

void afficher_menu(void) {
    printf("\n============================================================\n");
    printf(" SYSTEME DE GESTION DE FILE D'ATTENTE BANCAIRE - UBA CAMEROUN\n");
    printf("============================================================\n");
    printf("1. Accueil du client\n");
    printf("2. Prendre un ticket (ordre d'arrivee)\n");
    printf("3. Ajouter un client\n");
    printf("4. Appeler le prochain client\n");
    printf("5. Afficher les statistiques\n");
    printf("6. Gerer les clients VIP\n");
    printf("7. Gerer les clients ordinaires\n");
    printf("8. Quitter\n");
}
