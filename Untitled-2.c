/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

typedef int t_bool;    // Booléen
typedef int t_vertex;  // Sommet de graphe

// Maillon de liste chaînée
typedef struct node {
  t_vertex val;          // Valeur (sommet)
  struct node * p_next;  // Pointeur vers le maillon suivant
} t_node;

// Liste chaînée (de sommets)
typedef t_node * t_list;

// Pile (de sommets)
typedef t_list t_stack;

typedef struct {
  int size;    // Taille
  t_bool ** m; // Contenu
} t_graph;


//////// Graphes ////////

//////// Listes chaînées ////////
// Crée une nouvelle liste chaînée
t_list list_new() {
  return NULL;
}

// Ajoute un maillon avec la valeur e au début de la liste l
t_list list_add_head(t_vertex e, t_list l) {
  t_node * n = malloc(sizeof(t_node));
  assert(n != NULL);
  n->val = e;
  n->p_next = l;
  return n;
}

// Retourne 1 si la liste l est vide, 0 sinon
int list_is_empty(t_list l) {
  return l == NULL;
}

// Affiche la liste l
void list_show(t_list l) {
  t_node * n = l;
  int i = 0;
  while (n != NULL) {
    printf("Maillon %d, valeur = %d\n", i++, n->val);
    n = n->p_next;
  }
}

// Retourne la valeur du premier maillon de la liste l
t_vertex list_get_first_val(t_list l) {
  assert(l != NULL);
  return l->val;
}

// Retire le premier maillon de la liste l et retourne la nouvelle tête
// Utilisation : l = list_remove_head(l);
t_list list_remove_head(t_list l) {
  t_list l2;
  assert(l != NULL);
  l2 = l->p_next;
  free(l);
  return l2;
}

// Libère la liste l de la mémoire (maillon par maillon)
// Utilisation : l = list_free(l);
t_list list_free(t_list l) {
  t_node * n = l, * nNext;
  while (n != NULL) {
    nNext = n->p_next;
    free(n);
    n = nNext;
  }
  return NULL;
}

// Retourne un curseur de liste pour parcourir l
// Remarque : en fait, un curseur est aussi une liste chaînée !
t_node * list_cursor_new(t_list l) {
  return l;
}

// Retourne 1 si la fin de la liste a été atteinte
// Remarque : la fin d'une liste (NULL) est la même chose qu'une liste vide !
int list_cursor_at_end(t_node * lc) {
  return list_is_empty(lc);
}

// Retourne la valeur du maillon actuellement pointé par lc
// Remarque : ça revient en fait à prendre la valeur du premier maillon de lc !
int list_cursor_get_val(t_node * lc) {
  return list_get_first_val(lc);
}

// Avance le curseur vers le maillon suivant
t_node * list_cursor_next(t_node * lc) {
  assert(lc != NULL);
  return lc->p_next;
}

//////// Piles ////////
// Affiche tout le contenu d'une pile
void stack_show(t_stack * ps) {
  list_show(*ps);
}

// Crée une nouvelle pile vide
t_stack * stack_new() {
  t_stack * ps = malloc(sizeof(*ps));
  assert(ps != NULL);
  *ps = list_new();
  return ps;
}

// Retourne 1 si la pile *ps est vide, 0 sinon
int stack_is_empty(t_stack * ps) {
  return list_is_empty(*ps);
}

// Empile la valeur e en haut de la pile *ps
void stack_push(t_vertex e, t_stack * ps) {
  *ps = list_add_head(e, *ps);
}

// Dépile et retourne la valeur en haut de la pile *ps
t_vertex stack_pop(t_stack * ps) {
  t_vertex res = stack_pop(ps);
  *ps = list_remove_head(*ps);
  return res;
}

// Retourne la valeur en haut de la pile *ps sans la dépiler
t_vertex stack_top(t_stack * ps) {
  assert(!list_is_empty(*ps));
  return list_get_first_val(*ps);
}

//////// Matrice d'adjacence ////////
void Recherche_iter_mat(t_graph * g, t_vertex x, t_vertex y, FILE * file){

    /// Déclaration du sommet, du booléen, du tableau de booléen et des piles
    t_vertex w;
    t_bool trouvé ;
    int n = g->size;
    t_bool marking[n];
    t_stack * stack_traversal;
    t_stack * stack_path ;
    t_stack * stack_path_final;
    
    for (int i = 0; i < n; i++){
        marking[i] = 0;
    }
    stack_traversal =  stack_new();
    stack_path = stack_new();
    stack_path_final = stack_new();
    stack_push(x, stack_traversal);
    while (stack_is_empty(stack_traversal) == 0){
        x = stack_pop(stack_traversal);
        if (x == -1) {
            x = stack_pop(stack_path);
        }
        else if (x==y){
            stack_push(x,stack_path);}
        else {
            if (marking[x]==0){
                marking[x]= 1; /// marking pour éviter les boucles
                stack_push(x,stack_path);
                stack_push(-1,stack_traversal);
                for (w = 0; w < n ; w++){
                    if(g->m[x][w] == 1){
                        stack_push(w, stack_traversal);
                    }
                }
            }
        }
        
    }
    if (stack_is_empty(stack_path) == 0){
        while(stack_is_empty(stack_path) == 0){
            stack_push(stack_pop(stack_path),stack_path_final);        
        }
        while (stack_is_empty(stack_path_final) == 0){
            t_vertex z = stack_pop(stack_path_final);
            fwrite(&z, sizeof(z), z, file);        
        }
    }
}

//////// main ////////
int main(int argc, char *argv[]) { // argc > nombre d'argument passé au programme, argv > arguments 
        int x = -1; 
        int y = -1; 
        const char * g_name = NULL; 
        const char * f_name = NULL; 
        for (int i = 0; i<argc; i++){ 
            if (strcmp(argv[i], "-i")==0 && i+1< argc){ 
                g_name = argv[i+1]; 
            } 
            else if (strcmp(argv[i], "-o")==0 && i+1< argc){ 
                f_name = argv[i+1];
            } 
            else if (strcmp(argv[i], "-start")==0 && i+1< argc){ 
                    x = atoi(argv[i+1]); 
            } 
            else if (strcmp(argv[i], "-goal")==0 && i+1< argc){ 
                y = atoi(argv[i+1]); 
            } 
            else { 
                char input[100];
                printf("Entrer le nom du graphe, le nom du fichier ou sera écrit le chemin, le sommet de départ et le sommet d'arrivée : \n");
                fgets(input, 100, stdin);
                for (int i=0; i<100; i++){
                    if (&input[i] == "-i"){ 
                        g_name = &input[i+1]; 
                } 
                    else if (&input[i] == "-o"){ 
                        f_name = &input[i+1]; 
                } 
                    else if (&input[i] == "-start"){ 
                        x = atoi(&input[i+1]); 
                } 
                    else if (&input[i] == "-goal"){ 
                        y = atoi(&input[i+1]); 
                } 
            }
        if (g_name == NULL){
            perror("Erreur lors de l'ouverture du fichier : veuillez saisir un nom de fichier valide");
        }   
        if (f_name == NULL){
            perror("Erreur lors de l'ouverture du fichier : veuillez saisir un nom de fichier valide");
        }
        if (x == -1){
            perror("Erreur lors de l'ouverture du fichier : veuillez saisir sommet de départ valide");
        }
        if (y == -1){
            perror("Erreur lors de l'ouverture du fichier : veuillez saisir un sommet d'arrivée valide");
        }
        else{
            FILE * file = fopen(f_name,"w");
            Recherche_iter_mat(g, x, y, file);
            fclose(file);
        }
        return 0; 
        }
                
    }
}
