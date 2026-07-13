#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "journal.h"
#include "config.h"

void journal_ecrire(const char *evenement, const Ticket *t, long tempsAttente) {
    FILE *f = fopen(FICHIER_JOURNAL, "a");
    if (f == NULL) return; /* journalisation best-effort, ne bloque pas le programme */
    time_t maintenant = time(NULL);
    char horodatageStr[26];
    ctime_r(&maintenant, horodatageStr);
    horodatageStr[strcspn(horodatageStr, "\n")] = '\0';
    fprintf(f, "[%s] %s - Ticket #%d (%s) - %s - attente=%lds\n",
            horodatageStr, evenement, t->identifiant, t->nom,
            (t->categorie == VIP) ? "VIP" : "ORDINAIRE", tempsAttente);
    fclose(f);
}
