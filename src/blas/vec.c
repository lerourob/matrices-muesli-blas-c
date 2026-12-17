#include <blas/vec.h>

#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <string.h> // pour l'utilisation de memcpy

vec_t   vec_create( const size_t n, const double cst ) {

  vec_t V = malloc(sizeof(*V));
  assert(V); //Si le malloc a échoué (V == NULL), arrête le programme

  V -> n = n;

  V->data = malloc(n *sizeof(double));
  assert(V->data);//Si le malloc a échoué (V->data == NULL), arrête le programme

  for (size_t i = 0; i < n; i ++){
    V->data[i] = cst; //Met toutes les valeurs à cst
  }

  V-> label = NULL;

  return V;
}

vec_t   vec( const size_t n ) {

  vec_t V = vec_create(n, 0.0); //crée un vecteur avec que des valeurs nulles
  // Ou répéter la fonction, mais avec calloc???
  return V;
}

vec_t   vec_ones( const size_t n ) {

  vec_t V = vec_create(n, 1.0); //crée un vecteur avec que des valeurs unitaires

  return V;
}

vec_t   vec_copy( vec_t dst, const vec_t src ) {
  assert(dst); //Verification d'erreur : dst != NULL
  assert(src); //Verification d'erreur : src != NULL
  assert(dst->n==src->n);
  for(size_t i = 0;i < src->n;i++){
    dst->data[i]=src->data[i];
  }
  return  dst; //retourne la destination 
}

vec_t   vec_clone( vec_t v ) { //utilisiation possible de memcpy : plus rapide
  assert(v);
  vec_t v_cloned=vec(v->n);
  assert(v_cloned);
  assert(v_cloned->data);

  //memcpy(v_cloned->data, v->data, v->n * sizeof(double));

  for(size_t i=0;i<v->n;i++){
    v_cloned->data[i]=v->data[i];
  }
  return  v_cloned;
}

void    vec_delete( vec_t v ) {
  if (v) //if (v!= NULL)
  {
    free(v->data);
    if(v->label){
      for(size_t i=0;i<v->n;i++){
        free(v->label[i]);
      }
      free(v->label);
    }
    free(v);
  }
}

int     vec_equal( const vec_t u, const vec_t v, double tol ) {
  assert( u && "Missing argument vector!" );
  assert( v && "Missing argument vector!" );
  assert( u->n == v->n && "Arguments size mismatch!" );

  for ( size_t i = 0 ; i < v->n ; i++ )
    if ( fabs( u->data[ i ] - v->data[ i ] ) >= tol ) return 0;

  return 1;
}

double  vec_norm( const vec_t v ) {
  assert(v);
  assert(v->data);
  double norme=0.0;
  for(size_t i=0;i<v->n;i++){
    norme+=(v->data[i])*(v->data[i]);
  }
  norme=sqrt(norme); //norme euclidienne : n : sqrt(somme(terme au carré));
  return norme;
}
double  vec_normcarree( const vec_t v ) {
  assert(v);
  assert(v->data);
  double norme=0.0;
  for(size_t i=0;i<v->n;i++){
    norme+=(v->data[i])*(v->data[i]);
  }
  return norme;
}

vec_t   vec_add( vec_t res, const vec_t u, const vec_t v ) {
  assert(res);
  assert(u);
  assert(v);
  assert(u->n==v->n);
  assert(res->n==u->n);
  assert(res->data);
  assert(v->data);
  assert(u->data);
  //Beaucoup de condition à gérer pour éviter les erreurs
  //Possibilité de faire des (assert(res && u && v) c'est plus court mais moins  précis
  for(size_t i=0;i<res->n;i++){
    res->data[i]=u->data[i]+v->data[i];
  }
  return res; 
  //Possibilité de créer une variable pour ne pas perdre res, 
  //nous avons pris le parti de ne pas copier res, de le modifier et donc de perdre sa valeur "initiale"
}

vec_t   vec_sub( vec_t res, const vec_t u, const vec_t v ) {
  assert(res);
  assert(u);
  assert(v);
  assert(u->n==v->n);
  assert(res->n==u->n);
  assert(res->data);
  assert(v->data);
  assert(u->data);
  //Possibilité de faire des (assert(res && u && v) c'est plus court mais moins  précis
  for(size_t i=0;i<res->n;i++){
    res->data[i]=u->data[i]-v->data[i];
  }
  return res; 
  //Possibilité de créer une variable pour ne pas perdre res, tout dépend du programme principal fourni
  //nous avons pris le parti de ne pas copier res, de le modifier et donc de perdre sa valeur "initiale"
}

vec_t   vec_scale( vec_t res, const double alpha, const vec_t v ) {
  assert(res);
  assert(v);
  assert(res->n==v->n);
  assert(res->data);
  assert(v->data);
  //Possibilité de créer une variable pour ne pas perdre res, imaginons vec_t res_cpy = res;
  for(size_t i=0;i<res->n;i++){
    res->data[i]=alpha*v->data[i];
  }
  return res; 
  
  //nous avons pris le parti de ne pas copier res, de le modifier et donc de perdre sa valeur "initiale"
}

vec_t   vec_project_positive( vec_t res, const vec_t v ) {
  assert(res);
  assert(v);
  assert(res->n==v->n);
  assert(res->data);
  assert(v->data);
  for(size_t i = 0;i < res->n; i++){

    if(v->data[i] < 0.0)
      res->data[i] = 0.0;
    
    else
      res->data[i]=v->data[i];
    
  }
  return res; 
  //Encore le meme cas pour res, un parti pris assumé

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

int vec_fprint( FILE *fp, const vec_t v, int print_labels ) {
  assert(v);  //Si le malloc a échoué (v == NULL), arrete le programme
  assert(fp); //Si fp == NULL,  arrete le programme

  if(print_labels && v->label) //mieux que if (print_labels){assert(v->label); car ils sont initialisés a NULL, donc possibilité de faire planter le systeme 
  //Equivalent à if (print_labels != NULL && v->label != NULL ...){ 
  {
    for(size_t i = 0; i < v->n; i++){
      fprintf(fp,"%s \t", v->label[i]);
      fprintf(fp,"%lf \n",v->data[i]);
    }
  }

  else
  {
    for(size_t i = 0; i < v->n; i++){
      fprintf(fp,"%lf \n",v->data[i]);
    }
  }
  return 0; 
}


int     vec_print( const vec_t v, int print_labels ) { 
  return vec_fprint(stdout,v,print_labels); //On se sert de la fonction créée au dessus
}