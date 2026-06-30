#include "lista.h"

struct _arbol{
        void *info;
        plista lista;
};

typedef struct _arbol* parbol;

void crear_arbol(parbol *A);
void addrama_arbol(parbol A, void *info);
void *leer_rama_arbol(parbol A, int pos);
int numhijos_arbol(parbol A);

