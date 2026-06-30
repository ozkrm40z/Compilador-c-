#include "arbol.h"
enum TTipoSintagma{
               S_PROGRAM,S_BLOCK,SECCION_CONST,S_CONST,S_VAR,S_PROCEDURE,S_SENTENCIA,
               S_BEGIN,S_CALL,S_ASIGNACION,S_WHILE,S_DO,S_ODD,S_IF,S_IF_THEN,
               S_END,S_CONDICION,S_EXPRESION,S_TERMINO,S_FACTOR
};

enum errores{ ERROR_PUNTOYCOMA,ERROR_ID,ERROR_PUNTO,ERROR_PARENTESISCIERRA,ERROR_SCANNER,
              ERROR_FACTOR,ERROR_TERMINO,ERROR_ENTERO,ERROR_IGUAL,ERROR_ASIGNACION,ERROR_THEN,
              ERROR_SENTENCIA,ERROR_DO,ERROR_CONDICION,ERROR_END,ERROR_OPERADORLOGICO,ERROR_PROCEDURE,
              ERROR_BLOQUE

};

typedef TTipoSintagma TSintagma;

struct _answer{
          int fila,columna,d;
          bool r;
};

_answer parser(FILE *arch,struct _arbol *A);



