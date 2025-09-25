#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define RED 0
#define BLACK 1
#define MAX_CARS 520
#define LENGTH 40000

typedef struct max_heap
{
    int array[MAX_CARS];
    int lenght;
    int heap_size;
}max_heap;

typedef struct rb_node
{
    int key;
    bool color;
    max_heap* cars;
    struct rb_node* right;
    struct rb_node* left;
    struct rb_node* p;

} rb_node;


// FUNZIONI PER AGGIUNGERE NODI IN RB TREE

void left_rotate (rb_node** root,rb_node* x) 
{
    rb_node* y = x->right;
    x->right = y->left; 

    if (y->left != NULL)
        y->left->p = x;

    y->p = x->p;   

    if (x->p == NULL)
        *root = y;

    else if(x == x->p->left)
            x->p->left = y;
        else
            x->p->right = y;
  
    y->left = x;
    x->p = y;
}

void right_rotate (rb_node** root,rb_node* x) 
{
    rb_node*y = x->left;
    x->left = y->right; 

    if (y->right != NULL)
        y->right->p = x;

    y->p = x->p;   

    if (x->p == NULL)
        *root = y;

    else if(x == x->p->left)
            x->p->left = y;
        else
            x->p->right = y;  

    y->right = x;
    x->p = y;
}

void rb_insert_fixup(rb_node** root, rb_node*z){
    rb_node* y = NULL;
    while ((z != *root) && (z->p->color == RED) && (z->color == RED)){
        if (z->p == z->p->p->left){
            y = z->p->p->right;

            if((y != NULL) && (y->color == RED) ){
                z->p->color = BLACK;
                y->color = BLACK;
                z->p->p->color = RED;
                z = z->p->p;
            }else{
                if (z == z->p->right)
                {
                    z = z->p;
                    left_rotate(root, z);
                }
                z->p->color = BLACK;
                z->p->p->color = RED;
                right_rotate(root, z->p->p);
            }}

        else{
            y = z->p->p->left;

            if((y != NULL) && (y->color == RED) ){
                z->p->color = BLACK;
                y->color = BLACK;
                z->p->p->color = RED;
                z = z->p->p;
            }else{
                if (z == z->p->left)
                {
                    z = z->p;
                    right_rotate(root, z);
                }
                z->p->color = BLACK;
                z->p->p->color = RED;
                left_rotate(root, z->p->p);
            }
        }
    }
    (*root)->color = BLACK;
}

void rb_insert (rb_node** root, rb_node* z){
    rb_node* y = NULL;
    rb_node* x = *root;
    
    while (x != NULL)
    {
        y = x;
        if (z->key < x->key)
            x = x->left;
        else if (z->key > x->key)
            x = x->right;
            else {
            free(z);
            fprintf(stdout,"non aggiunta\n");
            return;}
    }    
    z->p = y;
    if (y == NULL)
        *root = z;
    else if(z->key < y->key)
            y->left = z;
        else
        y->right = z;
    
    z->left = NULL;
    z->right = NULL;
    z->color = RED;    
    rb_insert_fixup(root, z);
    fprintf(stdout, "aggiunta\n");
}

void print_tree (rb_node* root){
    if(root != NULL){
    print_tree(root->left);

    printf("\n%d\n", root->key);
    if(root->color == BLACK)
    printf("(B)\t");
    else
    printf("(R)\t");
    
    if(root->p != NULL)
    printf("p:%d\t", root->p->key);
    if(root->right != NULL)
    printf("right:%d\t", root->right->key);
    if(root->left != NULL)
    printf("left:%d", root->left->key);

    for(int i = 0; i< 16; i++){
    
    printf(" %d ",root->cars->array[i]);
    }
    

    print_tree(root->right);

    printf("\n");
}
}

rb_node* createNode(int value) {
    rb_node* newNode = (rb_node*)malloc(sizeof(rb_node));
    newNode->key = value;
    newNode->p = NULL;
    return newNode;
}


// FUNZIONI PER CANCELLARE NODI IN RB TREE

rb_node* tree_minimum(rb_node* root){
    rb_node* x = root;
    while (x->left != NULL)
    {
        x = x->left;
    }
    return x;
}

