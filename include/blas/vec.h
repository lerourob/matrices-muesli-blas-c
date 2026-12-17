/* vec.h - vecteur API */
#ifndef VEC_H
#define VEC_H

#ifndef TOL
#define TOL (1e-9)
#endif

#include <stdio.h>
#include <string.h> // pour memcpy

typedef struct {
    size_t  n;
    double *data;
    char  **label;
} *vec_t; /* une variable de type vec_t est un pointeur */

/* Alloue des vecteurs de taille n */
vec_t   vec_create( const size_t n, const double cst ); /* Initialisé avec la valeur cst */
vec_t   vec( const size_t n ); /* Vecteur nul de taille n */
vec_t   vec_ones( const size_t n ); /* Vecteur unitaire de taille n */

/* Copie / clone */
vec_t   vec_copy( vec_t dst, const vec_t src );
vec_t   vec_clone( vec_t v );

/* Libére un vecteur alloué avec vec_create */
void    vec_delete( vec_t v );

/* Compare des vecteurs avec une tolérance tol */
int     vec_equal( const vec_t u, const vec_t v, double tol );

/* Calcule la norme euclidienne d'un vecteur */
double  vec_norm( const vec_t v );
double  vec_normcarree( const vec_t v );

/* Effectue addition, soustraction et multiplication par un scalaire. */
vec_t   vec_add( vec_t res, const vec_t u, const vec_t v );
vec_t   vec_sub( vec_t res, const vec_t u, const vec_t v );
vec_t   vec_scale( vec_t res, const double alpha, const vec_t v );

/* Met à zéro les composantes négatives : x_i = max(x_i, 0) */
vec_t   vec_project_positive( vec_t res, const vec_t v );

/* Vector statistics */
void    vec_stats( const vec_t v, double *mean, double *stdev );

/* Affiche le vecteur sur stdout (une valeur par ligne) */
int     vec_fprint( FILE *fp, const vec_t v, int print_labels );
int     vec_print( const vec_t v, int print_labels );

#endif
