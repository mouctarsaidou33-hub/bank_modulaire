#ifndef ACTIONS_H
#define ACTIONS_H

/* ============================================================================
 *  MODULE : Actions du menu principal
 * ============================================================================
 */
void action_accueil_client(void);
void action_prendre_ticket(void);
void action_ajouter_client(void);
void action_appeler_prochain(void);
void action_afficher_statistiques(void);
void action_gerer_vip(void);
void action_gerer_ordinaires(void);

void liberer_toutes_les_files(void);
void afficher_menu(void);

#endif /* ACTIONS_H */
