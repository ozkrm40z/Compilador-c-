#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "traduccion.h"

struct _token{
        int fila,columna,tipo;
        union valr{
                char cad[50];
        }valr;
};

struct _variables{
        char etiqueta[50];
        int memoria;
};

typedef struct _token* Ptoken;
_plista tabla_variables;
FILE *file;
_answer respuesta;
int num=0;



//////////////////////////////////////////////////////////////supuestamente parser provicional
void imprimir_token(_token token)
{
  switch(token.tipo){
  case 1: printf("TOKEN CONST\n");
        break;
  case 2:printf("TOKEN VAR\n");
        break;
  case 3:printf("TOKEN PROCEDURE\n");
        break;
  case 4:printf("TOKEN CALL\n");
        break;
  case 5:printf("TOKEN BEGIN\n");
        break;
  case 6:printf("TOKEN END\n");
        break;
  case 7:printf("TOKEN IF\n");
        break;
  case 8:printf("TOKEN THEN\n");
        break;
  case 9:printf("TOKEN WHILE\n");
        break;
  case 10:printf("TOKEN DO\n");
        break;
  case 11:printf("TOKEN ODD\n");
        break;
  case 12:printf("TOKEN ID   ");
          printf("%s \n",token.valr.cad);
        break;
  case 13:printf("TOKEN ENTERO   ");
            printf("%s \n",token.valr.cad);
        break;
  case 14:printf("TOKEN MAS\n");
        break;
  case 15:printf("TOKEN MENOS\n");
        break;
  case 16:printf("TOKEN PUNTO\n");
        break;
  case 17:printf("TOKEN POR\n");
        break;
  case 18:printf("TOKEN  PARENTESIS ABRE\n");
        break;
  case 19:printf("TOKEN PARENTESIS CIERRA\n");
        break;
  case 20:printf("TOKEN DIVISION\n");
        break;
  case 21:printf("TOKEN DIFERENTE\n");
        break;
  case 22:printf("TOKEN MAYOR IGUAL\n");
        break;
  case 23:printf("TOKEN MENOR IGUAL\n");
        break;
  case 24:printf("TOKEN MAYOR QUE\n");
        break;
  case 25:printf("TOKEN MENOR QUE\n");
        break;
  case 26:printf("TOKEN IGUAL\n");
        break;
  case 27:printf("TOKEN COMA\n");
        break;
  case 28:printf("TOKEN ASIGNACION\n");
        break;
  case 29:printf("TOKEN PUNTO Y COMA\n");
        break;
  case 30:printf("TOKEN DOS PUNTOS\n");
        break;
  case 31:printf("TOKEN EOF\n");
        break;
  }
}

void imprimir(void *parametro){
  printf("%d,%d: se esperaba %s",  respuesta.fila,respuesta.columna,parametro);
}

void verificar(){
        if(respuesta.r==true)
                printf("compilacion correcta\n");
        else
                switch(respuesta.d){
                        case ERROR_PUNTOYCOMA:
                                imprimir(";");
                        break;
                        case ERROR_ID:
                                imprimir("identificador");
                        break;
                        case ERROR_PUNTO:
                                imprimir(".");
                        break;
                        case ERROR_PARENTESISCIERRA:
                                imprimir(")");
                        break;
                        case ERROR_ENTERO:
                                imprimir("numero");
                        break;
                        case ERROR_IGUAL:
                                imprimir("=");
                        break;
                        case ERROR_ASIGNACION:
                                imprimir(":=");
                        break;
                        case ERROR_THEN:
                                imprimir("then");
                        break;
                        case ERROR_DO:
                                imprimir("DO");
                        break;
                        case ERROR_END:
                                imprimir("end");
                        break;
                        case ERROR_SENTENCIA:
                                imprimir("sentencia");
                        break;
                        case ERROR_OPERADORLOGICO:
                                imprimir("operador logico");
                        break;
                }
}

void imprimir_sintagma(TSintagma s){
            switch(s ){
                case S_PROGRAM: printf("PROGRAM\n");
                        break;
                case S_BLOCK: printf("BLOCK\n");
                        break;
                case S_SENTENCIA: printf("SENTENCIA\n");
                        break;
                case S_BEGIN: printf("BEGIN\n");
                        break;
                case S_IF: printf("IF\n");
                        break;
                case S_FACTOR: printf("FACTOR\n");
                        break;
                case S_WHILE: printf("WHILE\n");
                        break;
                case S_TERMINO: printf("TERMINO\n");
                        break;
                case S_CONDICION: printf("CONDICION\n");
                        break;
                case S_EXPRESION: printf("EXPRESION\n");
                        break;
                case S_CONST: printf("CONST\n");
                        break;
                case S_VAR: printf("VAR\n");
                        break;
                case S_PROCEDURE: printf("PROCEDURE\n");
                        break;
                case S_DO:      printf("DO\n");
                        break;
                case S_CALL:      printf("CALL\n");
                        break;
                case S_ASIGNACION:      printf("ASIGNACION\n");
                        break;
                case S_IF_THEN: printf("THEN\n");
                        break;
                case SECCION_CONST: printf("SECCION CONST\n");
                        break;
                case S_ODD: printf("ODD\n");
                        break;
                default:
                                printf("Todos los demás !!! Provisional !!!\n");
                break;
        }


}

void imprimir_arbol(parbol temp){
 int j,i,num_nodos;
 parbol Tree;
 Ptoken Token;
 parbol Hijo;
 TSintagma Sintagma;

 for(j=1;j<=num;j++)
                printf("-");


 Tree = temp;
 num_nodos = numhijos_arbol(Tree);

 if(num_nodos == 0){
       Token = (Ptoken)Tree->info;
       imprimir_token(*Token);
 }else{
        Sintagma = (TSintagma)Tree->info;
        imprimir_sintagma(Sintagma );
        for(i=1; i<=num_nodos; i++)
        {
                Hijo = (parbol) leer_rama_arbol(Tree, i);
                num=num+4;
                imprimir_arbol(Hijo);
                num=num-4;
        }
 }
}


int cargar_archivo(char *ruta)    //carga el archivo a compilar
{
        if((file=fopen(ruta, "r"))!=NULL)//si la condicion es diferente de null entonces se cargo el archivo con exito
                return 1;
        else
                return 0;
}

int main(int argc, char* argv[]){
        parbol Arbol;
        crear_arbol(&Arbol);
        if( argc > 1){
                if(cargar_archivo(argv[1])){
                        respuesta = parser(file,Arbol);
                        if(respuesta.r) {
                                verificar();
                                //imprimir_arbol(Arbol);
                                traducir(Arbol);
                        }
                        else
                                verificar();
                }else
                        printf("error al cargar el archivo");
        }else{
                printf("Uso: %s archivo_pl0\n", argv[0]);
        }
        return 0;
}
//---------------------------------------------------------------------------