rb_node* tree_successor(rb_node* x){
    rb_node* tmp = x;
    if (tmp->right != NULL)
        return tree_minimum(tmp->right);
    rb_node* y = tmp->p;
    while ((tmp != NULL) && (tmp = y->right))
    {
        tmp = y;
        y = y->p;
    }
    return y;
}

void rb_delete_fixup(rb_node** root, rb_node* x){
    rb_node* w = NULL;

    if(x == NULL){
        return;
    }

    if((x != NULL) &&  ((x->p == NULL) || (x->color == RED)) )
        x->color = BLACK;
    else
    {
        if((x->p->right != NULL) && (x->p->left != NULL) && (x == x->p->left)){
            w = x->p->right;

            if((w != NULL) && (w->color == RED)){
                w->color = BLACK;
                if(x->p != NULL)
                x->p->color = RED;
                left_rotate(root, x->p);
                if(x->p->right != NULL)
                    w = x->p->right;
            }

            if((w != NULL) && (((w->left == NULL) && (w->right == NULL)) || ((w->left == NULL) && (w->right != NULL) && (w->right->color == BLACK)) ||((w->right == NULL) && (w->left != NULL) && (w->left->color == BLACK)) || ((w->right != NULL) && (w->left != NULL) && (w->left->color == BLACK) && (w->right->color == BLACK)))){
                w->color = RED;
                rb_delete_fixup(root, x->p);
                }
        
        else{ if((w != NULL) && ((w->right == NULL) || ((w->right != NULL) && (w->right->color == BLACK)))){
                if(w->left != NULL)
                    w->left->color = BLACK;
                if( w != NULL)
                    w->color = RED;
                right_rotate(root, w);
                if((x->p != NULL) && (x->p->right != NULL) )
                    w = x->p->right;
            }
        if((w != NULL) && x->p != NULL){
            w->color = x->p->color;
            x->p->color = BLACK;
        }
        if(w->right != NULL)
            w->right->color = BLACK;
        left_rotate(root, x->p);
        }

        }else{
            if((x->p->left != NULL) && (x == x->p->right)){
                w = x->p->left;

                if((w != NULL) && (w->color == RED)){
                    w->color = BLACK;
                    if(x->p != NULL)
                        x->p->color = RED;
                    right_rotate(root, x->p);
                    if((x->p != NULL) && (x->p->left != NULL))
                        w = x->p->left;
                }

                if((w != NULL) && (((w->left == NULL) && (w->right == NULL)) || ((w->left == NULL) && (w->right != NULL) && (w->right->color == BLACK)) ||((w->right == NULL) && (w->left != NULL) && (w->left->color == BLACK)) || ( (w->right != NULL) && (w->left != NULL) &&(w->left->color == BLACK) && (w->right->color == BLACK)))){
                    w->color = RED;
                    rb_delete_fixup(root, x->p);
                    }

                else{ if((w->left == NULL) || ((w->left != NULL) && (w->left->color == BLACK)) ){
                    if(w->right != NULL)
                        w->right->color = BLACK;
                    if(w != NULL)
                        w->color = RED;
                    left_rotate(root, w);
                    if((x->p != NULL) && (x->p->left != NULL))
                        w = x->p->left;
                }
            if((w != NULL) && (x->p != NULL)){
                w->color = x->p->color;
                x->p->color = BLACK;
            }

            if(w->left != NULL)
                w->left->color = BLACK;
            right_rotate(root, x->p);
            }
        }
    }
}
}



void rb_delete(rb_node** root, rb_node*z){
    rb_node* y = NULL;
    rb_node* x = NULL;

    if((z->left == NULL) || (z->right == NULL))
        y = z;
    else
        y = tree_successor(z);
    if (y->left != NULL)
        x = y->left;
    else if (y->right != NULL)
        x = y->right;
    else{
        if(y == y->p->right)
            y->p->right = NULL;
        else
            y->p->left = NULL;
        if(y != z){
            z->key = y->key;
            z->cars = y->cars;}
        free(y);
        fprintf(stdout,"demolita\n");
        return;
    }

    x->p = y->p;
    if (y->p == NULL)
        *(root) = x;
    else if (y == y->p->left)
        y->p->left = x;
    else 
        y->p->right = x;
    
    if(y != z){
        z->key = y->key;
        z->cars = y->cars;
    }
    
    if((y->color == BLACK) || (y == NULL))
        rb_delete_fixup(root, x);
    free(y);
    fprintf(stdout,"demolita\n");
}

