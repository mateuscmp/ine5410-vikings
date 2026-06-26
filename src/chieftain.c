#include <stdlib.h>
#include <math.h>
#include "../include/config.h"
#include "../include/chieftain.h"
#include "../include/valhalla.h"
void chieftain_init(chieftain_t *self, valhalla_t *valhalla)
{
    /* TODO: Adicionar código aqui se necessário! */
 
    self->valhalla = valhalla;
    self->table_position = -1;
    self->mutex_table = malloc(sizeof(pthread_mutex_t) * config.table_size);
    sem_init(&self->table_sem, 0, config.table_size);
    pthread_mutex_init(&self->mutex, NULL);
    for (unsigned int i = 0; i < config.table_size; i++)
        pthread_mutex_init(&self->mutex_table[i], NULL);
    plog("[chieftain] Initialized\n");
}

int chieftain_acquire_seat_plates(chieftain_t *self, int berserker)
{
    sem_wait(&self->table_sem);
    pthread_mutex_lock(&self->mutex);
    self->table_position = (self->table_position + 1) % config.table_size;
    int pos = self->table_position;
    pthread_mutex_unlock(&self->mutex);
    pthread_mutex_lock(&self->mutex_table[pos]);
    pthread_mutex_lock(&self->mutex_table[(pos + 1) % config.table_size]);
    /* TODO: Implementar! */
    sem_post(&self->table_sem);
    return pos;
}

void chieftain_release_seat_plates(chieftain_t *self, int pos)
{
    /* TODO: Implementar! */
    pthread_mutex_unlock(&self->mutex_table[pos]);
    pthread_mutex_unlock(&self->mutex_table[(pos + 1) % config.table_size]);
}

god_t chieftain_get_god(chieftain_t *self)
{
    /* TODO: Implementar! O código abaixo deve ser modificado! */
    god_t god = rand() % NUMBER_OF_GODS;
    pthread_mutex_lock(&self->mutex);
    unsigned int prayers = self->valhalla->prayers[god];
    if (valhalla_is_super(god) && ceil((double) prayers/self->valhalla->total_standard_prayers) > 1.1) {
        god = rand() % NUMBER_OF_GODS - 2;
    }
    if (!valhalla_is_super(god)) {
        god_t rival = valhalla_get_rival(god);
        unsigned int rival_prayers = self->valhalla->prayers[rival];
        if (ceil((double) prayers/rival_prayers) > 1.05)
            god = rival;
        self->valhalla->total_standard_prayers++;
    }
    pthread_mutex_unlock(&self->mutex);
    return god;
}

void chieftain_finalize(chieftain_t *self)
{
    /* TODO: Adicionar código aqui se necessário! */
    for (unsigned int i = 0; i < config.table_size; i++)
        pthread_mutex_destroy(&self->mutex_table[i]);
    free(self->mutex_table);
    pthread_mutex_destroy(&self->mutex);
    sem_destroy(&self->table_sem);
    plog("[chieftain] Finalized\n");
}
