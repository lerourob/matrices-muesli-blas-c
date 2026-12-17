/* data_loader.h - fonctions utilitaires pour charger matrices et vecteurs depuis fichier texte */
#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <blas/mat.h>

#include <stdio.h>

/**
 * Charge un vecteur depuis le fichier path
 * @param[in] path : nom du fichier à charger
 * @param[out] v : où écrire le vecteur alloué (libérer avec vec_delete si succès, NULL si erreur)
 * @return 0 si succès, -1 si erreur (fichier introuvable, format invalide, données 2D, etc.)
 * @pre : path != NULL
 * @pre : v != NULL
 */
int vec_load( const char *path, vec_t *v );

/**
 * Charge une matrice depuis le fichier path
 * @param[in] path : nom du fichier à charger
 * @param[out] m : où écrire la matrice allouée (libérer avec mat_delete si succès, NULL si erreur)
 * @return 0 si succès, -1 si erreur (fichier introuvable, format invalide, dims != 2, etc.)
 * @pre : path != NULL
 * @pre : m != NULL
 */
int mat_load( const char *path, mat_t *m );

#endif
