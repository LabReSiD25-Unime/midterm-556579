#include "operazioni.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

movimento* head=NULL;
pthread_mutex_t mutex =PTHREAD_MUTEX_INITIALIZER;

void aggiungi_movimento(int id, float importo, char* causale) {
    pthread_mutex_lock(&mutex);
    movimento* nuovo = malloc(sizeof(movimento));
    nuovo->id = id;
    nuovo->importo = importo;
    strncpy(nuovo->causale, causale, sizeof(nuovo->causale));
    nuovo->next = head;
    head = nuovo;
    pthread_mutex_unlock(&mutex);
}

void elimina_movimento(int id) {
    pthread_mutex_lock(&mutex);
    movimento *curr = head, *prev = NULL;
    while (curr != NULL) {
        if (curr->id == id) {
            if (prev == NULL) {
                head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            pthread_mutex_unlock(&mutex);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    pthread_mutex_unlock(&mutex);
}

void aggiorna_movimento(int id, float nuovo_importo, char* nuova_causale) {
    pthread_mutex_lock(&mutex);
    movimento* curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            curr->importo = nuovo_importo;
            strncpy(curr->causale, nuova_causale, sizeof(curr->causale));
            return;
        }
        curr = curr->next;
    }
    pthread_mutex_unlock(&mutex);
}

void lista_movimenti(char* risposta) {
    pthread_mutex_lock(&mutex);
    movimento* curr = head;
    char riga[150];
    risposta[0] = '\0';
    while (curr != NULL) {
        snprintf(riga, sizeof(riga), "ID: %d, Importo: %.2f, Causale: %s\n", curr->id, curr->importo, curr->causale);
        strncat(risposta, riga, BUFFER_SIZE - strlen(risposta) - 1);
        curr = curr->next;
    }
    pthread_mutex_unlock(&mutex);
}