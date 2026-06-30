
enum TTipoToken { TOKEN_ERROR,TOKEN_CONST,TOKEN_VAR,TOKEN_PROCEDURE,TOKEN_CALL,        //ENUMERADO DE LOS TIPOS DE TOKEN
                  TOKEN_BEGIN,TOKEN_END,TOKEN_IF,TOKEN_THEN,TOKEN_WHILE,TOKEN_DO,
                  TOKEN_ODD,TOKEN_ID,TOKEN_ENTERO,TOKEN_MAS,TOKEN_MENOS,TOKEN_PUNTO,
                  TOKEN_POR,TOKEN_PARENTESIS_ABRE,TOKEN_PARENTESIS_CIERRA,TOKEN_DIVISION,
                  TOKEN_DIFERENTE,TOKEN_MAYOR_IGUAL,TOKEN_MENOR_IGUAL,TOKEN_MAYOR_QUE,
                  TOKEN_MENOR_QUE,TOKEN_IGUAL,TOKEN_COMA,TOKEN_ASIGNACION,TOKEN_PUNTO_Y_COMA,
                  TOKEN_DOS_PUNTOS,TOKEN_EOF

};


struct _token{                  //structura para almacenar tipo y valor de tokens
             int fila,columna,tipo;
             union valr{
               char cad[50];
             }valr;
};

typedef struct _token Ptoken;

void cargar(FILE *a);
Ptoken scanner();//llamada al escanner
void vaciar();

 



