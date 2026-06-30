#include <stdio.h>
#include <stdlib.h>
#include "traduccion.h"
#include "parser.h"
#include <string.h>


//declaracion de variables
bool ok;

struct _token{
        int fila,columna,tipo;
        union valr{
                char cad[50];
        }valr;
};
typedef struct _token* Ptoken;
Tabla tabla;
Simbolo simbolo;
int cont_linea;

int cont_whi1,cont_whi2;

plista Tabla_simbolos;
plista Traduccion;

void traducir_block(parbol temp);
void traducir_sentencia(parbol temp);
void traducir_if(parbol temp);
void traducir_while(parbol temp);
void traducir_begin(parbol temp);
void traducir_expresion(parbol temp);


//funciones

bool buscar_simbolo(char cadena[50],TtipDatos type){     //busqueda en la tabla de simbolos
        plista simbolos;
        int i,num_nodos;
        Simbolo *simtemp;
        bool encontrado = false;

        simbolos = Tabla_simbolos;

        num_nodos = numnodos_lista(simbolos);
        for(i=1;i<=num_nodos;i++){
                simtemp = (Simbolo*)leer_elemento_lista(simbolos,i);
                if(simtemp->tipo == type){    //verificamos que tipo de simbolo es
                        if(strcmp(simtemp->info,cadena)==0){
                                i = num_nodos;
                                encontrado = true;          //se encontro el simbolo
                        }
                }
        }
        return encontrado;
}


int calcular_posicionprc(char cad[50]){
  int j;
  Tabla* temporal;
  plista Traduccion_temp;
  Traduccion_temp = Traduccion;
  j = numnodos_lista(Traduccion_temp);
  for(int i=1;i<=j;i++){
        temporal = (Tabla*)leer_elemento_lista(Traduccion,i);
        if(temporal->operador == PROCEDIMIENTO){
           if(strcmp(temporal->op.valor,cad) == 0)
                return(temporal->linea);
        }
  }
}

int calcular_posicionjpc(int pos){
  int j;
  Tabla* temporal;
  plista Traduccion_temp;
  Traduccion_temp = Traduccion;
  j = numnodos_lista(Traduccion_temp);
  for(int i=1;i<=j;i++){
        temporal = (Tabla*)leer_elemento_lista(Traduccion,i);
        if(temporal->operador == FIN){
           if(temporal->linea == pos)
                return(temporal->op.posicion);
        }
  }
}

void imprimir_traduccion(){
  int j,A;
  Tabla* temporal;
  j = numnodos_lista(Traduccion);
  for(int i=1;i<=j;i++){
    temporal = (Tabla*)leer_elemento_lista(Traduccion,i);
    switch(temporal->operador){
        case OPR:  printf("%d: OPR 0,%s\n",temporal->linea,temporal->op.valor);
                 break;
        case LIT:  printf("%d: LIT 0,%s\n",temporal->linea,temporal->op.valor);
                 break;
        case LOD:  printf("%d: LOD 0,%s\n",temporal->linea,temporal->op.valor);
                 break;
        case JMP:  printf("%d: JMP %d\n",temporal->linea,temporal->op.posicion);
                 break;
        case STO:  printf("%d: STO 0,%s\n",temporal->linea,temporal->op.valor);
                 break;
        case CAL:  A = calcular_posicionprc(temporal->op.valor);
                   printf("%d: CAL %d\n",temporal->linea,A);
                 break;
        case JPC: A = calcular_posicionjpc(temporal->linea);
                  printf("%d: JPC %d\n",temporal->linea,A);
                 break;
        case INT:  printf("%d: INT %d\n",temporal->linea,temporal->op.posicion);
                 break;
    }

  }
}


