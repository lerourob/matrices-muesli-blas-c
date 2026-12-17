#include <blas/mat.h>

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>



//Création de matrice 
mat_t mat(size_t lignes, size_t colonnes) //CHANGEMENT COMPARÉ À LA CONSIGNE : lignes et colonnes pour fonctionner avec les tests
{
  mat_t matrice = malloc(sizeof(*matrice));
  assert(matrice);//Si le malloc a échoué (matrice == NULL), arrête le programme

  matrice->n = colonnes;  //n colonnes
  matrice->m = lignes;  //m lignes

  //Allocation contigue
  double *donnees = malloc(colonnes*lignes*sizeof(double));
  assert(donnees);  //Si le malloc a échoué (donnes == NULL), arrête le programme

  matrice->data = malloc(lignes * sizeof(double *));
  assert(matrice->data); //Si le malloc a échoué (matrice->data == NULL), arrête le programme

  for(size_t i = 0;i < lignes; i++){
    matrice->data[i] = &donnees[i*colonnes];
  }

  //Initialisation des labels à NULL
  matrice->col_label = NULL; 
  matrice->row_label = NULL;

  return matrice;
}



//Destruction d'une matrice
void mat_delete(mat_t A) {
  if(A) //if (A != NULL)
  { 
    //libere la mémoire et evite les fuites mémoires
    free(A->data[0]);
    free(A->data);
    if(A->col_label){
      for(size_t i=0;i<A->n;i++){
        free(A->col_label[i]);
      }
      free(A->col_label);
    }
    if(A->row_label){
      for(size_t i=0;i<A->m;i++){
        free(A->row_label[i]);
      }
      free(A->row_label);
    }
    free(A);
  }
}




//Transposition d'une matrice
mat_t mat_transpose(const mat_t A) {

  assert(A); //Vérifie si A est NULL, et s'arrête si c'est le cas 
  mat_t B = mat(A->n,A->m); //Appel de mat pour allouer un tableau de la bonne taille

  for(size_t i = 0; i < A->m; i++){

    for(size_t j = 0; j < A->n; j++){
      B->data[j][i] = A->data[i][j]; //Inverse les lignes et colonnes
    }

  }
  return B;
}


//Multiplication matrice vecteur i-j
vec_t mat_vec_mul_i_j(const mat_t A, const vec_t X)
{
  assert(A);
  assert(X);
  assert(A -> n == X -> n); //Vérifier que colonnes de A == TAILLE de X
  vec_t Y = vec(A -> m); // Le vecteur ainsi créé aura la taille des m lignes de A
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
  assert(A -> n == X -> n); //Vérifier que colonnes de A == TAILLE de X
  vec_t Y = vec(A -> m); // Le vecteur ainsi créé aura la taille des m lignes de A
  assert(Y);

  for (size_t i = 0; i < A->m; i++) {
    Y->data[i] = 0.0; //On initialise a 0
  }

  for (size_t j = 0; j < A->n; j ++){
    for (size_t i = 0; i < A->m; i ++){
      Y->data[i] += A->data[i][j] * X->data[j];
    }
  }
  return Y;
}




/* Affiche la matrice A en parcourant les lignes ; format simple similaire à vec_print.
   Si A->col_names est non-NULL, la ligne brute des noms de colonnes est affichée avant les valeurs. */
int mat_fprint(FILE *fp, const mat_t A, int print_labels ) //Affichage dans un fichier choisi
{
  assert(A);  //Si le malloc a échoué (A == NULL), arrête le programme
  assert(fp); //Si fp == NULL,  arrête le programme

  size_t lignes = A->m;
  size_t colonnes = A->n;

  if(print_labels && A->col_label && A->row_label) //mieux que if (print_labels){assert(A->col_label); assert(A->row_label); car ils sont initialisés a NULL, donc possibilité de faire planter le systeme 
  //Equivalent à if (print_labels != NULL && A->col_label != NULL ...){ 
  //Demander si on ignore les deux à la fois
  {
    fprintf(fp,"\t");
    for(size_t j = 0; j < colonnes; j++){
      fprintf(fp,"%s \t", A->col_label[j]);
    }

    fprintf(fp,"\n");

    for(size_t i = 0; i < lignes; i++){
      fprintf(fp,"%s \t", A->row_label[i]);
      for(size_t j = 0;j < colonnes;j ++){
        fprintf(fp,"%lf \t",A->data[i][j]);
      }
      fprintf(fp,"\n");
    }
  }

  else
  {
    for(size_t i = 0;i < lignes;i ++){
      for(size_t j = 0;j < colonnes;j ++){
        fprintf(fp,"%lf \t",A->data[i][j]);
      }
      fprintf(fp,"\n");
    }
  }
  return 0; 
}



int mat_print( const mat_t A, int print_labels ) //Flux de l'affichage stdout : le terminal 
{
  return mat_fprint(stdout,A, print_labels);
}


