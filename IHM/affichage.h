#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <gtk/gtk.h>

// Déclarations des fonctions
void initialiser(GtkApplication *app);
void quitter(GtkWidget *widget, gpointer data);
void ouvrir_fichier(GtkWidget *widget, gpointer data);
void sauvergarde(GtkWidget *widget, gpointer data);
void fichier_det(GtkWidget *widget, gpointer data);

#endif // AFFICHAGE_H