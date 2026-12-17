#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include <blas/mat.h>

/* Convertit le temps en secondes (double) */
static double now_sec( void ) {
  struct timespec t;
  clock_gettime( CLOCK_MONOTONIC, &t );
  return t.tv_sec + t.tv_nsec * 1e-9;
}

/* Remplit la matrice et le vecteur avec des valeurs aléatoires dans [0,1[ */
static void fill_random( mat_t A, vec_t x ) {
  for (size_t i = 0; i < A->m; i++) {
    for (size_t j = 0; j < A->n; j++) {
      A->data[i][j] = (double)random() / RAND_MAX;
    }
  }
  for (size_t i = 0; i < x->n; i++) {
    x->data[i] = (double)random() / RAND_MAX;
  }
}

static void run_variant_ji( const char *name, mat_t A, vec_t x, size_t reps ) {
  vec_t times = vec( reps );
  vec_t     y = vec( A->m );
  double mean, stdev;

  /* Echauffement du cache : run de plusieurs itérations non mesurées */
  for ( size_t warmup_runs = 3 , w = 0 ; w < warmup_runs ; w++ ) {
    y = mat_vec_mul_j_i(A, x);
  }

  for ( size_t r = 0 ; r < reps ; r++ ) {
    double t0 = now_sec();

    y = mat_vec_mul_j_i(A, x);

    times->data[ r ] = now_sec() - t0;
  }

  vec_stats( times, &mean, &stdev );

  printf( "%zu, %zu, %s, %.9f, %.9f\n", A->n, reps, name, mean, stdev );

  vec_delete( y );
  vec_delete( times );
}

static void run_variant_ij( const char *name, mat_t A, vec_t x, size_t reps ) {
  vec_t times = vec( reps );
  vec_t     y = vec( A->m );
  double mean, stdev;

  /* Echauffement du cache : run de plusieurs itérations non mesurées */
  for ( size_t warmup_runs = 3 , w = 0 ; w < warmup_runs ; w++ ) {
    y = mat_vec_mul_i_j(A, x);
  }

  for ( size_t r = 0 ; r < reps ; r++ ) {
    double t0 = now_sec();

    y = mat_vec_mul_i_j(A, x);

    times->data[ r ] = now_sec() - t0;
  }

  vec_stats( times, &mean, &stdev );

  printf( "%zu, %zu, %s, %.9f, %.9f\n", A->n, reps, name, mean, stdev );

  vec_delete( y );
  vec_delete( times );
}

int main( void ) {
  size_t   reps = 20;
  size_t  sizes[] = { 100, 1000, 5000 };
  size_t nsizes = sizeof( sizes ) / sizeof( sizes[ 0 ] );

  srandom( 123 ); /* graine fixe pour reproductibilité */

  printf( "size, reps, variant, mean_s, stdev_s\n" );

  for ( size_t k = 0 ; k < nsizes ; k++ ) {
    int   n = sizes[ k ];

    mat_t A = mat( n, n );  /* matrice carrées pour simplifier */
    vec_t x = vec( n );

    fill_random( A, x );

    run_variant_ij( "ij", A, x, reps );
    run_variant_ji( "ji", A, x, reps );

    mat_delete( A );
    vec_delete( x );
  }

  return 0;
}
