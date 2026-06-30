#include <stdio.h>
#include <stdlib.h>
#include "arbol.h"

void crear_arbol(parbol *A){
        parbol temp;
        temp = new struct _arbol;
        temp -> info = NULL;
        temp -> lista = NULL;
       // crear_lista(&(temp -> lista));
        *A = temp;
}

int numhijos_arbol(parbol A){
        int cont = 0;
        if(A->lista !=NULL){
                cont = numnodos_lista(A->lista);
        }
        return cont;
}

void *leer_rama_arbol(parbol A, int pos){
   return leer_elemento_lista(A->lista,pos);
}


void addrama_arbol(parbol A, void *info){
        agregar_lista(&(A -> lista), info);
}

