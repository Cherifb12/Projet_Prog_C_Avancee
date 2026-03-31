#include <stdio.h>
#include <stdlib.h>
#include "arbre.h"
#include "hash.h"
#include "io.h"
#include "sequence.h"

int main() {
    struct strhash_table *ht = strhash_create(300);
    struct noeud *racine = noeud_creer("#empty#");

    // Initialisation de la séquence
    sequence_initialize(ht);

    // Simuler des entrées de mots
    const char *mots_creation[] = {
        "petit", "chaperon", "rouge", "petite", "gentille", "chaperon", "rouge"
    };
    int n_mots = sizeof(mots_creation) / sizeof(mots_creation[0]);

    for (int i = 0; i < n_mots; i++) {
        const char *mot = mots_creation[i];

        // Ajout du mot à la séquence et à la table de hachage
        sequence_addWord(mot, ht);
        chercher_ou_ajouter_mot(racine, mot, ht);
    }

    // Processus de saisie avec prédiction
    printf("Processus de saisie :\n");
    process_input(racine, ht);

    // Sauvegarde de la base de données dans un fichier "database.txt"
    FILE *outfile = fopen("database.txt", "w");
    if (outfile) {
        save_database(outfile, racine, 0);
        fclose(outfile);
        printf("Base de données sauvegardée dans 'database.txt'.\n");
    } else {
        fprintf(stderr, "Erreur : Impossible d'ouvrir le fichier de sauvegarde.\n");
    }

    // Affichage de l'arbre pour vérifier le résultat
    //printf("Arbre après ajout des mots :\n");
    //afficher_arbre(racine, 0);  // Vous devez définir cette fonction si elle n'existe pas

    // Chargement de la base de données
    FILE *infile = fopen("database.txt", "r");
    if (infile) {
        struct noeud *nouvelle_racine = load_database(infile, ht);
        fclose(infile);
        printf("Base de données chargée avec succès.\n");
        noeud_destruction(nouvelle_racine);
    } else {
        fprintf(stderr, "Erreur : Impossible d'ouvrir le fichier pour le chargement.\n");
    }

    // Nettoyage de la mémoire
    noeud_destruction(racine);
    strhash_free(ht);
    return 0;
}