// RICERCA ELEMENTO IN GENERICO BST

rb_node* rb_search(rb_node* root, int k){
    rb_node* x = root;
    if((x == NULL) || (k == x->key))
        return x;
    if (k < x->key)
        return rb_search(x->left, k);
    else return rb_search(x->right, k);

    return NULL;
}

//OPERAZIONI SUL MAX_HEAP: MACCHINE

int PARENT(int i){
    if((i == 1) || (i == 2))
        return 0;
    else
        return i/2;
}

int LEFT(int i){
    if(i == 0)
        return 1;
    
    else
        return 2*i;
}

int RIGHT(int i){
    if(i == 0)
        return 2;
    else
        return (2*i + 1); 
}

void max_heapify(max_heap* A, int i){
    int l = LEFT(i);
    int r = RIGHT(i);
    int max = 0;
    if((l <= A->heap_size) && (A->array[l] > A->array[i]))
        max = l;
    else 
        max = i;
    if((r <= A->heap_size) && (A->array[r] > A->array[max]))
        max = r;
    if (max != i){
        int temp = A->array[i];
        A->array[i] = A->array[max];
        A->array[max] = temp;
        max_heapify(A,max);
    }

}

max_heap* build_max_heap (max_heap* A){
    A->heap_size = A->lenght;
        for(int i = (A->lenght)/2; i >= 0; i--){
            max_heapify(A , i);
        }
        
    return A;
}

max_heap* createHeap(int num, int* cars){

    max_heap* A = (max_heap*)malloc(sizeof(max_heap));
    A->lenght = num;
    A->heap_size = 0;

    for(int i = 0; i<MAX_CARS; i++){
        A->array[i] = 0;
    }

    for (int i=0; i< num ; i++){
        A->array[i] = cars[i];
    }
    A = build_max_heap(A);
    return A;
}

void heap_increase_key(max_heap* A, int i, int key){
    if(key < A->array[i]){
        fprintf(stdout,"non aggiunta\n");
        return;
    }

    A->array[i] = key;
    while((i>0) && (A->array[PARENT(i)] < A->array[i]) ){
        int tmp = A->array[PARENT(i)];
        A->array[PARENT(i)] = A->array[i];
        A->array[i] = tmp;
        i = PARENT(i);
    }

}

void max_heap_insert( max_heap* A, int key){
    A->heap_size = A->heap_size + 1;
    A->lenght = A->lenght + 1;
    A->array[A->heap_size] = -1000;
    heap_increase_key (A, A->heap_size, key);
    fprintf(stdout,"aggiunta\n");
}

void heap_del(max_heap* A, int key){
    int i;
    bool flag = false;
    for(i = 0; i <= A->lenght; i++){
        if(A->array[i] == key){
            A->array[i] = A->array[A->lenght];
            A->array[A->lenght ] = 0;
            A->lenght = A->lenght - 1;
            A->heap_size = A->heap_size - 1;
            max_heapify(A,i);
            fprintf(stdout,"rottamata\n");
            flag = true;
            break;
        }       
    }
    if (flag == false)
        fprintf(stdout,"non rottamata\n");
}

//FUNZIONI FINALI PER MACCHINE E STAZIONI
void aggiungi_auto(rb_node* root, int distanza, int autonomia){
    rb_node* stazione = rb_search(root, distanza);
    if(stazione != NULL){
        if(stazione->cars->lenght == MAX_CARS){
            fprintf(stdout,"non aggiunta\n");
            return;
        }
        else
        max_heap_insert(stazione->cars, autonomia);
      
    }
    else
        fprintf(stdout,"non aggiunta\n");
}

