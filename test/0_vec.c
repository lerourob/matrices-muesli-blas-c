#include <unitest.h>
#include <blas/vec.h>

#include <stdlib.h>
#include <math.h>

static void add( void ) {
  vec_t expected = vec( 3 );
  vec_t      res = vec( 2 );
  vec_t       v1 = vec( 3 );
  vec_t       v2 = vec( 3 );

  test_suite( "Preconditions" );

  /* Prepare */

  /* Action et vérification */
  test_abort( vec_add( NULL, v1, v2 ), "Result vector must exist" );
  test_abort( vec_add( v1, NULL, v2 ), "First argument vector must exist" );
  test_abort( vec_add( v1, v1, NULL ), "Second argument vector must exist" );
  test_abort( vec_add( res, v1, v2 ), "Result and argument lengths must match" );
  test_abort( vec_add( v1, v2, res ), "Argument lengths must match" );

  vec_delete( res );


  test_suite( "Positive tests" );

  /* Prepare */
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;
  v2->data[ 0 ] = 4.0; v2->data[ 1 ] = 5.0; v2->data[ 2 ] = 6.0;

  expected->data[ 0 ] = 5.0; expected->data[ 1 ] = 7.0; expected->data[ 2 ] = 9.0;
  res = vec( 3 );

  /* Act in Assert */
  test_assert( vec_equal( expected, vec_add( res, v1, v2 ), TOL ), "Can add two vectors" );

  vec_delete( expected );
  vec_delete( v1 );
  vec_delete( res );
  vec_delete( v2 );
}

static void sub( void ) {
  vec_t expected = vec( 3 );
  vec_t      res = vec( 2 );
  vec_t       v1 = vec( 3 );
  vec_t       v2 = vec( 3 );

  test_suite( "Preconditions" );

  /* Prepare */

  /* Act in Assert */
  test_abort( vec_sub( NULL, v1, v2 ), "Result vector must exist" );
  test_abort( vec_sub( v1, NULL, v2 ), "First argument vector must exist" );
  test_abort( vec_sub( v1, v1, NULL ), "Second argument vector must exist" );
  test_abort( vec_sub( res, v1, v2 ), "Result and argument lengths must match" );
  test_abort( vec_sub( v1, v2, res ), "Argument lengths must match" );

  vec_delete( res );


  test_suite( "Positive tests" );

  /* Prepare */
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;
  v2->data[ 0 ] = 4.0; v2->data[ 1 ] = 5.0; v2->data[ 2 ] = 6.0;

  expected->data[ 0 ] = 3.0; expected->data[ 1 ] = 3.0; expected->data[ 2 ] = 3.0;

  res = vec( v1->n );

  /* Act in Assert */
  test_assert( vec_equal( expected, vec_sub( res, v2, v1 ), TOL ), "Can subtract two vectors" );

  vec_delete( expected );
  vec_delete( v1 );
  vec_delete( res );
  vec_delete( v2 );
}

static void equals( void ) {
  vec_t      expected = vec( 3 );
  vec_t           res;
  vec_t            v1 = vec( 3 );

  test_suite( "Preconditions" );

  /* Prepare */
  res = vec( 2 );

  /* Act in Assert */
  test_abort( vec_equal( NULL, v1, TOL ), "First argument vector must exist" );
  test_abort( vec_equal( v1, NULL, TOL ), "Second argument vector must exist" );
  test_abort( vec_equal( v1, res, TOL ), "Argument lengths must match" );

  vec_delete( res );


  test_suite( "Positive tests" );

  /* Prepare */
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;

  expected->data[ 0 ] = 1.0; expected->data[ 1 ] = 2.0; expected->data[ 2 ] = 3.0;

  /* Act in Assert */
  test_assert( vec_equal( v1, expected, TOL ), "Can tell if two vectors are equal" );


  /* Prepare */
  expected->data[ 0 ] = 1.0; expected->data[ 1 ] = 2.0; expected->data[ 2 ] = 3.0+TOL;

  /* Act in Assert */
  test_assert( !vec_equal( v1, expected, TOL ), "Can tell if two vectors are not equal" );

  vec_delete( expected );
  vec_delete( v1 );
}

static void norm( void ) {
  vec_t expected = vec( 3 );
  vec_t       v1 = vec( 3 );

  test_suite( "Preconditions" );

  /* Prepare */

  /* Act in Assert */
  test_abort( vec_norm( NULL ), "Argument vector must exist" );


  test_suite( "Positive tests" );

  /* Prepare */
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;

  /* Act in Assert */
  test_assert( fabs( vec_norm( v1 ) - sqrt( 14 ) ) < TOL, "Can compute a vector norm" );

  vec_delete( expected );
  vec_delete( v1 );
}

static void scaling( void ) {
  vec_t expected = vec( 3 );
  vec_t       v1 = vec( 3 );

  test_suite( "Preconditions" );

  /* Prepare */

  /* Act in Assert */
  test_abort( vec_scale( NULL, 2., v1 ), "Result vector must exist" );
  test_abort( vec_scale( v1, 2., NULL ), "Argument vector must exist" );


  test_suite( "Positive tests" );

  /* Prepare */
  v1->data[ 0 ] = 1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = 3.0;

  expected->data[ 0 ] = 2.0; expected->data[ 1 ] = 4.0; expected->data[ 2 ] = 6.0;

  /* Act in Assert */
  test_assert( vec_equal( expected, vec_scale( v1, 2.0, v1 ), TOL ), "Can scale a vector" );

  vec_delete( expected );
  vec_delete( v1 );
}

static void nonneg( void ) {
  vec_t expected = vec( 3 );
  vec_t       v1 = vec( 3 );

  test_suite( "Preconditions" );

  /* Prepare */

  /* Act in Assert */
  test_abort( vec_project_positive( v1, NULL ), "Argument vector must exist" );
  test_abort( vec_project_positive( NULL, v1 ), "Result vector must exist" );


  test_suite( "Positive tests" );

  /* Prepare */
  v1->data[ 0 ] = -1.0; v1->data[ 1 ] = 2.0; v1->data[ 2 ] = -3.0;

  expected->data[ 0 ] = 0.0; expected->data[ 1 ] = 2.0; expected->data[ 2 ] = 0.0;

  /* Act in Assert */
  test_assert( vec_equal( expected, vec_project_positive( v1, v1 ), TOL ), "Can project a vector on positive orthant" );

  vec_delete( expected );
  vec_delete( v1 );
}


int main( int argc, char *argv[] ) {

  unit_test( argc, argv );

  equals();
  norm();
  add();
  sub();
  scaling();
  nonneg();

  exit( EXIT_SUCCESS );
}