void traducir_const(parbol temp){
        int bandera,num_nodosl,j,i,num_nodos;
        Simbolo *simtemp;
        parbol Tree,Hijo;;
        Ptoken Token;
        Tabla *temporal1;
        Tabla *temporal2;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        Token = (Ptoken)Hijo->info;
        //buscamos la constante
        if(buscar_simbolo(Token->valr.cad,T_VARIABLE) == false && buscar_simbolo(Token->valr.cad,T_CONSTANTE) == false && buscar_simbolo(Token->valr.cad,T_PROCEDURE) == false){
                        strcpy(simbolo.info,Token->valr.cad);   //agregamos a la tabla de simbolos
                        simbolo.tipo = T_CONSTANTE;

                        Hijo = (parbol) leer_rama_arbol(Tree, 2);
                        Token = (Ptoken)Hijo->info;
                        cont_linea+=1;
                        strcpy(simbolo.valor,Token->valr.cad);
                        temporal1 =(Tabla*)malloc(sizeof(Tabla));
                        tabla.linea = cont_linea;
                        tabla.operador = LIT;
                        strcpy(tabla.op.valor,Token->valr.cad);
                        *temporal1 = tabla;
                        agregar_lista(&Traduccion,(void*)temporal1);

                        Hijo = (parbol) leer_rama_arbol(Tree, 1);
                        Token = (Ptoken)Hijo->info;
                        cont_linea+=1;

                        temporal2 =(Tabla*)malloc(sizeof(Tabla));
                        tabla.linea = cont_linea;
                        tabla.operador = STO;
                        strcpy(tabla.op.valor,Token->valr.cad);
                        *temporal2 = tabla;
                        agregar_lista(&Traduccion,(void*)temporal2);


                        simtemp =(Simbolo*)malloc(sizeof(Simbolo));
                        *simtemp = simbolo;
                        agregar_lista(&Tabla_simbolos,(void*)simtemp);
                        ok = true;
        }else{
                        printf("%d,%d: Variable duplicada %s\n",Token->fila,Token->columna,Token->valr.cad);
                        ok = false;
        }
}

void traducir_seccion_const(parbol temp){
        int j,num_nodos;
        parbol Tree,Hijo;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);
        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                traducir_const(Hijo);
        }
}

void traducir_seccion_var(parbol temp){
        int j,num_nodos;
        Simbolo *simtemp;
        parbol Tree,Hijo;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);

        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                Token = (Ptoken)Hijo->info;
                if(buscar_simbolo(Token->valr.cad,T_VARIABLE) == false && buscar_simbolo(Token->valr.cad,T_CONSTANTE) == false && buscar_simbolo(Token->valr.cad,T_PROCEDURE) == false){
                        strcpy(simbolo.info,Token->valr.cad);   //agregamos a la tabla de simbolos
                        simbolo.tipo = T_VARIABLE;
                        strcpy(simbolo.valor,"0");
                        simtemp =(Simbolo*)malloc(sizeof(Simbolo));
                        *simtemp = simbolo;
                        agregar_lista(&Tabla_simbolos,(void*)simtemp);
                        ok = true;
                }else{
                        printf("%d,%d: Variable duplicada %s\n",Token->fila,Token->columna,Token->valr.cad);
                        ok = false;
                }
        }

        cont_linea+=1;
        temporal1 =(Tabla*)malloc(sizeof(Tabla));
        tabla.linea = cont_linea;
        tabla.operador = INT;
        tabla.op.posicion =  num_nodos+3;
        *temporal1 = tabla;
        agregar_lista(&Traduccion,(void*)temporal1);
}

