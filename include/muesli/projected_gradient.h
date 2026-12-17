/* projected_gradient.h - algorithme du gradient projeté pour la résolution 
 * de systèmes linéaires surdéterminés, sous contraintes de positivité. 
 */
#ifndef PROJECTED_GRADIENT_H
#define PROJECTED_GRADIENT_H

#include <blas/mat.h>


double f(const mat_t A , vec_t X , vec_t Y); //calcul séparé de la fonction f=||AX-Y||²

vec_t grad(const mat_t A, vec_t X, vec_t Y , const mat_t At ); //calcul du gradient à l'aide de la formule donnée

/* Gradient projeté pour min_x ||A x - y||^2 tel que x >= 0.
 * Alloue *x_out en cas de succès (l'appelant libère avec vec_delete).
 */
int projected_gradient(const mat_t A, const vec_t y, vec_t *x_out, size_t max_iter, double tol, double param );

/*Bonus La règle d’Armijo*/
int projected_gradient_armijo(const mat_t A, const vec_t y, vec_t *x_out, size_t max_iter, double tol);

#endif
