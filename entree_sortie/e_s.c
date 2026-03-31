#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "sequence.h"
#include "arbre.h"
#include "hash.h"

#define MAX_WORD_LENGTH 256

// Fonction pour lire le texte et construire l'arbre
void process_input(struct noeud *racine, struct strhash_table *ht) {
    char word[MAX_WORD_LENGTH] = {0};
    int index = 0;
    char c;
    struct noeud *noeud_courant = racine;

    printf("Tapez votre texte :\n");

    while ((c = getchar()) != EOF) { //Lire les caractères (getchar() : Lit un caractère à la fois.)
        if (isalnum(c)) { //Vérifie si le caractère c est une lettre ou un chiffre.
            word[index++] = c;
        } else if (c == '\n' || isspace(c) || ispunct(c)) { //vérifier si c'est un saut de ligne ou un espace ou une ponctuation
            if (index > 0) {
                word[index] = '\0';
                sequence_addWord(word, ht); 
                chercher_ou_ajouter_mot(noeud_courant, word, ht);
                sequence_progress();
                index = 0;
            }
            if (c == '\t') { // tabulation qui est une prédiction 
                sequence_print();
                printf("\nPrédiction pour le prochain mot : ");
                const char *mot_pred = mot_max_occur(noeud_courant);
                printf("%s\n", mot_pred ? mot_pred : "#empty#");
                printf("Appuyez sur ENTER pour accepter ou tapez un autre mot : ");
                char prediction[MAX_WORD_LENGTH];
                fgets(prediction, MAX_WORD_LENGTH, stdin);
                prediction[strcspn(prediction, "\n")] = '\0';
                if (strlen(prediction) == 0 && mot_pred) {
                    strcpy(word, mot_pred);
                } else if (strlen(prediction) > 0) {
                    strcpy(word, prediction);
                }
                sequence_addWord(word, ht);
                chercher_ou_ajouter_mot(noeud_courant, word, ht);
                sequence_progress();
            }
        }
    }
}

// Fonction pour sauvegarder l'arbre dans un fichier
void save_database(FILE *file, struct noeud *node, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; i++) fprintf(file, "\t");
    if (!node->fils || node->fils->taille == 0) {
        fprintf(file, "[p=%u --> '%s']\n", node->nb_occur, node->mot ? node->mot : "#empty#");
    } else {
        fprintf(file, "[\n");
        for (unsigned int i = 0; i < node->fils->taille; i++) {
            struct noeud *child = (struct noeud *)get_element(node->fils, i);
            save_database(file, child, depth + 1);
        }
        for (int i = 0; i < depth; i++) fprintf(file, "\t");
        fprintf(file, "]\n");
    }
}

// Fonction pour charger la base de données depuis un fichier
struct noeud *load_database(FILE *file, struct strhash_table *ht) {
    char ligne[256];
    struct noeud *racine = NULL;
    struct noeud *courant = NULL;
    struct noeud *parents[128] = {NULL};
    int profondeur_precedente = -1;

    while (fgets(ligne, sizeof(ligne), file)) {
        char mot[MAX_WORD_LENGTH];
        unsigned int nb_occur;
        int profondeur= 0;

        // Calculez la profondeur (nombre de tabulations au début)
        while (ligne[profondeur] == '\t') profondeur++;
        char *contenu = ligne + profondeur;

        // Lire le mot, le nombre d'occurrences et la profondeur depuis la ligne
        if (sscanf(contenu, "%s %u %d", mot, &nb_occur, &profondeur) != 3) {
            fprintf(stderr, "Erreur de format dans le fichier : %s\n", ligne);
            continue;
        }

        // Créer le nouveau nœud
        struct noeud *nouveau = malloc(sizeof(struct noeud));
        if (!nouveau) {
            fprintf(stderr, "Erreur d'allocation mémoire.\n");
            return NULL;
        }

        nouveau->mot = strdup(mot);
        nouveau->nb_occur = nb_occur;
        nouveau->fils = malloc(sizeof(struct ma_table_dynam));
        if (!nouveau->fils) {
            fprintf(stderr, "Erreur d'allocation mémoire pour les fils.\n");
            free(nouveau);
            return NULL;
        }
        // Initialiser la table dynamique
        init_table_dynamique(nouveau->fils);

        if (profondeur == 0) {
            // Nœud racine
            racine = nouveau;
        } else if (profondeur > profondeur_precedente) {
            // Nouveau nœud enfant du nœud courant
            ajouter_fils(courant->fils, nouveau);
        } else {
            // Remonter à la bonne profondeur et ajouter en tant que frère
            struct noeud *parent = parents[profondeur - 1];
            if (parent) {
                ajouter_fils(parent->fils, nouveau);
            } else {
                fprintf(stderr, "Erreur d'arbre : parent manquant pour %s\n", mot);
                free(nouveau);
                continue;
            }
        }

        // Mettre à jour le nœud courant et la pile des parents
        courant = nouveau;
        parents[profondeur] = nouveau;
        profondeur_precedente = profondeur;
    }

    return racine;
}