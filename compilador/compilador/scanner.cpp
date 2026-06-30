#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include "scanner.h"

FILE *archivo;
char c;
Ptoken token;

void cargar(FILE *a){
 archivo = a;
}

void vaciar(){//limpiado de valores de la structura para almacenar tipo y valor de tokens
        int i;
        for(i=0;i<50;i++)
                token.valr.cad[i]=NULL;
        token.tipo=NULL;
}

char leer(int avance){//funcion leer
        char caracter;
        if(avance){
                caracter=getc(archivo);
        }else{
                caracter=c;
        }
        return tolower(caracter);
}

void palabra_reservada(){  //verificacion de palabras reservadassss
        bool reservada = false;
        if(strcmp("const",token.valr.cad)==0){
                token.tipo = TOKEN_CONST;
                reservada =true;
        }
        if(strcmp("var",token.valr.cad)==0){
                token.tipo=TOKEN_VAR;
                reservada=true;
        }
        if(strcmp("procedure",token.valr.cad)==0){
                token.tipo=TOKEN_PROCEDURE;
                reservada=true;
        }
        if(strcmp("call",token.valr.cad)==0){
                token.tipo=TOKEN_CALL;
                reservada=true;
        }
        if(strcmp("begin",token.valr.cad)==0){
                token.tipo=TOKEN_BEGIN;
                reservada=true;
        }
        if(strcmp("end",token.valr.cad)==0){
                token.tipo=TOKEN_END;
                reservada=true;
        }
        if(strcmp("if",token.valr.cad)==0){
                token.tipo=TOKEN_IF;
                reservada=true;
        }
        if(strcmp("then",token.valr.cad)==0){
                token.tipo=TOKEN_THEN;
                reservada=true;
        }
        if(strcmp("while",token.valr.cad)==0){
                token.tipo=TOKEN_WHILE;
                reservada=true;
        }
        if(strcmp("do",token.valr.cad)==0){
                token.tipo=TOKEN_DO;
                reservada=true;
        }
        if(strcmp("odd",token.valr.cad)==0){
                token.tipo=TOKEN_ODD;
                reservada=true;
        }
        if(reservada==false)     //si b = 1 entonces no se encontro la palabra reservada por lo tanto el token es de tipo id
                token.tipo=TOKEN_ID;
}

void estado1()//token mas identificado
{
  token.tipo=TOKEN_MAS;
  token.valr.cad[0]='+';
}

void estado2() //token menos identificado
{
  token.tipo=TOKEN_MENOS;
  token.valr.cad[0]='-';
}

void estado3()  //token por
{
  token.tipo=TOKEN_POR;
  token.valr.cad[0]='*';
}

void estado4()  //token punto
{
  token.tipo=TOKEN_PUNTO;
  token.valr.cad[0]='.';
}
void estado5() //token parentesis abre
{
  token.tipo=TOKEN_PARENTESIS_ABRE;
  token.valr.cad[0]='(';
}
void estado6()  //token parentesis cierra
{
  token.tipo=TOKEN_PARENTESIS_CIERRA;
  token.valr.cad[0]=')';
}
void estado7() //token division
{
  token.tipo=TOKEN_DIVISION;
  token.valr.cad[0]='/';
}
void estado8()
{
 char c;
  c=leer(true);
 switch(c)
 {
  case '>':     token.valr.cad[1]=c;   //token diferente
                token.columna=token.columna+1;
                token.tipo=TOKEN_DIFERENTE;   break;
  case '=':     token.valr.cad[1]=c;  //token menor igual
                token.tipo=TOKEN_MENOR_IGUAL; break;
  default:      token.tipo=TOKEN_MENOR_QUE;  //token menor que
                fseek(archivo,-1,SEEK_CUR);     break;
 }
}

void estado9()
{
 c=leer(true);
 if(c=='='){
  token.valr.cad[1]=c;//token mayor igual
  token.columna=token.columna+1;
  token.tipo=TOKEN_MAYOR_IGUAL;}
 else{
  fseek(archivo,-1,SEEK_CUR); //token mayor que
  token.tipo=TOKEN_MAYOR_QUE;}
}
void estado10()   //token igual
{
 token.tipo=TOKEN_IGUAL;
}
void estado11()  //token coma
{
 token.tipo=TOKEN_COMA;
}
void estado12() //token punto y coma
{
 token.tipo=TOKEN_PUNTO_Y_COMA;
}
void estado13()
{
 c= leer(true);
 if(c=='=')   //token asignacion
 {
   token.columna=token.columna+1;
   token.valr.cad[1]=c;
   token.tipo = TOKEN_ASIGNACION;
 }else{
   fseek(archivo,-1,SEEK_CUR);
   token.tipo = TOKEN_ERROR;      //token error
  }
}
void estado14()  //deteccion de identificadores
{
  int cont=0;
  while(c>='a' && c<='z' || c>='0' && c<='9')
  {
   token.columna=token.columna+1;
   token.valr.cad[cont]=c;
   cont=cont+1;
   c=leer(true);
  }
  fseek(archivo,-1,SEEK_CUR);
  palabra_reservada();
}

void estado15() //leer numero enteros
{
  int cont=0;
  while(c>='0' && c<='9')
  {
    token.columna=token.columna+1;
    token.valr.cad[cont]=c;;
    cont=cont+1;
    c=leer(true);
  }
 fseek(archivo,-1,SEEK_CUR);
 token.tipo=TOKEN_ENTERO;
}

void estado16(){ //comentariossss
 c=leer(true);
 while(c != '}'){
   switch(c){
   case 10: token.fila=token.fila+1;
        token.columna=1;
        break;
   case 9:token.columna=token.columna+6;
         break;
   default:token.columna=token.columna+1;
        break;
   }
  c=leer(true);
 }
 token.tipo=32;
}

Ptoken scanner()
{
 vaciar();
 c=leer(true);
 switch(c)
 {
  case'+':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado1();
          break;
  case'-':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado2();
          break;
  case'*':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado3();
          break;
  case'.':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado4();
          break;
  case'(':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado5();
          break;
  case')':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado6();
          break;
  case'/':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado7();
          break;
  case'<':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado8();
          break;
  case'>':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado9();
          break;
  case'=':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado10();
          break;
  case',':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado11();
          break;
  case';':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado12();
          break;
  case':':      token.valr.cad[0]=c; token.columna=token.columna+1;
                estado13();
          break;
  case'{':  estado16(); token.columna=token.columna+1;
          break;
  case EOF: token.tipo=TOKEN_EOF;
          break;
  case 32: token.columna=token.columna+1;
           token.tipo=32;
        break;
  case 10: token.fila=token.fila+1;
        token.columna=1;
        token.tipo=32;
        break;
  case 9:token.columna=token.columna+6;
        token.tipo=32;
         break;
  default:
        if(c>='a' && c<='z' )
                estado14();
        else{
                if(c>='0' && c<='9')
                        estado15();
                else{
                 token.tipo = TOKEN_ERROR;
                 token.valr.cad[0] = c;
                }
        }
  break;
 }
 if(token.tipo==32)
   token  = scanner();
 return token;
}

