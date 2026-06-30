
struct _plista{
        void *info;
        struct _plista *siguiente;
};

typedef struct _plista*   plista;

void crear_lista(plista *tlista);
void agregar_lista(plista *tlista, void *info);
int numnodos_lista(plista tlista);
void* leer_elemento_lista(plista lista, int pos);
