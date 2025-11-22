#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <semaphore.h>
#include "operazioni.h"

sem_t semaforo;

// Funzione che gestisce la comunicazione con il client
void* function_thread(void* arg) {
    int sock = *((int*)arg);  // Cast del parametro arg per ottenere il file descriptor del socket
    char buffer[BUFFER_SIZE] = {0};
    //char* reply = "digita un operazione da eseguire:\n1: ADD, 2: DELETE, 3: UPDATE, 4: LIST";
    
    while(1){
        // Ricezione dei dati dal client
        int n= read(sock, buffer, BUFFER_SIZE-1);
        if (n<=0){
            printf("client disconnesso\n");
            break;
        }
        buffer[n]='\0';
        int scelta = atoi(buffer);
        memset(buffer, 0, sizeof(buffer));

        printf("scelta client: %s\n", buffer);
        switch(scelta){
            case 1:{
                int id;
                float importo;
                char causale[LEN_CAUSALE];
                char* case1="inserire: ID_operazione, importo, causale ";
                send(sock, case1, strlen(case1), 0);
                memset(buffer, 0, sizeof(buffer));
                int n= read(sock, buffer, sizeof(buffer));
                if (n<=0){
                    printf("client disconnesso\n");
                    break;
                }
                buffer[n]='\0';
                if (sscanf(buffer, "%d %f %s", &id, &importo, causale) == 3) {
                    aggiungi_movimento(id, importo, causale);
                    printf("nuovo movimento aggiunto\n");
                } 
                else {
                    //write(sock, "errore nel passare gli elementi.\n", 23);
                    //send(sock, strcat("errore",reply), strlen(reply+10), 0);
                }
                break;
            } 
            case 2:{
                int id;
                char* case2="inserire ID del movimento da eliminare: ";
                send(sock, case2, strlen(case2), 0);
                memset(buffer, 0, sizeof(buffer));
                int n= read(sock, buffer, sizeof(buffer));
                if (n<=0){
                    printf("client disconnesso\n");
                    break;
                }
                buffer[n]='\0';
                if (sscanf(buffer, "%d", &id) == 1) {
                    elimina_movimento(id);
                    printf("movimento eliminato\n");
                } else {
                    //write(sock, "errore nel passaggio del valore.\n", 26);
                }
                break;
            } 
            case 3:{
                int id;
                float importo;
                char causale[LEN_CAUSALE];
                char* case3="inserire ID_movimento, importo aggiornato, causale aggiornato: ";
                send(sock, case3, strlen(case3), 0);
                memset(buffer, 0, sizeof(buffer));
                int n= read(sock, buffer, sizeof(buffer));
                if (n<=0){
                    printf("client disconnesso\n");
                    break;
                }
                buffer[n]='\0';
                if (sscanf(buffer, "%d %f %s", &id, &importo, causale) == 3) {
                    aggiorna_movimento(id, importo, causale);
                    printf("movimento aggiornato\n");
                } 
                else {
                    //write(sock, "errore nel passare gli elementi.\n", 23);
                    //send(sock, strcat("errore",reply), strlen(reply+10), 0);
                }
                break;
            }
            case 4:{
                char risposta[BUFFER_SIZE];
                lista_movimenti(risposta);
                write(sock, risposta, strlen(risposta));
                break;
            }
        }
    }
    // Chiusura del socket
    sem_post(&semaforo);
    close(sock);
    return NULL;
}

int main() {
    sem_init(&semaforo, 0, MAX_NUM);
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    pthread_t thread_id;

    // Creazione del socket del server
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding del socket
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Ascolto sulla porta
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server in ascolto sulla porta %d...\n", PORT);

    while(1){
        sem_wait(&semaforo);
        // Accettazione di una connessione in arrivo
        if ((client_fd = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            close(server_fd);
            exit(EXIT_FAILURE);
        }
        printf("Connessione stabilita con il client\n");

        // Creazione di un nuovo thread per gestire la comunicazione con il client
        if (pthread_create(&thread_id, NULL, function_thread, (void*)&client_fd) != 0) {
            perror("Thread creation failed");
            close(client_fd);
            close(server_fd);
            exit(EXIT_FAILURE);
        }

    }

    // Chiusura del socket del server
    sem_destroy(&semaforo);
    close(server_fd);
    return 0;
}
