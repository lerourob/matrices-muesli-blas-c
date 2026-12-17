/* mat.h - API simple matrices (representation par lignes) */
#ifndef MAT_H
#define MAT_H

#include <blas/vec.h>

typedef struct {
    size_t   m; /* nombre de lignes */
    size_t   n; /* nombre de colonnes */
    /* représentation pointeur-de-pointeurs :
       data[i] pointe vers la i-ème ligne vue comme un tableau de n doubles
    */
    double **data;
    /* éventuellement les noms des lignes/colonnes */
    char   **col_label;
    char   **row_label;
} *mat_t; /* une variable de type mat_t est un pointeur */

/* Alloue une matrice m x n. */
mat_t mat( size_t m, size_t n );

/* Libère une matrice alloué avec mat_create */
void mat_delete( mat_t A );

/* Transposition : B = A^T */
mat_t mat_transpose( const mat_t A );

mat_t mat_doubler(const mat_t A);

/* Ajoutez les prototypes et contrats des fonctions de multiplication matrice/vecteur :
   1. suivant l'ordre i,j
   2. suivant l'ordre j,i
   3. suivant ce que vous jugerez être l'ordre pertinent par défaut
 */
vec_t mat_vec_mul_i_j(const mat_t A, const vec_t X);
vec_t mat_vec_mul_j_i(const mat_t A, const vec_t X);

/* Affiche une matrice sur stdout, ligne par ligne (valeurs séparées par un espace). */
int mat_fprint( FILE *fp, const mat_t A, int print_labels );
int mat_print( const mat_t A, int print_labels );

#endif
