#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sequence.h"
#include "hash.h"
#define Lg_N_gramme 3
#define TAILLE (Lg_N_gramme+1) // définir TAILLE=la taille de Lg_N_gramme +1

static char *masequence[TAILLE];  //définit un tableau statique de pointeurs de chaînes de caractères
// char * matablehashage[];
static int position_courante=0; //on initialise la position courante à 0
static int position_iterateur; // on déclare la position de l'itérateur


// initialise le N-grammebavec des mots vides
void sequence_initialize(struct strhash_table * ht){
    const char * s=""; //on initialise le mot vide 
    char * t = strhash_wordAdd(ht, s); //on ajoute le mot (vide) dans notre table de hashage  //strhash_wordAdd vérifie si la copie est déjà dedans si elle n'y pas on lui donne l'adresse de la copie 
    for (int i =0;i<TAILLE; i++){ //on parcourt toute la séquence 
        masequence[i]=t; //on pointe toute les cases de la séquence vers la case du mot vide 
        // printf("sequence[%d]= '%s'\n", i, sequence[i]);
    }
position_courante=0;
}

// ---------------------------------------------------------
// Gestion de l'iterateur permettant de parcourir le N-gramme
// initialise l'iterateur sur le premier mot du N-gramme courant
void sequence_itStart(void){
    position_iterateur = (position_courante + 1) %(TAILLE); //on initialise l'itérateur (l'index de la première case juste après la case vide)
}


// retourne le mot correspondant a la position de l iterateur
// avance la position de l'eterateur.
const char * sequence_itNext(void){
    const char *ma_valeur = masequence[position_iterateur];  //ma_valeur contient l'adresse de la copie du mot.
    position_iterateur = (position_iterateur + 1) % (TAILLE);
    return ma_valeur;
}


// test si l'iterateur est a la fin du N-gramme
int sequence_itHasNext(void){ // il faut retourner 3 vrai 
    return (position_iterateur != position_courante );
}


// ---------------------------------------------------------
// Nouveau mot de fin du prochain N-gramme
// definit le nouveau mot qui entrera dans le N-gramme
void sequence_addWord( const char * word, struct strhash_table * ht ){
    char * ajout_mot = strhash_wordAdd(ht, word); //on ajoute le mot dans notre table de hashage 
    masequence[position_courante] = ajout_mot;//on ajoute le mot dans notre séquence à la position courante 
    
}

// retourne le nouveau mot qui entrera dans le N-gramme
const char * sequence_nextWord(void){
    return masequence[position_courante];// on retourne le mot qu'on a ajouté dans la case de la position courante 
}


// avance le N gramme pour integrer le nouveaua mot ecrit 
void sequence_progress (void){
    position_courante = (position_courante + 1) % (TAILLE); //la position courante avance d'une case (ou revient au début tableau circulaire)
    // position_iterateur = (position_iterateur + 1) % taille; 
}

// ---------------------------------------------------------
// Debug
// affiche le N-gramme courant, les mots sont séparés par des '/'
void sequence_print(void){
    sequence_itStart();
    while(sequence_itHasNext()){
        const char *p = sequence_itNext();
        printf("%s",p); //on rajoute le mot suivant tant qu'on n'est pas encore arrivé au mot vide 
        if(sequence_itHasNext()){
            printf("/"); //on rajoute / que s'il y a un mot juste après (si le prochain case est la case courante on rajoute pas /)
        }
    }
}

// sequence sous forme d une chaine por le test
char * sequence_printInTab(void){ // on prend un tableau statique de 300 carac et on retourne ce tableau qui se réinitialise à chaque fois au lieu de faire un free si on alloue un tableau
    static char ma_chaine[300];
    ma_chaine[0]='\0';
    sequence_itStart();
    while(sequence_itHasNext()){
        const char *v = sequence_itNext();
        strcat(ma_chaine, v); //on concatène la chaine avec le mot qui vient après tant qu'on est pas encore arrivé à la case vide 
        if(sequence_itHasNext()){
            strcat(ma_chaine, " ");  //on rajoute un espace après la chaine si on est pas encore arrivé à la fin (à chaque fois qu'il y a un mot après)
        } 
    }
    return ma_chaine;
}




