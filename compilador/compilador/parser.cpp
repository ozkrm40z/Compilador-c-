#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"
#include "parser.h"

int tab,j;
void parsexpresion(parbol *A);
void parseblock(parbol *A);
void parsentencia(parbol *A);
Ptoken Token,aux;
struct _answer an;

void parsefactor(parbol *A){
        parbol temp,C;
        _token *T;

        temp = *A;
        temp->info = (void*)S_FACTOR;

        switch(Token.tipo){
                case TOKEN_ID:          T =(_token*)malloc(sizeof(struct _token));
                                        *T = Token;
                                        crear_arbol( &C );
                                        C->info =(void*)T;
                                        addrama_arbol(temp, C);
                                        an.r=true;
                                break;
                case TOKEN_ENTERO:      T =(_token*)malloc(sizeof(struct _token));
                                        *T = Token;
                                        crear_arbol( &C );
                                        C->info =(void*)T;
                                        addrama_arbol(temp, C);
                                        an.r=true;
                                break;
                case TOKEN_PARENTESIS_ABRE:
                                        crear_arbol(&C);
                                        parsexpresion(&C);
                                        addrama_arbol(temp,C);
                                        if(an.r==true){
                                                if(Token.tipo==TOKEN_PARENTESIS_CIERRA)
                                                        an.r=true;
                                                else{
                                                        an.r=false;
                                                        an.d=ERROR_PARENTESISCIERRA;//se esperaba un )
                                                        an.fila = Token.fila;
                                                        an.columna = Token.columna;
                                                }
                                        }
                                break;
                default:
                        an.r = false;
			an.d = ERROR_ID;
                break;
        }
}

void parsetermino(parbol *A){
        parbol temp,C;
        temp = *A;
        temp->info = (void*)S_TERMINO;
        _token *T;
        do{
                switch(Token.tipo){
                        case TOKEN_POR:         T =(_token*)malloc(sizeof(struct _token));
                                                *T = Token;
                                                crear_arbol( &C );
                                                C->info =(void*)T;
                                                addrama_arbol(temp, C);

                                                crear_arbol(&C);

                                            	Token = scanner();
                                                parsefactor(&C);
                                                addrama_arbol(temp,C);

                                        break;
                        case TOKEN_DIVISION:   	T =(_token*)malloc(sizeof(struct _token));
                                                *T = Token;
                                                crear_arbol( &C );
                                                C->info =(void*)T;
                                                addrama_arbol(temp, C);

                                                crear_arbol(&C);

                                            	Token = scanner();
                                                parsefactor(&C);
                                                addrama_arbol(temp,C);
                                        break;
                        default:                crear_arbol(&C);
                                                parsefactor(&C);
                                                addrama_arbol(temp,C);
                                        break;
                }
                if(an.r == true){
                        Token = scanner();
                }
        }while(Token.tipo == TOKEN_POR || Token.tipo == TOKEN_DIVISION && an.r==true);
}

void parsexpresion(parbol *A){
        parbol temp,C;
        _token *T;

        temp = *A;
        temp->info = (void*)S_EXPRESION;

        do{
                switch(Token.tipo){
                        case TOKEN_MAS:         T =(_token*)malloc(sizeof(struct _token));
                        *T = Token;
                        crear_arbol( &C );
                        C->info =(void*)T;
                        addrama_arbol(temp, C);

                        break;
                        case TOKEN_MENOS:       T =(_token*)malloc(sizeof(struct _token));
                        *T = Token;
                        crear_arbol( &C );
                        C->info =(void*)T;
                        addrama_arbol(temp, C);
                        break;
                 }
                Token = scanner();
                switch(Token.tipo){
                        case TOKEN_MAS:         T =(_token*)malloc(sizeof(struct _token));
                                                *T = Token;
                                                crear_arbol( &C );
                                                C->info =(void*)T;
                                                addrama_arbol(temp, C);

                                                Token = scanner();
                                                crear_arbol(&C);
                                                parsetermino(&C);
                                                addrama_arbol(temp,C);
                                        break;
                        case TOKEN_MENOS:       T =(_token*)malloc(sizeof(struct _token));
                                                *T = Token;
                                                crear_arbol( &C );
                                                C->info =(void*)T;
                                                addrama_arbol(temp, C);

                                                crear_arbol(&C);

                                                Token = scanner();
                                                parsetermino(&C);
                                                addrama_arbol(temp,C);
                                        break;
                        default:                crear_arbol(&C);
                                                parsetermino(&C);
                                                addrama_arbol(temp,C);
                                        break;
                }
                if(an.r==false){
                        an.d=ERROR_TERMINO; //se esperaba un termino
                }
        }while(Token.tipo==TOKEN_MAS || Token.tipo==TOKEN_MENOS && an.r==true);
}

