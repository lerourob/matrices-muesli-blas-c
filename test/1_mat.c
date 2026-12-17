#include <unitest.h>
#include <blas/mat.h>

#include <stdlib.h>


static mat_t mat_fixture(void) { /* Retourne A = [1 2 3; 4 5 6] */
  mat_t A = mat( 2, 3 );

  A->data[ 0 ][ 0 ] = 1.0;   A->data[ 0 ][ 1 ] = 2.0;   A->data[ 0 ][ 2 ] = 3.0;
  A->data[ 1 ][ 0 ] = 4.0;   A->data[ 1 ][ 1 ] = 5.0;   A->data[ 1 ][ 2 ] = 6.0;

  return A;
}

static void transpose( void ) {
  volatile mat_t A, At;

  test_suite( "Negative tests" );

  test_abort( mat_transpose( NULL ), "Matrix must exist" );


  test_suite( "Positive tests" );

  /* Prepare */
  A  = mat_fixture();

  /* Act in Assert */
  test_assert( ( At = mat_transpose( A ) ) && At->n == A->m && At->m == A->n &&
               At->data[ 0 ][ 0 ] == 1.0 && At->data[ 0 ][ 1 ] == 4.0 &&
               At->data[ 1 ][ 0 ] == 2.0 && At->data[ 1 ][ 1 ] == 5.0 &&
               At->data[ 2 ][ 0 ] == 3.0 && At->data[ 2 ][ 1 ] == 6.0, "Transposed is OK" );

  mat_delete( A );
  mat_delete( At );
}

static void mat_vec_mul_variant_ij(const char *name) {
  volatile mat_t A;
  volatile vec_t v1, v2;

  test_suite("%s",name);
  test_suite("Negative tests");

  test_abort( mat_vec_mul_i_j( NULL, NULL), "Matrix must exist" );


  test_suite( "Positive tests");

  A = mat( 2, 3 );

  A->data[ 0 ][ 0 ] = 1.0;   A->data[ 0 ][ 1 ] = 2.0;   A->data[ 0 ][ 2 ] = 3.0;
  A->data[ 1 ][ 0 ] = 4.0;   A->data[ 1 ][ 1 ] = 5.0;   A->data[ 1 ][ 2 ] = 6.0;

  v1 = vec( 3 );
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;

  /* Prepare */
  v2 = mat_vec_mul_i_j(A, v1);

  /* Act in Assert */
  test_assert( v2 != NULL && v2->n == 2 && v2->data[0] == 14.0 && v2 ->data[1] == 32.0, "Multiplication i-j correcte");

  mat_delete(A);
  vec_delete(v1);
  vec_delete(v2);
}

static void mat_vec_mul_variant_ji(const char* name) {
  volatile mat_t A;
  volatile vec_t v1, v2;

  test_suite("%s", name);

  test_abort( mat_vec_mul_j_i( NULL, NULL), "Matrix must exist" );


  test_suite( "Positive tests");

  A = mat( 2, 3 );

  A->data[ 0 ][ 0 ] = 1.0;   A->data[ 0 ][ 1 ] = 2.0;   A->data[ 0 ][ 2 ] = 3.0;
  A->data[ 1 ][ 0 ] = 4.0;   A->data[ 1 ][ 1 ] = 5.0;   A->data[ 1 ][ 2 ] = 6.0;

  v1 = vec( 3 );
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;

  /* Prepare */
  v2 = mat_vec_mul_j_i(A, v1);

  /* Act in Assert */
  test_assert( v2 != NULL && v2->n == 2 && v2->data[0] == 14.0 && v2 ->data[1] == 32.0, "Multiplication i-j correcte");

  mat_delete(A);
  vec_delete(v1);
  vec_delete(v2);
}



int main( int argc, char *argv[] ) {

  unit_test( argc, argv );

  transpose();
  mat_vec_mul_variant_ij( "i-j" ); /* Multiplication matrice-vecteur classique i-j */
  mat_vec_mul_variant_ji( "j-i" ); /* Multiplication matrice-vecteur variante j-i  */

  exit( EXIT_SUCCESS );
}
