/* data_loader.c - implémentation simple de parseurs pour les formats demandés */
#include <blas/data_loader.h>

#include <stdlib.h>
#include <ctype.h>
#include <assert.h>
#include <string.h>
#include <errno.h>

#define STRLEN 1024

/**
 * Lit une propriété d'en-tête de la forme "prop : val" dans le flux fp
 * @param[in] prop : nom de la propriété recherchée
 * @param[out] _val : où écrire la valeur allouée (NULL si absente ou vide, à libérer par l'appelant)
 * @param[in,out] fp : flux de lecture (position restaurée si propriété non trouvée)
 * @return 0 si succès (propriété trouvée ou ':' manquant après le nom), -1 si ligne ne correspond pas
 */
static int   data_read_header_prop( const char *prop, char **_val, FILE *fp ) {
  char  fmt[ STRLEN ];
  char buff[ STRLEN ];
  char  val[ STRLEN ];
  char *str;
  long fptr = ftell( fp );

  *_val = NULL;

  while ( ( str = fgets( buff, STRLEN, fp ) ) ) {
    while ( isblank( *str ) ) str++;
    if ( '#' == *str || '\n' == *str ) continue;
    else break;
  }

  snprintf( fmt, STRLEN, " %s :%%[^\n]", prop );

  if ( str && 1 != sscanf( str, fmt, val ) ) {

    if ( !strncmp( prop, str, strlen( prop ) ) ) return 0;

    fseek( fp, fptr, SEEK_SET );
    return -1;
  } else {
    for ( str = val ; *str && ( isblank( *str ) || '\n' == *str ) ; str++ ) { }

    if ( *str ) *_val = strdup( str );
    else        *_val = NULL;
  }
  return 0;
}

#undef STRLEN

/**
 * Lit l'en-tête du fichier de données (dimensions, labels, etc.)
 * @param[in] path : chemin du fichier à ouvrir (ou "/dev/stdin" pour stdin)
 * @param[out] rows : où écrire le nombre de lignes
 * @param[out] cols : où écrire le nombre de colonnes
 * @param[out] labels_row : où écrire les labels de lignes alloués (peut être NULL pour ignorer, à libérer si alloués)
 * @param[out] labels_col : où écrire les labels de colonnes alloués (peut être NULL pour ignorer, à libérer si alloués)
 * @param[out] ndims : où écrire le nombre de dimensions (1 ou 2)
 * @return flux positionné après l'en-tête, ou NULL si erreur (fichier, format, propriétés manquantes)
 */
static FILE* data_read_header( const char *path, size_t *rows, size_t *cols, char **labels_row, char **labels_col, int *ndims ) {
  int  ret;
  FILE *fp;
  char *val;
  long long int r_rows, r_cols;

  /* Initialisations */
  *ndims = 0;
  if ( path && strcmp( path, "/dev/stdin" ) )
    fp = fopen( path, "rt" );
  else
    fp = stdin;

  /* Vérification de l'ouverture du fichier */
  if ( NULL == fp ) {
    fprintf( stderr, "Error opening %s for reading: %s.\n", path, strerror( errno ) );
    return NULL;
  }

  /* Recherche de la propriété "dims" dans le fichier */
  ret    = data_read_header_prop( "dims", &val, fp );
  if ( ret < 0 || NULL == val || !*val ) {
    fprintf( stderr, "Error: Mandatory property '%s' not found.\n", "dims" );
    free( val );
    fclose( fp );
    return NULL;
  }

  /* Lecture des valeurs de la propriété "dims" */
  if ( 2 != sscanf( val, " %lld x %lld", &r_rows, &r_cols ) ) {
    if ( 1 != sscanf( val, " %lld", &r_rows ) || r_rows < 0 ) {
      fprintf( stderr, "Error: Unable to read dimension from '%s'.\n", val );
      free( val );
      fclose( fp );
      return NULL;
    }
    *rows  = r_rows;
    *cols  = 1;
    *ndims = 1;
  } else {
    if ( r_rows < 0 || r_cols < 0 ) {
      fprintf( stderr, "Error: Unable to read dimensions from '%s'.\n", val );
      free( val );
      fclose( fp );
      return NULL;
    }

    *rows  = r_rows;
    *cols  = r_cols;
    *ndims = 2;
  }

  free( val );

  /* Lecture des propriétés "cols" et "labels" */
  if ( labels_col ) data_read_header_prop( "cols", labels_col, fp );

  if ( labels_row ) data_read_header_prop( "labels", labels_row, fp );

  /* Vérification de la présence de la propriété "data" */
  ret    = data_read_header_prop( "data", &val, fp );
  if ( ret < 0 ) {
    fprintf( stderr, "Error: Mandatory property '%s' not found.\n", "data" );
    free( val );
    fclose( fp );
    return NULL;
  }
  free( val );

  /* fprintf( stderr, "Header: %zu x %zu data\n", *rows, *cols ); */

  return fp;
}

