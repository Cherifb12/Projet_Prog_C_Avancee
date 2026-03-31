#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arbre.h"
#include "hash.h"
#include "tab_dynamique.h"
#include "sequence.h"

// Déclaration de la fonction pour créer un nouveau noeud
struct noeud *noeud_creer(const char *mot) {
    struct noeud *nouveau_n = malloc(sizeof(struct noeud));
    if (!nouveau_n) return NULL;
    nouveau_n->mot = mot;
    nouveau_n->nb_occur = 1;
    nouveau_n->fils = creation_table(2, 2); //on crée la table avec la taille 2 et le facteur d'agrandiss 2 
    return nouveau_n;
}
// Fonction pour libérer un nœud (et ses fils récursivement)
void noeud_destruction(struct noeud *n) {
    if (n == NULL) return;
    for (unsigned int i = 0; i < n->fils->taille; i++) {
        noeud_destruction(get_element(n->fils, i));
    }
    destruction_de_ma_table(n->fils);
    free(n);
}
// Cherche un N-gramme dans l'arbre ou le complète si nécessaire
struct noeud *chercher_ou_completer_seq_n_gramme(struct noeud *racine) {
    struct noeud *n_act = racine;
    sequence_itStart();
    while (sequence_itHasNext()) {
        char *mot_ajout = sequence_itNext();
        unsigned int j;
        int trouve=0;
        for(j =0; j<n_act->fils->taille;j++ ){
            struct noeud  *nv_n = (struct noeud*)n_act->fils->elt_tab[j];
            if(nv_n->mot == mot_ajout){ //fonction de recherche 
                n_act = n_act->fils->elt_tab[j];
                trouve= 1;
                break;
            }
        }
        if(trouve ==0){
            struct noeud *new = noeud_creer(mot_ajout);
            insert_element_fin(n_act->fils, new);
            n_act = new;
        }
        
    }
    return n_act;
}

void chercher_ou_ajouter_mot(struct noeud *dernier_noeud, const char *mot, struct strhash_table *ht) {
    // On cherche ou complète le chemin du N-gramme jusqu'au dernier nœud
    // struct noeud *dernier_noeud = chercher_ou_completer_seq_n_gramme(racine);

    // Comparer directement le mot avec les nœuds fils du dernier nœud
    unsigned int trouve = 0;
    for (unsigned int i = 0; i < dernier_noeud->fils->taille; i++) {
        struct noeud *fils = get_element(dernier_noeud->fils, i);
        if (fils->mot == mot  ) { // Si le mot correspond
            fils->nb_occur++;  // Incrémenter le nombre d'occurrences
            trouve = 1;  // Marquer comme trouvé
            break;
        }
    }

    // Si le mot n'a pas été trouvé, on crée un nouveau nœud et on l'ajoute aux fils
    if (!trouve) {
        struct noeud *nouveau_noeud = noeud_creer(mot); // Créer un nouveau nœud
        nouveau_noeud->nb_occur = 1;  // Initialiser l'occurrence à 1
        insert_element_fin(dernier_noeud->fils, nouveau_noeud);  // Ajouter le nœud aux fils
    }

    // Ajouter le mot à la séquence pour préparer le prochain N-gramme
    sequence_addWord(mot, ht);
}
// Recherche le mot avec le plus grand nombre d'occurrences dans les feuilles accessibles
const char *mot_max_occur(struct noeud *noeud) {
    const char *mot_max = NULL;
    unsigned int max_occur = 0;

    for (unsigned int i = 0; i < noeud->fils->taille; i++) {
        struct noeud *fils = get_element(noeud->fils, i);
        if (fils->nb_occur > max_occur) {
            mot_max = fils->mot;
            max_occur = fils->nb_occur;
        }
    }
    return mot_max;
}