#include <blas/data_loader.h>

#include <unitest.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char  *file;
  union {
    vec_t *v;
    mat_t *m;
  }      parms;
  char  *property;
} io_test_t; /* Même structure pour vec_load() et mat_load(), d'où l'union. */

#ifndef APP_DATA
#define APP_DATA "app/data"
#endif

#ifndef TEST_DATA
#define TEST_DATA "test/data"
#endif

#define STRLEN 1024

static void load_vec( void ) {
  volatile int   ret;
  vec_t v;
  char  test_file[ STRLEN ];

  io_test_t neg_test[ 10 ] = {
    { "not-found"                  , .parms.v = &v, "File must exist" },
    { "header/dims-missing"        , .parms.v = &v, "File must start with dims" },
    { "header/dims-no-semicolon"   , .parms.v = &v, "dims must be followed by :" },
    { "header/dims-empty-val"      , .parms.v = &v, "dims must not be empty" },
    { "header/dims-not-val"        , .parms.v = &v, "dims must start with a number" },
    { "header/dims-neg-val"        , .parms.v = &v, "dims value must be non-negative" },
    { "header/data-missing"        , .parms.v = &v, "data marker must be present" },
    { "header/directive-unknown"   , .parms.v = &v, "Unknown directives are forbidden" },
    { "data/value-missing"         , .parms.v = &v, "All values must be present" },
    { "data/value-not-num"         , .parms.v = &v, "All values must be numbers" },
  };

  io_test_t pos_test[ 6 ] = {
    { "header/dims-Nx1"            , .parms.v = &v, "dims may be N x 1" },
    { "header/dims-1xN"            , .parms.v = &v, "dims may be 1 x N" },
    { "header/dims-N"              , .parms.v = &v, "dims may be N" },
    { "header/data-no-semicolon"   , .parms.v = &v, "data may not be followed by :" },
    { "header/comments-before-data", .parms.v = &v, "Comments may appear before data" },
    { "data/more-values"           , .parms.v = &v, "Supplementary values are ignored" },
  };


  test_suite( "Preconditions" );

  test_abort( vec_load( "foo", NULL ), "Argument vector address must exist" );
  test_abort( vec_load( NULL , &v   ), "File name must exist" );

  test_suite( "Negative tests" );

  for ( volatile size_t t = 0 ; t < sizeof( neg_test ) / sizeof( neg_test[ 0 ] ) ; t++ ) {

    /* Arrange */
    snprintf( test_file, STRLEN, "%s/%s/%s", TEST_DATA, "io/vec", neg_test[ t ].file );

    /* Act */
    ret = vec_load( test_file, neg_test[ t ].parms.v );

    /* Assert */
    test_assert( ret < 0, "%s (%s)", neg_test[ t ].property, neg_test[ t ].file );

    if ( 0 == ret ) vec_delete( v );
  }


  test_suite( "Positive tests" );

  for ( volatile size_t t = 0 ; t < sizeof( pos_test ) / sizeof( pos_test[ 0 ] ) ; t++ ) {

    /* Arrange */
    snprintf( test_file, STRLEN, "%s/%s/%s", TEST_DATA, "io/vec", pos_test[ t ].file );

    /* Act */
    ret = vec_load( test_file, pos_test[ t ].parms.v );

    /* Assert */
    test_assert( 0 == ret && 3 == v->n && NULL == v->label, "%s (%s)", pos_test[ t ].property, pos_test[ t ].file );

    if ( 0 == ret ) vec_delete( v );
  }


  /* Arrange */
  snprintf( test_file, STRLEN, "%s/%s", APP_DATA, "muesli_target_nutrition_vector.txt" );

  /* Act */
  ret = vec_load( test_file, &v );

  /* Assert */
  test_assert( 0 == ret && 8 == v->n, "Can read data from a vector with labels" );
  test_assert( v->label && !strcmp( v->label[ 7 ], "Salt" ), "Can read its labels too" );

  if ( 0 == ret ) {
    if ( 8 == v->n && v->label ) vec_print( v, 1 );

    vec_delete( v );
  }

  return;
}

