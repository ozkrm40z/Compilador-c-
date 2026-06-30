enum TtipDatos{ T_VARIABLE, T_CONSTANTE, T_PROCEDURE };
enum TTipo_Operador{OPR,LIT,LOD,JMP,STO,CAL,JPC,INT,PROCEDIMIENTO,IF,WHILE,FIN};
typedef TTipo_Operador tipo_operador;

struct _simbolo{
        char info[50];
        TtipDatos tipo;
        char valor[50];
};
typedef struct _simbolo Simbolo;

struct _TTablatraduccion{
        int linea;
        tipo_operador operador;
        union op{
                char valor[50];
               int posicion;
        }op;
};
typedef struct _TTablatraduccion Tabla;

void traducir(struct _arbol *A);