void traducir_factor(parbol temp){
        int j,num_nodos;
        TSintagma Sintagma;
        parbol Tree,Hijo;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);
        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                if(numhijos_arbol(Hijo) > 0){
                        traducir_expresion(Hijo);
                }else{
                        Token = (Ptoken)Hijo->info;
                        cont_linea+=1;
                        tabla.linea = cont_linea;

                        switch(Token->tipo){
                                case 12: if(buscar_simbolo(Token->valr.cad,T_VARIABLE)==true || buscar_simbolo(Token->valr.cad,T_CONSTANTE)==true){   //buscar la variable
                                                tabla.operador = LOD;
                                                strcpy(tabla.op.valor,Token->valr.cad);
                                                temporal1 =(Tabla*)malloc(sizeof(Tabla));
                                                *temporal1 = tabla;
                                                agregar_lista(&Traduccion,(void*)temporal1);
                                                ok = true;
                                         }else{
                                                if(buscar_simbolo(Token->valr.cad,T_PROCEDURE)==true){
                                                        printf("%d,%d: No se puede usar en expresion %s\n",Token->fila,Token->columna,Token->valr.cad);  //si no se encuentra entonces no se a declarado
                                                        ok = false;
                                                }else{
                                                        printf("%d,%d: Variable no declarada %s\n",Token->fila,Token->columna,Token->valr.cad);  //si no se encuentra entonces no se a declarado
                                                        ok = false;
                                                }
                                         }
                                        break;

                                case 13:tabla.operador = LIT;
                                        strcpy(tabla.op.valor,Token->valr.cad);
                                        temporal1 =(Tabla*)malloc(sizeof(Tabla));
                                        *temporal1 = tabla;
                                        agregar_lista(&Traduccion,(void*)temporal1);
                                        break;
                        }
                }
        }
}

void traducir_termino(parbol temp){
        int j,i,num_nodos;
        TSintagma Sintagma;
        parbol Tree,Hijo;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);

        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                if(numhijos_arbol(Hijo) > 0){
                        traducir_factor(Hijo);
                }
        }
        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                if(numhijos_arbol(Hijo) == 0){
                        Token = (Ptoken)Hijo->info;

                        cont_linea+=1;
                        tabla.linea = cont_linea;
                        tabla.operador = OPR;
                        strcpy(tabla.op.valor,Token->valr.cad);

                        temporal1 =(Tabla*)malloc(sizeof(Tabla));
                        *temporal1 = tabla;
                        agregar_lista(&Traduccion,(void*)temporal1);
                }
        }
}

void traducir_expresion(parbol temp){
        int j,num_nodos;
        TSintagma Sintagma;
        parbol Tree,Hijo;;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);

        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                if(numhijos_arbol(Hijo) > 0){
                        traducir_termino(Hijo);
                }
        }
        for(j=1;j<=num_nodos;j++){
                Hijo = (parbol) leer_rama_arbol(Tree, j);
                if(numhijos_arbol(Hijo) == 0){
                        Token = (Ptoken)Hijo->info;

                        cont_linea+=1;
                        tabla.linea = cont_linea;
                        tabla.operador = OPR;
                        strcpy(tabla.op.valor,Token->valr.cad);

                        temporal1 =(Tabla*)malloc(sizeof(Tabla));
                        *temporal1 = tabla;
                        agregar_lista(&Traduccion,(void*)temporal1);
                }
        }
}

void traducir_asignacion(parbol temp){
        parbol Tree,Hijo;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 2);
        traducir_expresion(Hijo);


        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        Token = (Ptoken)Hijo->info;

        if(buscar_simbolo(Token->valr.cad,T_VARIABLE)==true){   //buscar la variable
                cont_linea+=1;            //agregamos a la tabla de traduccion
                tabla.linea = cont_linea;
                tabla.operador = STO;
                strcpy(tabla.op.valor,Token->valr.cad);

                temporal1 =(Tabla*)malloc(sizeof(Tabla));
                *temporal1 = tabla;
                agregar_lista(&Traduccion,(void*)temporal1);
                ok = true;
        }else{
                if(buscar_simbolo(Token->valr.cad,T_CONSTANTE)==true || buscar_simbolo(Token->valr.cad,T_PROCEDURE)== true ){
                        printf("%d,%d: No se puede usar en asignacion %s\n",Token->fila,Token->columna,Token->valr.cad);  //si no se encuentra entonces no se a declarado
                        ok = false;
                }else{
                        printf("%d,%d: Variable no declarada %s\n",Token->fila,Token->columna,Token->valr.cad);  //si no se encuentra entonces no se a declarado
                        ok = false;
                }
        }
}

