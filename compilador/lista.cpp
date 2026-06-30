#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

void crear_lista(plista *tlista){
        plista temp;
        temp = new struct _plista;
        temp = NULL;
        *tlista = temp;
}

plista ultimo(plista tlista){
        plista temp;
        temp=tlista;
        if(temp==NULL)
                return(tlista);
        else{
                while(temp->siguiente!=NULL)
                        temp=temp->siguiente;
                return(temp);
        }
}

void agregar_lista(plista *tlista,void *info){
        plista nuevo,u;
        nuevo = new struct _plista;
        nuevo->info=info;
        nuevo->siguiente=NULL;
        u = *tlista;
        if(u == NULL){
                *tlista = nuevo;
        }else{
                while(u->siguiente!= NULL)
                        u = u->siguiente;
                u->siguiente=nuevo;
        }
}


int numnodos_lista(plista tlista){
        plista temp;
        temp = tlista;
        int contador=0;
        if(temp!=NULL){
                contador = 1;
                while(temp->siguiente!=NULL){
                        temp=temp->siguiente;
                        contador++;
                }
        }
        return contador;
}

void* leer_elemento_lista(plista tlista, int pos){
        plista temp;
        temp = tlista;
        int contador = 1;
        while(temp->siguiente!=NULL && contador<pos){
                temp=temp->siguiente;
                contador++;
        }
        return temp->info;
}

