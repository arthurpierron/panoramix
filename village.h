/*
** EPITECH PROJECT, 2025
** G-CCP-400-LIL-4-1-panoramix-10
** File description:
** village.h
*/

#ifndef VILLAGE_H
    #define VILLAGE_H

    #include <pthread.h>
    #include <semaphore.h>

typedef struct village_s {
    int nb_villagers;
    int pot_size;
    int nb_fights;
    int nb_refills;

    int current_portions;

    pthread_mutex_t pot_mutex;
    sem_t villager_sem;
    sem_t druid_sem;
} village_t;

typedef struct villager_s {
    int id;
    village_t *village;
} villager_t;

void destroy_village(village_t *village);
int run_simulation(village_t *village);
void *druid_routine(void *arg);
void *villager_routine(void *arg);

#endif
