#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <assert.h>



//Mets tous les tests dans un fichier .txt choisi, dans ce cas : test1.txt



typedef struct {
    size_t n; 
    double *data; 
    char **label; 
} *vec_t;


typedef struct {
    size_t m; /* nombre de lignes */
    size_t n; /* nombre de colonnes */
    double **data; /* tableau des éléments de la matrice */
    char **col_label; /* étiquettes des colonnes de la matrice, ou NULL */
    char **row_label; /* étiquettes des lignes de la matrice, ou NULL */
} *mat_t;


mat_t mat(size_t lignes, size_t colonnes) //CHANGEMENT COMPARÉ A LA CONSIGNE : lignes et colonnes apres pour fonctionner avec les tests
{
  mat_t matrice = malloc(sizeof(*matrice));
  assert(matrice);//Si le malloc a échoué (matrice == NULL), arrete le programme

  matrice->n = colonnes;  //n colonnes
  matrice->m = lignes;  //m lignes

  //Allocation contigue
  double *donnees = malloc(colonnes*lignes*sizeof(double));
  assert(donnees);  //Si le malloc a échoué (donnes == NULL), arrete le programme

  matrice->data = malloc(lignes * sizeof(double *));
  assert(matrice->data); //Si le malloc a échoué (matrice->data == NULL), arrete le programme

  for(size_t i = 0;i < lignes; i++){
    matrice->data[i] = &donnees[i*colonnes];
  }

  //Initialisation des labels a NULL
  matrice->col_label = NULL; 
  matrice->row_label = NULL;

  return matrice;
}

//Destruction de matrice
void mat_delete(mat_t A) {
  if(A) //if (A != NULL)
  { 
    //libere la mémoire et evite les fuites mémoires
    free(A->data[0]);
    free(A->data);
    free(A);
  }
}



vec_t   vec_create( const size_t n, const double cst ) {

  vec_t V = malloc(sizeof(*V));
  assert(V); //Si le malloc a échoué (V == NULL), arrete le programme

  V -> n = n;

  V->data = malloc(n *sizeof(double));
  assert(V->data);//Si le malloc a échoué (V->data == NULL), arrete le programme

  for (size_t i = 0; i < n; i ++){
    V->data[i] = cst; //Met toutes les valeurs a cst
  }

  V-> label = NULL;

  return V;
}

vec_t   vec( const size_t n ) {

  vec_t V = vec_create(n, 0.0); //crée un vecteur avec que des valeurs nulles
  // Ou répéter la fonction, mais avec calloc???
  return V;
}

void    vec_delete( vec_t v ) {
  if (v) //if (v!= NULL)
  {
    free(v->data);
    free(v);
  }
}


//Multiplication matrice vecteur i-j
vec_t mat_vec_mul_i_j(const mat_t A, const vec_t X)
{
  assert(A);
  assert(X);
  assert(A -> n == X -> n); //Verifier que colonnes de A == TAILLE de X
  vec_t Y = vec(A -> m); // Le vecteur ainsi crée aura la taille des m lignes de A
  assert(Y);

  for (size_t i = 0; i < A->m; i ++){
    Y->data[i] = 0.0;
    for (size_t j = 0; j < A->n; j ++){
      Y->data[i] += A->data[i][j] * X->data[j];
    }
  }
  return Y;
}




//Multiplication matrice vecteur j-i
vec_t mat_vec_mul_j_i(const mat_t A, const vec_t X)
{
  assert(A);
  assert(X);
  assert(A -> n == X -> n); //Verifier que colonnes de A == TAILLE de X
  vec_t Y = vec(A -> m); // Le vecteur ainsi crée aura la taille des m lignes de A
  assert(Y);

  for (size_t i = 0; i < A->m; i++) {
    Y->data[i] = 0.0;
  }

  for (size_t j = 0; j < A->n; j ++){
    for (size_t i = 0; i < A->m; i ++){
      Y->data[i] += A->data[i][j] * X->data[j];
    }
  }
  return Y;
}