static void load_mat( void ) {
  volatile int   ret;
  mat_t m;
  char  test_file[ STRLEN ];

  io_test_t neg_test[ 12 ] = {
    { "not-found"                  , .parms.m = &m, "File must exist" },
    { "header/dims-missing"        , .parms.m = &m, "File must start with dims" },
    { "header/dims-no-semicolon"   , .parms.m = &m, "dims must be followed by :" },
    { "header/dims-empty-val"      , .parms.m = &m, "dims must not be empty" },
    { "header/dims-not-val"        , .parms.m = &m, "#rows must be a number" },
    { "header/dims-neg-val"        , .parms.m = &m, "#rows must be non-negative" },
    { "header/dims-not-val2"       , .parms.m = &m, "#cols must be a number" },
    { "header/dims-neg-val2"       , .parms.m = &m, "#cols must be non-negative" },
    { "header/data-missing"        , .parms.m = &m, "data marker must be present" },
    { "header/directive-unknown"   , .parms.m = &m, "Unknown directives are forbidden" },
    { "data/value-missing"         , .parms.m = &m, "All values must be present" },
    { "data/value-not-num"         , .parms.m = &m, "All values must be numbers" },
  };

  io_test_t pos_test[ 3 ] = {
    { "header/data-no-semicolon"   , .parms.m = &m, "data may not be followed by :" },
    { "header/comments-before-data", .parms.m = &m, "Comments may appear before data" },
    { "data/more-values"           , .parms.m = &m, "Supplementary values are ignored" },
  };

  test_suite( "Preconditions" );

  test_abort( mat_load( "foo", NULL ), "Argument matrix address must exist" );
  test_abort( mat_load( NULL , &m   ), "File name must exist" );

  test_suite( "Negative tests" );

  for ( volatile size_t t = 0 ; t < sizeof( neg_test ) / sizeof( neg_test[ 0 ] ) ; t++ ) {

    /* Arrange */
    snprintf( test_file, STRLEN, "%s/%s/%s", TEST_DATA, "io/mat", neg_test[ t ].file );

    /* Act */
    ret = mat_load( test_file, neg_test[ t ].parms.m );

    /* Assert */
    test_assert( ret < 0, "%s (%s)", neg_test[ t ].property, neg_test[ t ].file );

    if ( 0 == ret ) mat_delete( m );
  }


  test_suite( "Positive tests" );

  for ( volatile size_t t = 0 ; t < sizeof( pos_test ) / sizeof( pos_test[ 0 ] ) ; t++ ) {

    /* Arrange */
    snprintf( test_file, STRLEN, "%s/%s/%s", TEST_DATA, "io/mat", pos_test[ t ].file );

    /* Act */
    ret = mat_load( test_file, pos_test[ t ].parms.m );

    /* Assert */
    test_assert( 0 == ret && 3 == m->m && 2 == m->n && NULL == m->col_label && NULL == m->row_label, "%s (%s)", pos_test[ t ].property, pos_test[ t ].file );

    if ( 0 == ret ) mat_delete( m );
  }


  /* Arrange */
  snprintf( test_file, STRLEN, "%s/%s", APP_DATA, "muesli_nutrition_matrix.txt" );

  /* Act */
  ret = mat_load( test_file, &m );

  /* Vérification */
  test_assert( 0 == ret && 8 == m->m && 7 == m->n, "Can read data from a matrix with labels" );
  test_assert( m->col_label && m->row_label && !strcmp( m->row_label[ 7 ], "Salt" ) && !strcmp( m->col_label[ 5 ], "Nuts" ), "Can read its labels too" );

  if ( 0 == ret ) {
    if ( 8 == m->m && 7 == m->n ) mat_print( m, 1 );

    mat_delete( m );
  }

  return;
}

#undef STRLEN



int main( int argc, char *argv[] ) {

  unit_test( argc, argv );

  load_vec();
  load_mat();

  exit( EXIT_SUCCESS );
}