void traducir_procedure(parbol temp){
        parbol Tree,Hijo;
        Ptoken Token;
        Tabla *temporal1;
        Simbolo *simtemp;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        Token = (Ptoken)Hijo->info;

         if(buscar_simbolo(Token->valr.cad,T_PROCEDURE)==true || buscar_simbolo(Token->valr.cad,T_VARIABLE)==true || buscar_simbolo(Token->valr.cad,T_CONSTANTE)==true){   //buscar el procedimiento
                printf("%d,%d: Variable duplicada %s\n",Token->fila,Token->columna,Token->valr.cad);  //si se encuentra entonces esta duplicado
                ok = false;
         }else{
                strcpy(simbolo.info,Token->valr.cad);   //agregamos a la tabla de simbolos
                simbolo.tipo = T_PROCEDURE;
                strcpy(simbolo.valor,"0");
                simtemp =(Simbolo*)malloc(sizeof(Simbolo));
                *simtemp = simbolo;
                agregar_lista(&Tabla_simbolos,(void*)simtemp);

                tabla.linea = cont_linea+1;         //agregamos a la tabla de traduccion
                tabla.operador = PROCEDIMIENTO;
                strcpy(tabla.op.valor,Token->valr.cad);
                temporal1 =(Tabla*)malloc(sizeof(Tabla));
                *temporal1 = tabla;
                agregar_lista(&Traduccion,(void*)temporal1);

                Hijo = (parbol) leer_rama_arbol(Tree, 2);
                traducir_block(Hijo);
                ok = true;
         }
}

void traducir_call(parbol temp){
        parbol Tree,Hijo;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        Token = (Ptoken)Hijo->info;

        //buscar procedimiento
        if(buscar_simbolo(Token->valr.cad,T_PROCEDURE)==true){
                cont_linea+=1;
                tabla.linea = cont_linea;
                tabla.operador = CAL;
                strcpy(tabla.op.valor,Token->valr.cad);
                temporal1 =(Tabla*)malloc(sizeof(Tabla));
                *temporal1 = tabla;
                agregar_lista(&Traduccion,(void*)temporal1);
        }else{
                printf("%d,%d: no se ha declarado %s\n",Token->fila,Token->columna,Token->valr.cad);
                ok = false;
        }
}

void traducir_begin(parbol temp){     //traducir begin ready
        int i,num_nodos;
        parbol Tree,Hijo;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);
        for(i=1;i<=num_nodos;i++){
                Hijo = (parbol) leer_rama_arbol(Tree, i);
                traducir_sentencia(Hijo);
        }
}

void traducir_condicion(parbol temp){
        parbol Tree,Hijo;
        TSintagma Sintagma;
        Ptoken Token;
        Tabla *temporal1;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        Sintagma = (TSintagma)Hijo->info;
        if(Sintagma == S_ODD){
                Hijo = (parbol) leer_rama_arbol(Tree, 2);
                traducir_expresion(Hijo);

                cont_linea+=1;
                tabla.linea = cont_linea;
                tabla.operador = OPR;

                temporal1 =(Tabla*)malloc(sizeof(Tabla));
                *temporal1 = tabla;
                agregar_lista(&Traduccion,(void*)temporal1);
        }else{
                Hijo = (parbol) leer_rama_arbol(Tree, 1);
                traducir_expresion(Hijo);
                Hijo = (parbol) leer_rama_arbol(Tree, 3);
                traducir_expresion(Hijo);
                Hijo = (parbol) leer_rama_arbol(Tree, 2);
                Token = (Ptoken)Hijo->info;

                cont_linea+=1;
                tabla.linea = cont_linea;
                tabla.operador = OPR;
                strcpy(tabla.op.valor,Token->valr.cad);

                temporal1 =(Tabla*)malloc(sizeof(Tabla));
                *temporal1 = tabla;
                agregar_lista(&Traduccion,(void*)temporal1);
        }
}

void traducir_then(parbol temp){
        parbol Tree,Hijo;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        traducir_sentencia(Hijo);
}

void traducir_do(parbol temp){
        parbol Tree,Hijo;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        traducir_sentencia(Hijo);
}