void vec_stats( const vec_t v, double *_mean, double *_stdev ) {

  assert(v);
  assert(v->data);
  assert(v->n>0);

  //calcul de la moyenne
  double mean=0.0;
  for(size_t i = 0;i<v->n;i++){
    mean+=v->data[i];
  }
  mean = mean/v->n;

  //Calcul de l'écart type
  double sigma=0.0;
  for(size_t i = 0; i < v->n; i++){
    sigma += (v->data[i]-mean)*(v->data[i]-mean);
  }
  sigma = sigma/v->n;
  sigma = sqrt(sigma);

  //Associer les valeurs aux pointeurs associés
  if(_mean)
    *_mean=mean;
  if(_stdev)
    *_stdev=sigma;
}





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

  /* N'y aurait-il pas un peu de code à ajouter ? */
}

static void run_variant_ji( FILE *file,const char *name, mat_t A, vec_t x, size_t reps ) {
  vec_t times = vec( reps );
  vec_t     y = vec( A->m );
  double mean, stdev;

  /* Echauffement du cache : run de plusieurs itérations non mesurées */
  for ( size_t warmup_runs = 3 , w = 0 ; w < warmup_runs ; w++ ) {
    y = mat_vec_mul_j_i(A, x);
    /* Ajoutez ici le code pour multiplier A par x et stocker le résultat dans y */
  }

  for ( size_t r = 0 ; r < reps ; r++ ) {
    double t0 = now_sec();

    y = mat_vec_mul_j_i(A, x);

    /* Ajoutez ici le code pour multiplier A par x et stocker le résultat dans y */

    times->data[ r ] = now_sec() - t0;
    
  }

  vec_stats( times, &mean, &stdev );

  fprintf(file, "%zu, %zu, %s, %.9f, %.9f\n", A->n, reps, name, mean, stdev );

  vec_delete( y );
  vec_delete( times );
}

static void run_variant_ij( FILE *file,const char *name, mat_t A, vec_t x, size_t reps ) {
  vec_t times = vec( reps );
  vec_t     y = vec( A->m );
  double mean, stdev;

  /* Echauffement du cache : run de plusieurs itérations non mesurées */
  for ( size_t warmup_runs = 3 , w = 0 ; w < warmup_runs ; w++ ) {
    y = mat_vec_mul_i_j(A, x);
    /* Ajoutez ici le code pour multiplier A par x et stocker le résultat dans y */
  }

  for ( size_t r = 0 ; r < reps ; r++ ) {
    double t0 = now_sec();
    

    /* Ajoutez ici le code pour multiplier A par x et stocker le résultat dans y */
    y = mat_vec_mul_i_j(A, x);

    times->data[ r ] = now_sec() - t0;
  }

  vec_stats( times, &mean, &stdev );

  fprintf(file, "%zu, %zu, %s, %.9f, %.9f\n", A->n, reps, name, mean, stdev );

  vec_delete( y );
  vec_delete( times );
}

void empty_buffer(){
  int c;
  while ((c = getchar()) != '\n' && c != EOF);
}




int main( void ) {
  char sentence[50];
  printf("Nom fichier : (test .txt) : ");
  while (1){
    if (scanf("%49s", sentence) != 1){
      empty_buffer();
      continue;
    }

    break;
  }

  FILE *file = fopen(sentence, "a");
  if (file == NULL){
    perror("ERREUR D'OUVERTURE");
    return EXIT_FAILURE;
  }
  size_t   reps = 20;
  size_t  sizes[] = { 100, 1000, 5000 };
  size_t nsizes = sizeof( sizes ) / sizeof( sizes[ 0 ] );

  srandom( 123 ); /* graine fixe pour reproductibilité */

  fprintf(file, "size, reps, variant, mean_s, stdev_s\n" );

  for ( size_t k = 0 ; k < nsizes ; k++ ) {
    int   n = sizes[ k ];

    mat_t A = mat( n, n );  /* matrice carrées pour simplifier */
    vec_t x = vec( n );

    fill_random( A, x );

    run_variant_ij( file,"ij", A, x, reps );
    run_variant_ji( file,"ji", A, x, reps );

    mat_delete( A );
    vec_delete( x );
  }

  if (fclose(file) != 0){
    perror("ERREUR DE FERMETURE");
    return EXIT_FAILURE;
  }

  printf("Résultats écrits dans %s\n", sentence);

  return 0;
}
