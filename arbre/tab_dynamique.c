#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tab_dynamique.h"
#include "hash.h"

// Fonction pour créer un tableau dynamique
ma_table_dynam* creation_table(unsigned int taille_debut, unsigned fac_agrandiss) {
    ma_table_dynam *ma_table;
    if ((ma_table= (ma_table_dynam*)malloc(sizeof(ma_table_dynam)))==NULL) {//on alloue de la mémoire pour le tableau  //ma_table pas allouée 
        return NULL;
    }
    if ((ma_table->elt_tab= (void**)malloc(taille_debut * sizeof(void*))) == NULL) { //on alloue de la mémoire pour les données 
        free(ma_table);
        return NULL;
    }
    // Initialiser toutes les cases du tableau à NULL
    for (unsigned int i = 0; i < taille_debut; i++) {
        ma_table->elt_tab[i] = NULL;
    }
    ma_table->taille = 0;
    ma_table->taillemax = taille_debut;
    ma_table->facteur_agrandiss = fac_agrandiss;
    return ma_table;
}

void destruction_de_ma_table(ma_table_dynam *ma_table) {
    free(ma_table->elt_tab);  // Libérer les données
    free(ma_table);        // Libérer la structure
}

// Fonction pour agrandir le tableau dynamique
void ajout_de_taille(ma_table_dynam *ma_table) {
    unsigned int nouvelleTailleMax = ma_table->taillemax * ma_table->facteur_agrandiss;  //à chaque fois on multiplie la taille de la table 
    void **new_elt = (void**)malloc(nouvelleTailleMax * sizeof(void*));      // on crée un poiteur où on stocke l'adresse du tableau avec la nouvelle taille / on alloue nouvelleTailleMax éléments  
    if (new_elt==NULL) {
        return; //allocation mémoire pour l'agrandissement échouée.
    }
    // Copier les anciennes données
    for (unsigned int i = 0; i < ma_table->taillemax; i++) {
        new_elt[i] = ma_table->elt_tab[i];
    }
    // Initialiser les nouvelles cases à NULL
    for (unsigned int i = ma_table->taillemax; i < nouvelleTailleMax; i++) {
        new_elt[i] = NULL;
    }
    free(ma_table->elt_tab);        // Libérer l'ancienne mémoire
    ma_table->elt_tab = new_elt; // Pointer vers la nouvelle mémoire
    ma_table->taillemax = nouvelleTailleMax;
}


// Fonction pour ajouter un élément à la fin du tableau
void insert_element_fin(ma_table_dynam *ma_table, void *element) {
    if (ma_table->taille >= ma_table->taillemax) {
        ajout_de_taille(ma_table); // Agrandir si nécessaire
    }
    ma_table->elt_tab[ma_table->taille] = element; // Ajouter l'élément
    ma_table->taille++;                         // Augmenter la taille significative
}


// Fonction pour insérer un élément à un indice donné
void insert_element(ma_table_dynam *ma_table, unsigned int indice, void *element) {

    // Si l'indice est en dehors de la taille significative, remplir les cases intermédiaires avec NULL
    if (indice >= ma_table->taille) {
        if (indice >= ma_table->taillemax) {
            // Agrandir si l'indice dépasse la taille max
            while (indice >= ma_table->taillemax) {
                ajout_de_taille(ma_table);
            }
        }
        for (unsigned int i = ma_table->taille; i < indice; i++) {
            ma_table->elt_tab[i] = NULL;
        }
        ma_table->taille = indice + 1; // Ajuster la taille significative
        // Insérer l'élément à l'indice spécifié
        ma_table->elt_tab[indice] = element;
    }
}

void insert_element_decalage(struct ma_table_dynam *ma_table, unsigned int indice, void *element){
    
    // Décaler les éléments vers la droite pour faire de la place
    for (unsigned int i = ma_table->taille; i > indice; i--) { //ici j'ai prit l'indice qui égale à la taille donc par ex taille=9 indice de base 8 devient 9 donc j'ai augmenté la taille de 1 automatiquement 
        // Si le décalage dépasse la taille max
        if (i >= ma_table->taillemax) {
            ajout_de_taille(ma_table);
        }
        ma_table->elt_tab[i] = ma_table->elt_tab[i - 1]; //je mets dans la case d'après l'élement qu'il y avait dans la case d'avant 
    }
    // Insérer l'élément à l'indice spécifié
    ma_table->elt_tab[indice] = element;
    ma_table->taille++;  // Augmenter la taille significative de 1
}



// Fonction pour insérer un élément en écrasant ce qui se trouve à l'indice donné
void insert_element_ecrase(ma_table_dynam *ma_table, unsigned int indice, void *element) {

    // Vérifier si l'indice est dans la taille actuelle (taille significative)
    if (indice < ma_table->taille) {
        // Remplacer l'élément existant à l'indice spécifié
        ma_table->elt_tab[indice] = element;
    } else {
        printf("Erreur d'écrasement car l'indice dépasse la taille significative ! utilise la fonction de décalage ou d'ajout à la fin\n");
    }
}

// Fonction pour récupérer un élément à un indice donné
void* get_element(ma_table_dynam *ma_table, unsigned int indice) {
    if (indice >= ma_table->taille) {
        printf("Erreur : indice hors limites.\n");
        return NULL;
    }
    return ma_table->elt_tab[indice];
}

// Fonction pour obtenir la taille significative et la taille maximale du tableau
void get_sizes(ma_table_dynam *ma_table, unsigned int *taille, unsigned int *taillemax) {
    *taille = ma_table->taille;
    *taillemax = ma_table->taillemax;
}
// Fonction de comparaison pour les entiers
int comparer_int(void *a, void *b) {
    return (*(int *)a) - (*(int *)b);
}

// Fonction de comparaison pour des chaînes de caractères
int comparer_char(void *a, void *b) {
    return strcmp((char *)a, (char *)b);
}

//Recherche de la position d’un élément dans le tableau. fonction comparer 
int rechercher(ma_table_dynam *ma_table, void *element, int (*comparer)(void *, void *)) {
    //for (unsigned int i = 0; i < ma_table->taille; i++) {
    //    if (comparer(ma_table->elt_tab[i], element) == 0) {
    //        return i;  // Retourne l'indice si l'élément est trouvé
    //    }
    //}
    //return -1;  // si l'elt n'est pas présent

    for (unsigned int i = 0; i < ma_table->taille; i++) {
        if (ma_table->elt_tab[i] != NULL && comparer(ma_table->elt_tab[i], element) == 0) {
            return i;  // Retourne l'indice si l'élément est trouvé
        }
    }

    return -1; 
    
}

// Fonction pour afficher les éléments du tableau (en supposant des entiers)
void print_table(ma_table_dynam *ma_table, void (*print_element)(void *)) {
    for (unsigned int i = 0; i < ma_table->taille; i++) {
        void *element = get_element(ma_table, i);
        if (element == NULL) {
            //printf("Élément à l'indice %u : NULL\n", i);
            printf("NULL\n");
        } else {
            print_element(element);
        }    }
}


