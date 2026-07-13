#ifndef TICKET_H
#define TICKET_H

#include <time.h>
#include "config.h"

/* ------------------------------- Types ------------------------------------ */
typedef enum { VIP, ORDINAIRE } Categorie;

typedef struct Ticket {
    int identifiant;
    char nom[TAILLE_NOM];
    time_t horodatage;
    Categorie categorie;
    struct Ticket *suivant;
} Ticket;

/* ============================================================================
 *  MODULE : Ticket
 * ============================================================================
 */
Ticket *ticket_creer(const char *nom, Categorie categorie);

#endif /* TICKET_H */