void rottama_auto(rb_node* root, int distanza, int autonomia){
    rb_node* stazione = rb_search(root, distanza);
    if (stazione != NULL){
        heap_del(stazione->cars, autonomia);
    }
    else
        fprintf(stdout,"non rottamata\n");
}

void aggiungi_stazione(rb_node** root, int distanza, int numero_auto, int** cars){
    if(numero_auto > MAX_CARS){
        fprintf(stdout,"non aggiunta\n");
        return;
    }
    if(rb_search(*(root), distanza) == NULL){
    rb_node* stazione = createNode(distanza);
    rb_insert(root,stazione);
    stazione->cars = createHeap(numero_auto,*(cars));
    }
    else{
        fprintf(stdout, "non aggiunta\n");
    }
}

void demolisci_stazione(rb_node** root, int distanza){
    rb_node* stazione = rb_search(*(root), distanza);

    if (stazione != NULL){
        if((stazione == *(root)) && ((*(root))->left == NULL) && ((*(root))->right == NULL)){
            *(root) = NULL;
            fprintf(stdout, "demolita\n");
            return;
        }
        else
        rb_delete(root,stazione);
    }else{
        fprintf(stdout,"non demolita\n");
    }

}


//ISTRUZIONI PER CREARE UNA CODA

typedef struct queue{
    int array[LENGTH];
    int tail;
    int head;
}queue;

void enqueue(queue* Q, int x){
    Q->array[Q->tail] = x;
    if(Q->tail == LENGTH)
        Q->tail = 0;
    else
        Q->tail = Q->tail + 1;
}

int dequeue(queue* Q){
    int x = Q->array[Q->head];
    if (Q->head == LENGTH)
        Q->head = 0;
    else
        Q->head = Q->head + 1;
    return x;
}

queue* create_queue(){
    queue* Q = malloc(sizeof(queue));
    Q->head = 0;
    Q->tail = 0;
    return Q;
}

bool is_empty(queue* Q){
    if (Q->head == Q->tail)
        return true;
    else
        return false;
}

// ISTRUZIONI PER IL GRAFO

#define MAX 40000

int idx = 0;
int array[MAX] = {0};

int* build_graph(rb_node* root){
    rb_node* tmp = root;
    if (tmp != NULL)
    {   
        build_graph(tmp->left);
        array[idx] = tmp->key;
        idx++;
        build_graph(tmp->right);
    }

    return array;
}

int binary_search(int* array, int l, int r, int x){
    int m;
    while(l <= r){
        m = (l+r) / 2;
        if(array[m] == x)
            return m;
        else{
            if(array[m] > x)
                r = m - 1;
            else
                l = m + 1;
        }     
    }
    return -1;
}

