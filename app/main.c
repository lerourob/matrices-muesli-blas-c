#include <blas/data_loader.h>

#include <muesli/projected_gradient.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main( void ) {
  int    ret;
  double sum = 0.0;
  mat_t  A;
  vec_t  x_obtained;
  vec_t  y;
  vec_t  x_given;
  vec_t  x_given_prop;
  vec_t  prod_given = NULL;
  vec_t  prod_obtained = NULL;

  ret = mat_load( APP_DATA"muesli_nutrition_matrix.txt", &A );
  if ( ret < 0 ) {
    fprintf( stderr, "Failed to load matrix (%d)\n", ret );
    exit( EXIT_FAILURE );
  }

  //printf( "Nutrition matrix A (%zu x %zu):\n", A->m, A->n );
  

  ret = vec_load( APP_DATA"muesli_target_nutrition_vector.txt", &y );
  if ( ret < 0 ) {
    fprintf(stderr, "Failed to load vector (%d)\n", ret );
    mat_delete( A );
    exit( EXIT_FAILURE );
  }

  printf( "Target vector y (size %zu):\n", y->n );
  vec_print( y ,1); printf( "\n" );

  /* Résolution inverse : retrouver x >= 0 tel que A x ≈ y en utilisant l'algorithme du gradient projeté. */

  ret = projected_gradient_armijo( A, y, &x_obtained, 10000, 1e-6);
  if ( ret < 0 ) {
    fprintf( stderr, "[ Warning ]  Projected gradient did not fully converge.\n" );
  }


  //Affichage du nombre d'iteration afin de comparé :

  /*
  else {
    printf("\nNombre d'iterations effectuees : %d\n", ret);
  }
  */

  //Méthode normal du gradient projeté

  /*
  ret = projected_gradient( A, y, &x_obtained, 10000, 1e-6, 0.0001);
  if ( ret < 0 ) {
    fprintf( stderr, "[ Warning ]  Projected gradient did not fully converge.\n" );
  }
  else {
    printf("\nNombre d'iterations effectuees : %d\n", ret);
  }
  */
  

  printf("\nx_obtained (grams) :\n");
  x_obtained->label = A->col_label;
  vec_print( x_obtained ,1 );
  x_obtained->label =NULL;

  /* Construit le x donné (en grammes) et le normalise en proportions */
  x_given = vec( A->n );
  /* Correspond aux ingrédients dans l'ordre des colonnes d'A :
   * apricots cranberries figs flakes goji nuts seeds
   */
  double given_vals[] = {100.0, 30.0, 80.0, 600.0, 30.0, 80.0, 80.0};
  for ( size_t j = 0 ; j < A->n ; j++ ) x_given->data[ j ] = given_vals[ j ];

  /* normaliser en proportions (somme 1) */
  for ( size_t j = 0 ; j < A->n ; j++ ) sum += x_given->data[ j ];

  x_given_prop = vec_scale( vec( x_given->n ), 1.0 / sum, x_given );

  /* Calcul des produits A * x_given_prop et A * x_obtained */

  /* TODO: Affichez le résultat obtenu et le comparer avec la vérité terrain */

  printf("\nx_obtained (proportion) :\n");
  x_given_prop->label = A->col_label;
  vec_print( x_given_prop ,1 );
  x_given_prop->label =NULL;

  printf("\nvector y obtained :\n");
  prod_obtained=mat_vec_mul_i_j(A,x_obtained);
  prod_obtained->label=y->label;
  vec_print(prod_obtained,1);
  prod_obtained->label=NULL;
  printf( "\n" );

  vec_delete( prod_given );
  vec_delete( prod_obtained );
  vec_delete( x_given );
  vec_delete( x_given_prop );
  vec_delete( x_obtained );
  vec_delete( y );
  mat_delete( A );

  exit( EXIT_SUCCESS );
}
