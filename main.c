#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_RESTAURANTES 5

pthread_mutex_t pedidos[NUM_RESTAURANTES];
pthread_mutex_t motos[NUM_RESTAURANTES];

void* veterano(void* arg){
    int veteranoId = *(int*)arg;
    int restauranteId = rand() % NUM_RESTAURANTES; 

    printf("[Veterano %d]: Peguei a chave da moto do Restaurante %d.\n", veteranoId, restauranteId);
    pthread_mutex_lock(&motos[restauranteId]);

    sleep(1);

    printf("[Veterano %d]: Aguardando lanche do Restaurante %d...\n", veteranoId, restauranteId);
    pthread_mutex_lock(&pedidos[restauranteId]);

    printf("[Veterano %d]: Entrega realizada!\n", veteranoId);
    pthread_mutex_unlock(&motos[restauranteId]);
    pthread_mutex_unlock(&pedidos[restauranteId]);
    return NULL;
}

void* novato(void* arg){
    int novatoId = *(int*)arg;
    int restauranteId = rand() % NUM_RESTAURANTES; 

    printf("[Novato %d]: Peguei o lanche do Restaurante %d.\n", novatoId, restauranteId);
    pthread_mutex_lock(&pedidos[restauranteId]);

    sleep(1);

    printf("[Novato %d]: Aguardando a chave da moto do Restaurante %d...\n", novatoId, restauranteId);
    pthread_mutex_lock(&motos[restauranteId]);

    printf("[Novato %d]: Entrega realizada!\n", novatoId);
    pthread_mutex_unlock(&motos[restauranteId]);
    pthread_mutex_unlock(&pedidos[restauranteId]);
    return NULL;
}

int main(){
    //inicia mutex
    for(int l = 0; l < NUM_RESTAURANTES; l++){
        pthread_mutex_init(&pedidos[l], NULL);
        pthread_mutex_init(&motos[l], NULL);
    }

    //inicia threads
    pthread_t threads[8];
    int ids[8] = {0,1,2,3,4,5,6,7};

    for(int l = 0; l < 4; l++){
        pthread_create(&threads[l], NULL, veterano, &ids[l]);
    }

    for(int l = 4; l < 8; l++){
        pthread_create(&threads[l], NULL, novato, &ids[l]);
    }

    for(int l = 0; l < 8; l++){
        pthread_join(threads[l], NULL);
    }

    return 0;
}