void BFS (rb_node* r, int* graph, int src, int dest){

    //SE LA STAZIONE E' UNICA

    if(src == dest){
        fprintf(stdout,"%d\n", src);
        return;
    }

    int s = binary_search(graph, 0, idx - 1, src);
    int d = binary_search(graph, 0, idx - 1, dest);

    bool visited[MAX] = {false};
    int dist[MAX] = {0};
    int prev[MAX] = {0};
    int autonomia = 0;
    int u = 0;

    visited[s] = 1;
    dist[s] = 0;
    int i = 1;
    queue* Q = create_queue();
    enqueue( Q , s);


    //TROVA PERCORSO CRESCENTE
    
    if(s < d){

        while(!is_empty(Q)){
            i = 1;
            u = dequeue(Q);

            rb_node* U = rb_search(r, graph[u]);

            autonomia = U->cars->array[0];

        while (((u+i) <= d) && ((autonomia + graph[u]) >= graph[u+i]))
            {   
                if(visited[u + i] == 0){
                    visited[u + i] = 1;
                    dist[u + i] = dist[u] + 1;
                    prev[u + i] = u;
                    enqueue(Q, u + i); 
                }
                i++;
            }
            
        }

        free(Q);

        if(dist[d] == 0){
            fprintf(stdout,"nessun percorso\n");
            return; 
        }

        int* stampa = malloc((dist[d] + 1)*sizeof(int));
        int target = d;
        int k = 0;
        while (target > 0)
        {
                stampa[k] = graph[target];
                target = prev[target];
                k++;

        }
        
        stampa[dist[d]] = graph[s];

        for(int i = dist[d] ; i >= 0; i--){
            if(i != 0)
                fprintf(stdout,"%d ", stampa[i]);
            else
                fprintf(stdout, "%d\n",stampa[i]);
        }
        free(stampa);
    }

    //TROVA PERCORSO DECRESCENTE

    if(s > d){

        while(!is_empty(Q)){
            
            i = 1;
            u = dequeue(Q);

            rb_node* U = rb_search(r, graph[u]);

            autonomia = U->cars->array[0];

        while (((u-i) >= d) && ((graph[u] - autonomia) <= graph[u-i]))
            {   
                if((visited[u-i] == 1) && (dist[u-i] >= dist[u] + 1)){
                    prev[u-i] = u;
                    dist[u-i] = dist[u] + 1;
                }

                if(visited[u - i] == 0){
                    visited[u - i] = 1;
                    dist[u - i] = dist[u] + 1;
                    prev[u - i] = u;
                    enqueue(Q, u - i);
                }
                 
                i++;
            }

        }

        free(Q);

        if(dist[d] == 0){
            fprintf(stdout,"nessun percorso\n");
            return; 
        }
        int* stampa = malloc((dist[d] + 1)*sizeof(int));
        int target = d;
        int k = 0;
        while (target < s)
        {
                stampa[k] = graph[target];

                target = prev[target];
                k++;

        }
        
        stampa[dist[d]] = graph[s];

        for(int i = dist[d]; i >= 0; i--){
            if(i != 0)
                fprintf(stdout,"%d ", stampa[i]);
            else
                fprintf(stdout, "%d\n", stampa[i]);
        }
        free(stampa);
    }

}


void destroy_rb_tree(rb_node* root){
    if(root != NULL){
    destroy_rb_tree(root->left);
    free(root->cars);
    free(root);
    destroy_rb_tree(root->right);
    }
}

int main(int argc, char const *argv[])
{
rb_node* radice = NULL;
int* grafo = NULL;
int counter = 0;

while (!feof(stdin))
{   
    char operazione[20];
    if(fscanf(stdin,"%s ", operazione) != EOF){

    //AGGIUNGI STAZIONE
    if(strcmp(operazione,"aggiungi-stazione") == 0){
        counter = 0;
        unsigned int dist = 0;
        int n_auto = 0;
        if(fscanf(stdin, "%d", &dist) && fscanf(stdin, " %d", &n_auto));

        int* macchine = malloc(n_auto * sizeof(int));
        if(n_auto != 0){
            for (int i = 0; i < n_auto; i++)
            {
                if(fscanf(stdin, " %d", &macchine[i])){
                    counter++;     
                }
            }
        }

        if(counter == n_auto){
            aggiungi_stazione(&radice, dist, n_auto, &macchine);}    

        free(macchine);
    }


    //AGGIUNGI AUTO

    if(strcmp(operazione,"aggiungi-auto") == 0){
        int dist;
        int aut;
        if(fscanf(stdin, "%d", &dist) && fscanf(stdin, " %d", &aut)){
            aggiungi_auto(radice, dist, aut);
        }
    }

    //ROTTAMA AUTO
    if(strcmp(operazione,"rottama-auto") == 0){
        int dist;
        int aut;
        if(fscanf(stdin, "%d", &dist) && fscanf(stdin, " %d", &aut)){
            rottama_auto(radice, dist, aut);
        }
    }

    //DEMOLISCI-STAZIONE
    if (strcmp(operazione, "demolisci-stazione") == 0)
    {
        int dist;
        if(fscanf(stdin, "%d" , &dist))
        demolisci_stazione(&radice, dist);
    }

    if (strcmp(operazione,"pianifica-percorso") == 0)
    {   
        int partenza;
        int arrivo;
        if(fscanf(stdin, "%d %d", &partenza, &arrivo)){
        grafo = build_graph(radice);
        BFS(radice, grafo, partenza, arrivo);
        idx = 0;
        }
    }

    getc(stdin);
}
    else{
        break;
    }
}

return 0;
}