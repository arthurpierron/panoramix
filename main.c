/*
** EPITECH PROJECT, 2025
** G-CCP-400-LIL-4-1-panoramix-10
** File description:
** main.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include "village.h"

int init_village(village_t *village, char **argv)
{
    village->nb_villagers = atoi(argv[1]);
    village->pot_size = atoi(argv[2]);
    village->nb_fights = atoi(argv[3]);
    village->nb_refills = atoi(argv[4]);
    if (village->nb_villagers <= 0 || village->pot_size <= 0
        || village->nb_fights <= 0 || village->nb_refills <= 0) {
        printf("USAGE: ./panoramix <nb_villagers> ");
        printf("<pot_size> <nb_fights> <nb_refills>\n");
        printf("Values must be >0.\n");
        return 84;
    }
    village->current_portions = village->pot_size;
    pthread_mutex_init(&village->pot_mutex, NULL);
    sem_init(&village->villager_sem, 0, village->pot_size);
    sem_init(&village->druid_sem, 0, 0);
    return 0;
}

void destroy_village(village_t *village)
{
    pthread_mutex_destroy(&village->pot_mutex);
    sem_destroy(&village->villager_sem);
    sem_destroy(&village->druid_sem);
}

int run_simulation(village_t *village)
{
    pthread_t druid_thread;
    pthread_t *villager_threads;
    villager_t *villager_data;

    villager_threads = malloc(sizeof(pthread_t) * village->nb_villagers);
    villager_data = malloc(sizeof(villager_t) * village->nb_villagers);
    if (!villager_threads || !villager_data)
        return 84;
    pthread_create(&druid_thread, NULL, druid_routine, village);
    for (int i = 0; i < village->nb_villagers; i++) {
        villager_data[i].id = i;
        villager_data[i].village = village;
        pthread_create(&villager_threads[i], NULL, villager_routine,
            &villager_data[i]);
    }
    for (int i = 0; i < village->nb_villagers; i++)
        pthread_join(villager_threads[i], NULL);
    free(villager_threads);
    free(villager_data);
    return 0;
}

int main(int argc, char **argv)
{
    village_t village;

    if (argc != 5) {
        printf("USAGE: ./panoramix <nb_villagers> ");
        printf("<pot_size> <nb_fights> <nb_refills>\n");
        return 84;
    }
    if (init_village(&village, argv) == 84)
        return 84;
    if (run_simulation(&village) == 84)
        return 84;
    destroy_village(&village);
    return 0;
}