void parsecondicion(parbol *A){
        parbol temp,C,Aodd;
        _token *T;

        temp = *A;
        temp->info = (void*)S_CONDICION;
        crear_arbol(&C);
        parsexpresion(&C);        //enviamos a expresion por el token adelantado
        if(an.r==true){
                addrama_arbol(temp,C);
                if(Token.tipo >= TOKEN_DIFERENTE && Token.tipo <= TOKEN_IGUAL){
                        T =(_token*)malloc(sizeof(struct _token));
                        *T = Token;
                        crear_arbol( &C );
                        C->info =(void*)T;
                        addrama_arbol(temp, C);

                        crear_arbol(&C);
                        parsexpresion(&C);
                        addrama_arbol(temp,C);
                }else{
                        an.r = false;
                        an.d=ERROR_OPERADORLOGICO;
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }else{
                if(Token.tipo == TOKEN_ODD){ //si no es una expresion revisamos si es un odd
                        crear_arbol( &Aodd );
                        Aodd->info =(void*)S_ODD;
                        addrama_arbol(temp, Aodd);
                        crear_arbol(&C);
                        parsexpresion(&C);
                        addrama_arbol(Aodd,C);


                }else
                        an.r = false;
        }
}


void parseprocedure(parbol *A){
        parbol temp,C;
        _token *T;
        temp = *A;
        temp->info = (void*)S_PROCEDURE;


        Token = scanner();
        if(Token.tipo == TOKEN_ID){
                T =(_token*)malloc(sizeof(struct _token));
                *T = Token;
                crear_arbol( &C );
                C->info =(void*)T;
                addrama_arbol(temp, C);
                Token = scanner();
                if(Token.tipo == TOKEN_PUNTO_Y_COMA){
                        crear_arbol(&C);
                        parseblock(&C);
                        addrama_arbol(temp,C);
                }else{
                        an.r=false;
                        an.d=ERROR_PUNTOYCOMA;//se esperaba punto y coma
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }else{
                an.r=false;
                an.d=ERROR_ID;// se esperaba identificador
                an.fila = Token.fila;
                an.columna = Token.columna;
        }
}

void parseconst(parbol *A)
{
        parbol temp,C,Aasignacion;
        _token *T;
        temp = *A;
        temp->info = (void*)SECCION_CONST;

        do{
                crear_arbol( &Aasignacion );
                Aasignacion->info =(void*)S_CONST;
                addrama_arbol(temp,Aasignacion);

                Token = scanner();
                if(Token.tipo==TOKEN_ID){
                        T =(_token*)malloc(sizeof(struct _token));
                        *T = Token;
                        crear_arbol( &C );
                        C->info =(void*)T;
                        addrama_arbol(Aasignacion, C);

                        Token = scanner();
                        if(Token.tipo == TOKEN_IGUAL){
                                Token = scanner();
                                if(Token.tipo == TOKEN_ENTERO){
                                        T =(_token*)malloc(sizeof(struct _token));
                                        *T = Token;
                                        crear_arbol( &C );
                                        C->info =(void*)T;
                                        addrama_arbol(Aasignacion, C);

                                        an.r = true;
                                        Token = scanner();
                                }else{
                                        an.r=false;
                                        an.d=ERROR_ENTERO;     //se esperaba un entero
                                        an.fila = Token.fila;
                                        an.columna = Token.columna;
                                }
                        }else {
                                an.r=false;
                                an.d=ERROR_IGUAL;     //se esperaba una igualdad
                                an.fila = Token.fila;
                                an.columna = Token.columna;
                        }
                }else{
                        an.r=false;
                        an.d=ERROR_ID;           //se esperaba un identificador
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }while(Token.tipo== TOKEN_COMA && an.r==true);
        if (Token.tipo == TOKEN_PUNTO_Y_COMA)
                an.r=true;
        else{
                an.r=false;
                an.d=ERROR_PUNTOYCOMA;   //se esperaba punto y coma
                an.fila = Token.fila;
                an.columna = Token.columna;
        }
}

void parsevar(parbol *A){
        parbol temp,C;
        _token *T;
        temp = *A;
        temp->info = (void*)S_VAR;

        do{
                Token = scanner();
                if(Token.tipo==TOKEN_ID){
                        T =(_token*)malloc(sizeof(struct _token));
                        *T = Token;
                        crear_arbol( &C );
                        C->info =(void*)T;
                        addrama_arbol(temp,C);

                        Token = scanner();
                }else{
                        an.r=false;
                        an.d=ERROR_ID;//se esperaba un identificador
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }while(Token.tipo == TOKEN_COMA && an.r==true);
        if(Token.tipo == TOKEN_PUNTO_Y_COMA)
                an.r=true;
        else{
                an.r=false;
                an.d=ERROR_PUNTOYCOMA;//se esperaba punto y coma
                an.fila = Token.fila;
                an.columna = Token.columna;
        }
}

void whilee(parbol *A){
        parbol temp,C,Asentencia,Ado;
        temp = *A;
        temp->info = (void*)S_WHILE;

        crear_arbol(&C);
        parsecondicion(&C);
        addrama_arbol(temp,C);
        if(an.r==true){
                if(Token.tipo==TOKEN_DO){
                        crear_arbol( &Ado );
                        Ado->info = (void*)S_DO;
                        addrama_arbol(temp, Ado);

                        Token = scanner();
                        crear_arbol( &Asentencia);
                        parsentencia(&Asentencia);
                        addrama_arbol(Ado,Asentencia);
                }else{
                        an.r = false;
                        an.d=ERROR_DO;
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }
}

void iff(parbol *A){
        parbol temp,C,Athen;
        temp = *A;
        temp->info = (void*)S_IF;

        crear_arbol(&C);
        parsecondicion(&C);
        addrama_arbol(temp,C);
        if(an.r==true){
                if(Token.tipo==TOKEN_THEN){
                        crear_arbol( &Athen );
                        Athen->info = (void*)S_IF_THEN;
                        addrama_arbol(temp,Athen);

                        Token = scanner();
                        crear_arbol( &C );
                        parsentencia(&C);
                        addrama_arbol(Athen, C);
                }else{
                        an.r = false;
                        an.d=ERROR_THEN;
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }
}

void begin(parbol *A){
        parbol temp,C;
        temp = *A;
        temp->info = (void*)S_BEGIN;

        do{
                Token = scanner();
                if(Token.tipo != TOKEN_END){
                        crear_arbol( &C );
                        parsentencia(&C);
                        addrama_arbol(temp, C);
                }
        }while(Token.tipo == TOKEN_PUNTO_Y_COMA && an.r==true);
        if(Token.tipo == TOKEN_END){
                Token = scanner();
                if(Token.tipo == TOKEN_PUNTO_Y_COMA)
                        an.r = true;
        }else
                if(an.r != false){
                        an.r = false;
                        an.d = ERROR_PUNTOYCOMA;
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
}

void parsentencia(parbol *A){
        parbol temp,C,Aexpresion,Acall,Aasignacion;
        _token *T,*E;
        temp = *A;
        temp->info = (void*)S_SENTENCIA;

        switch(Token.tipo){
                case TOKEN_ID:  crear_arbol( &Aasignacion );
                                Aasignacion->info =(void*)S_ASIGNACION;

                                E = (_token*)malloc(sizeof(struct _token));
                                crear_arbol( &C );
                                *E = Token;
                                C->info =(void*)E;
                                addrama_arbol(Aasignacion, C);

                                Token = scanner();
                                if(Token.tipo == TOKEN_ASIGNACION){
                                        crear_arbol( &C );
                                        parsexpresion(&C);
                                        addrama_arbol(Aasignacion, C);
                                        addrama_arbol(temp,Aasignacion);
                                }else{
                                        an.r = false;
                                        an.d = ERROR_ASIGNACION; // se esperaba :=
                                        an.fila = Token.fila;
                                        an.columna = Token.columna;
                                }
                        break;
                case TOKEN_CALL:crear_arbol( &Acall );
                                Acall->info =(void*)S_CALL;

                                Token = scanner();
                                if(Token.tipo == TOKEN_ID){
                                        T = (_token*)malloc(sizeof(struct _token));
                                        crear_arbol( &C );
                                        *T = Token;
                                        C->info =(void*)T;
                                        addrama_arbol(Acall, C);
                                        addrama_arbol(temp, Acall);
                                        an.r=true;
                                        Token = scanner();
                                }else{
                                        an.r = false;
                                        an.d = ERROR_ID; // se esperaba identificador
                                        an.fila = Token.fila;
                                        an.columna = Token.columna;
                                }
                                break;
                case TOKEN_BEGIN:
                                        crear_arbol( &C );
                                        begin(&C);
                                        addrama_arbol(temp, C);
                                break;
                case TOKEN_IF:          crear_arbol( &C );
                                        iff(&C);
                                        addrama_arbol(temp, C);
                                break;
                case TOKEN_WHILE:       crear_arbol( &C );
                                        whilee(&C);
                                        addrama_arbol(temp, C);
                                break;
                default:                an.r = false;
                                        an.d = ERROR_SENTENCIA; // se esperaba identificador
                                        an.fila = Token.fila;
                                        an.columna = Token.columna;
                                break;
        }
}

void parseblock(parbol *A){
        parbol temp,C,Aconst,Avar,Aprocedure;
        temp = *A;
        temp->info = (void*)S_BLOCK;
         Token = scanner();
        if(Token.tipo==TOKEN_CONST){
                crear_arbol( &Aconst );
                parseconst(&Aconst);
                addrama_arbol(temp,Aconst);
                Token = scanner();
        }
        if(Token.tipo==TOKEN_VAR && an.r==true){
                crear_arbol( &Avar);
                parsevar(&Avar);
                addrama_arbol(temp, Avar);
                Token = scanner();
        }
        while(Token.tipo == TOKEN_PROCEDURE && an.r==true){
                crear_arbol( &Aprocedure);
                parseprocedure(&Aprocedure);
                addrama_arbol(temp, Aprocedure);
                Token = scanner();
        }
        if(an.r==true){
                crear_arbol( &C );
                parsentencia(&C);
                addrama_arbol(temp, C);
        }
}

void parseprogram(struct _arbol *A){
        parbol C;

        crear_arbol( &C );
        A->info =(void*)S_PROGRAM;
        parseblock(&C);
        addrama_arbol(A, C);

        if(an.r==true){
                if(Token.tipo == TOKEN_PUNTO){
                        an.r=true;
                }else{
                        an.r = false;
                        an.d = ERROR_PUNTO;
                        an.fila = Token.fila;
                        an.columna = Token.columna;
                }
        }
}

_answer  parser(FILE *arch,struct _arbol *A){
        an.r= true;
        cargar(arch);
        parseprogram(A);
        return an;
}