void traducir_if(parbol temp){
        parbol Tree,Hijo;
        TSintagma Sintagma;
        Tabla *temporal1;
        Tabla *temporal2;
        int posicion_temporal;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        traducir_condicion(Hijo);

        cont_linea+=1;
        tabla.linea = cont_linea;
        posicion_temporal = cont_linea;
        tabla.operador = JPC;
        tabla.op.posicion = 0;

        temporal1 =(Tabla*)malloc(sizeof(Tabla));
        *temporal1 = tabla;
        agregar_lista(&Traduccion,(void*)temporal1);

        Hijo = (parbol) leer_rama_arbol(Tree, 2);
        traducir_then(Hijo);

        tabla.linea = posicion_temporal;
        tabla.operador = FIN;
        tabla.op.posicion = cont_linea+1;

        temporal2 =(Tabla*)malloc(sizeof(Tabla));
        *temporal2 = tabla;
        agregar_lista(&Traduccion,(void*)temporal2);
}

void traducir_while(parbol temp){
        parbol Tree,Hijo;
        TSintagma Sintagma;
        Tabla *temporal1;
        Tabla *temporal2;
        Tabla *temporal3;
        int posicion_temporal;
        int cont_temporal;

        Tree = temp;

        cont_temporal = cont_linea+1;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        traducir_condicion(Hijo);

        //jpc
        cont_linea+=1;
        tabla.linea = cont_linea;
        posicion_temporal = cont_linea;
        tabla.operador = JPC;
        tabla.op.posicion = 0;

        temporal1 =(Tabla*)malloc(sizeof(Tabla));
        *temporal1 = tabla;
        agregar_lista(&Traduccion,(void*)temporal1);

        Hijo = (parbol) leer_rama_arbol(Tree, 2);
        traducir_do(Hijo);

        //jump
        cont_linea+=1;
        tabla.linea = cont_linea;
        tabla.operador = JMP;
        tabla.op.posicion = cont_temporal;

        temporal2 =(Tabla*)malloc(sizeof(Tabla));
        *temporal2 = tabla;
        agregar_lista(&Traduccion,(void*)temporal2);

        tabla.linea = posicion_temporal;
        tabla.operador = FIN;
        tabla.op.posicion = cont_linea+1;

        temporal2 =(Tabla*)malloc(sizeof(Tabla));
        *temporal2 = tabla;
        agregar_lista(&Traduccion,(void*)temporal2);
}

void traducir_sentencia(parbol temp){
        int i,num_nodos;
        parbol Tree,Hijo;
        TSintagma Sintagma;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);
        for(i=1;i<=num_nodos;i++){
                Hijo = (parbol) leer_rama_arbol(Tree, i);
                Sintagma = (TSintagma)Hijo->info;
                switch(Sintagma){
                        case S_ASIGNACION: traducir_asignacion(Hijo);
                                break;
                        case S_BEGIN: traducir_begin(Hijo);
                                break;
                        case S_IF: traducir_if(Hijo);
                                break;
                        case S_WHILE: traducir_while(Hijo);
                                break;
                        case S_CALL: traducir_call(Hijo);
                                break;
                }
        }
}


void traducir_block(parbol temp){
        int i,num_nodos;
        parbol Tree,Hijo;
        TSintagma Sintagma;

        Tree = temp;
        num_nodos = numhijos_arbol(Tree);
        for(i=1; i<=num_nodos; i++){
                Hijo = (parbol) leer_rama_arbol(Tree, i);
                Sintagma = (TSintagma)Hijo->info;
                switch(Sintagma){
                        case SECCION_CONST : traducir_seccion_const(Hijo);
                                break;
                        case S_VAR :  traducir_seccion_var(Hijo);
                                break;
                        case S_PROCEDURE :    traducir_procedure(Hijo);
                                break;
                        case S_SENTENCIA :  traducir_sentencia(Hijo);
                                break;
                }
        }
}

void traducir_program(parbol temp){
        int j,i,num_nodos;
        parbol Tree,Hijo;

        Tree = temp;
        Hijo = (parbol) leer_rama_arbol(Tree, 1);
        traducir_block(Hijo);
}

void traducir(parbol A){
        crear_lista(&Traduccion);
        crear_lista(&Tabla_simbolos);
        traducir_program(A);
        if(ok == true)
                imprimir_traduccion();
}