/**
 * Extrait les labels attendus à partir d'une chaîne de caractères
 * @param[in] n : nombre de labels attendus
 * @param[in,out] string : chaîne à tokeniser (modifiée par strtok)
 * @return tableau alloué de n labels (à libérer avec free sur chaque élément puis le tableau), ou NULL si erreur
 */
static char **labels_expect( const size_t n, char *string ) {
  size_t      i = 0;
  char **labels;

  if ( NULL == string || 0 == n ) return NULL;

  labels = calloc( n, sizeof( *labels ) );
  assert( labels && "Labels allocation failed!" );

  for ( const char *ptr = strtok( string, " \t" ) ; ptr && i < n ; ptr = strtok( NULL, " \t" ) , i++ )
    labels[ i ] = strdup( ptr );

  /* Vérification du nombre de labels */
  if ( i < n ) {
    fprintf( stderr, "Error: Missing %zu labels.\n", n-i );
    for ( size_t j = 0 ; j < i ; j++ ) free( labels[ j ] );
    free( labels );
    return NULL;
  }

  /* for ( i = 0 ; i < n ; i++ ) { fprintf( stderr, "Label[%zu] = %s\n", i, labels[ i ] ); } */

  return labels;
}




//Vecteur :
int vec_load( const char *path, vec_t *v ) {
  
  assert(path);
  assert(v);

  size_t rows = 0, cols = 0;
  char *label_v = NULL; 
  //char *label_v_nul = NULL;
  int ndims = 0;
  
  //Lecture de l’en-tête
  FILE *fp = data_read_header(path, &rows, &cols,&label_v, NULL, &ndims);

  if (fp == NULL){
    perror("FICIHIER INTROUVABLE");
    return -1;
  }
  
  if (ndims != 1 && !(rows == 1 || cols == 1)) { //Gestion des erreurs
    free(label_v); 
    fclose(fp);
    return -1; 
  }

  size_t n_final = (rows > cols) ? rows : cols;

  //Allocation dynamique du vecteur;
  *v = vec(n_final);
  if (*v == NULL) //Gestion des erreurs
  { 
    free(label_v); 
    fclose(fp);
    return -1;
  }

  //Lecture des valeurs numériques et des étiquettes dans le bloc de données
  if (label_v) //Gestion des erreurs
  {
      (*v)->label = labels_expect(n_final, label_v);
      free(label_v);
      if (!(*v)->label) { 
        vec_delete(*v);
        fclose(fp); 
        return -1; 
      } 
  }
  else {
        (*v)->label = NULL;
    }

  for (size_t i = 0; i < n_final; i ++){

    if (fscanf(fp, "%lf", &((*v)->data[i])) != 1) //Gestion des erreurs
    {
      vec_delete(*v); 
      fclose(fp);
      return -1;
    }
  }
  
  //Fermeture du fichier
  if (fclose(fp) != 0){ //Gestion des erreurs
    perror("ERREUR DE FERMETURE");
    return -1;
  }

  return 0;
}


//Matrice :
int mat_load( const char *path, mat_t *m ) {
  
  assert(path);
  assert(m);

  size_t rows, cols;
  char *label_rows_ = NULL; 
  char *label_cols_ = NULL;
  int ndims;
  
  //Lecture de l’en-tête
  FILE *fp = data_read_header(path, &rows, &cols,&label_rows_, &label_cols_, &ndims);

  if (fp == NULL){ //Gestion des erreurs
    perror("FICHIER INTROUVABLE");
    return -1;
  }
  
  if (ndims != 2) { //Gestion des erreurs
    free(label_rows_);
    free(label_cols_);
    fclose(fp);
    return -1; 
  }

  //Allocation dynamique de la matrice
  *m = mat(rows,cols);
  if (*m == NULL){ //Gestion des erreurs
    perror("ERREUR DE POINTEUR");
    fclose(fp);
    return -1;
  }

  //Lecture des valeurs numériques et des étiquettes dans le bloc de données;
  if (label_rows_) { //Gestion des erreurs
      (*m)->row_label = labels_expect(rows, label_rows_);
      free(label_rows_); 
  }
  if (label_cols_) { //Gestion des erreurs
      (*m)->col_label = labels_expect(cols, label_cols_);
      free(label_cols_);
  }

    
  for (size_t i = 0; i < (*m) -> m; i ++){
    for (size_t j = 0; j < (*m) -> n; j ++){
      if (fscanf(fp, "%lf", &((*m)->data[i][j])) != 1){ //Gestion des erreurs
        mat_delete(*m);
        fclose(fp);
        return -1;
      }
    } 
  }
  
  //Fermeture du fichier
  if (fclose(fp) != 0){ //Gestion des erreurs
    perror("ERREUR DE FERMETURE");
    return -1;
  }

  return 0;
}
