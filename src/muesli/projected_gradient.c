/* projected_gradient.c - implémentation du gradient projeté
 */
#include <muesli/projected_gradient.h>

#include <assert.h>
#include <stdlib.h>
#include <math.h>

vec_t grad(const mat_t A, vec_t X, vec_t Y , const mat_t At){ //Calcul du gradient
    assert(A);
    assert(At);
    assert(X);
    assert(Y);
    assert(A->m==Y->n);
    assert(X->n==A->n); // On vérifie que les tailles permettent les calculs
    assert(A->n==At->m && A->m==At->n);
    assert(A->data);
    assert(At->data);
    assert(X->data);
    assert(Y->data);
    vec_t B=vec(A->m); // On cree un matrice temporaire pour les calculs
    assert(B);
    vec_t AX=mat_vec_mul_i_j(A,X); // On cree une matrice temporaire pour les calculs
    vec_sub( B , AX , Y );
    vec_t grad=mat_vec_mul_i_j(At,B); // On cree une matrice temporaire pour les calculs
    assert(grad);
    vec_delete(B);
    vec_delete(AX); //On libere les matrices temporaires
    return grad;
}

double f(const mat_t A , vec_t X , vec_t Y){ //calcul de f
    assert(A);
    assert(X);
    assert(Y);
    assert(A->n==X->n); // On vérifie que les tailles permettent les calculs
    assert(A->m==Y->n);
    vec_t AX=mat_vec_mul_i_j(A,X); // on cree une matrice temporaire pour les calculs
    assert(AX);
    vec_t AXY=vec(Y->n); // On cree une matrice temporaire pour les calculs
    vec_sub(AXY,AX,Y);
    double norme=vec_normcarree(AXY); //On stocke la valeur dans un double
    vec_delete(AXY);
    vec_delete(AX); //On libere les matrices temporaires
    return norme;
}

int projected_gradient( const mat_t A, const vec_t y, vec_t *x_out, size_t max_iter, double tol, double param ) {
    //assert(A) -> inutile car normalement deja vérifié
    assert(y);
    assert(x_out);
    mat_t At=mat_transpose(A); //On calcul la transposee de A avant la boucle pour les performances
    assert(At);
    vec_t x = vec_ones((A)->n); // on initialise le X temporaire avec uniquement des 1
    
    double f_old = f(A, x, y); //création de 2 grandeurs f pour calculer la difference et eventuellement quitter la boucle
    double f_new = 0.0;
    size_t k = 0; // On initialie le compteur d'iterations
    vec_t step = vec(x->n); //on introduit un vecteur step pour des calculs intermediaires
    double alpha=0.0;
    for (k = 0; k < max_iter; k++) {
        alpha=param/(1.0+(double)k);
        vec_t g = grad(A, x, y, At); //on calcul le gradiant
        vec_scale(step, alpha, g); //mutltiplication par le parametre alpha qui est supposee absorber le facteur 2 d'après le sujet
        vec_sub(x, x, step); //difference (on suit le pseudo-code)
        vec_project_positive(x, x);
        f_new = f(A, x, y); // on calcule deja la nouvelle valeur de f, puisqu'on la compare a une autre valeur de f au lieu de recalculer f(x) les deux fois.
        if (fabs(f_new - f_old) < tol) { // test pour savoir si l'autre condition de fin a ete atteinte
            vec_delete(g); //si elle est atteinte, clear g avant de quitter la boucle
            k++; //on doit encore incrementer k pour que l'indexation reste coherente, afin de retourner la bonne valeur
            break; 
        }

        f_old = f_new; // on attribue apres le test une nouvelle valeur a f_old, avant de repeter la boucle
        vec_delete(g); //on clear g avant de repeter la boucle pour eviter les fuites memoires
    }
    vec_delete(*x_out);
    vec_delete(step);//on libere les outils temporaires
    mat_delete(At);
    *x_out = x; //puis l'on attribut x a la valeur pointee par x_out, ce qui permet de "retourner X^(k)"
    return (int)k;
}

int projected_gradient_armijo(const mat_t A, const vec_t y, vec_t *x_out, size_t max_iter, double tol) {
    assert(y && x_out);
    mat_t At = mat_transpose(A); // On calcule la transposée avant la boucle pour optimiser les performances
    assert(At);
    vec_t x = vec_ones(A->n);    // On initialise le vecteur X avec des 1.0
    
   
    const double alpha0 = 1.0; // Pas de départ initial
    const double c = 1e-4;     // Constante de décroissance suffisante (Armijo)
    const double tau = 0.5;    // Facteur de réduction du pas en cas d'échec
    
    double f_old = f(A, x, y);   // Valeur initiale de la fonction objectif
    vec_t x_next = vec(x->n);    // Vecteur temporaire pour stocker le candidat X^(k+1)
    size_t k;

    for (k = 0; k < max_iter; k++) {
        vec_t g = grad(A, x, y, At);       // Calcul du gradient courant
        double norm_g2 = vec_normcarree(g); // Calcul de ||grad f||^2 pour la condition d'Armijo

        double alpha = alpha0; // Réinitialisation du pas à 1.0 à chaque itération
        double f_next = 0.0;

        
        while (1) {
           
            vec_t step = vec_clone(g);     // On clone le gradient pour le calcul intermédiaire
            vec_scale(step, alpha, step);  // Application du pas alpha
            vec_sub(x_next, x, step);      // Descente : x - alpha * g
            vec_project_positive(x_next, x_next); // Projection sur l'ensemble des contraintes (X >= 0)
            vec_delete(step);              // Libération du vecteur temporaire

            
            f_next = f(A, x_next, y); // On évalue la fonction au nouveau point

            
           
            if (f_next <= f_old - c * alpha * norm_g2) //On vérifie la condition d'Armijo
            { 
                break; 
            }

            
            alpha *= tau; //Si la condition échoue, on réduit le pas (multiplication par tau)

            // On sécurise pour éviter une boucle infinie
            if (alpha < 1e-15){
                break; 
            }
                
        }

        
        vec_copy(x, x_next); 
        double f_new = f_next;

        
        if (fabs(f_new - f_old) < tol) {
            vec_delete(g);
            k++; // On incrémente 
            break;
        }

        f_old = f_new; 
        vec_delete(g); //On libération du gradient courant
    }

    // Libération des structures de données temporaires
    vec_delete(x_next);
    mat_delete(At);
    vec_delete(*x_out); 
    *x_out = x;       

    return (int)k; // On retourne le nombre d'itérations réellement effectuées
}