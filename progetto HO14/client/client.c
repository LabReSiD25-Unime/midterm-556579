#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char hello[1024];
    char buffer[1024] = {0};
    
    //rimozione del carattere \n che fgets può inserire
    hello[strcspn(hello, "\n")] = 0;
    
    // Creazione del socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Conversione dell'indirizzo IP
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }

    // Connessione al server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return -1;
    }

    while(1){
        printf("digita un operazione da eseguire:\n1: ADD\n2: DELETE\n3: UPDATE\n4: LIST\n");
        fgets(hello, sizeof(hello), stdin);  
        hello[strcspn(hello, "\n")] = 0;
        send(sock, hello, strlen(hello), 0);
        read(sock, buffer, 1024);
        printf("Server reply: %s\n", buffer);
        int controllo=atoi(hello);
        memset(buffer, 0, sizeof(buffer));
        if(controllo==1|| controllo==2 || controllo==3){
            fgets(hello, sizeof(hello), stdin);  
            hello[strcspn(hello, "\n")] = 0;
            send(sock, hello, strlen(hello), 0);
        }else if(controllo!=4)
        {
            printf("Operazione non disponibile..\n");
        }
    }
    
    // Chiusura del socket
    close(sock);
    return 0;
}
