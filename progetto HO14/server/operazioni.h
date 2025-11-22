#ifndef OPERAZIONI_H
#define OPERAZIONI_H

#define PORT 8080
#define MAX_NUM 10
#define BUFFER_SIZE 1024
#define LEN_CAUSALE 100

typedef struct movimento{
    int id;
    float importo;
    char causale[100];
    struct movimento* next;
}movimento;

extern movimento* head;

void aggiungi_movimento(int id, float importo, char* causale);
void elimina_movimento(int id);
void aggiorna_movimento(int id, float nuovo_importo, char* nuova_causale);
void lista_movimenti(char* risposta);
#endif
