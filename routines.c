/*
** EPITECH PROJECT, 2025
** G-CCP-400-LIL-4-1-panoramix-10
** File description:
** routines.c
*/

#include <stdio.h>
#include "village.h"

int druid_refill_action(village_t *v)
{
    sem_wait(&v->druid_sem);
    pthread_mutex_lock(&v->pot_mutex);
    v->nb_refills--;
    printf("Druid: Ah! Yes, yes, I'm awake! Working on it! "
        "Beware I can only make %d more refills after this one.\n",
        v->nb_refills);
    v->current_portions = v->pot_size;
    for (int i = 0; i < v->pot_size; i++)
        sem_post(&v->villager_sem);
    if (v->nb_refills == 0) {
        printf("Druid: I'm out of viscum. I'm going back to... zZz\n");
        pthread_mutex_unlock(&v->pot_mutex);
        return 1;
    }
    pthread_mutex_unlock(&v->pot_mutex);
    return 0;
}

void *druid_routine(void *arg)
{
    village_t *v = (village_t *)arg;

    printf("Druid: I'm ready... but sleepy...\n");
    while (1)
        if (druid_refill_action(v) == 1)
            break;
    return NULL;
}

void villager_drink(villager_t *villager)
{
    village_t *v = villager->village;

    pthread_mutex_lock(&v->pot_mutex);
    printf("Villager %d: I need a drink... I see %d servings left.\n",
        villager->id, v->current_portions);
    if (v->current_portions == 0) {
        printf("Villager %d: Hey Pano wake up! We need more potion.\n",
            villager->id);
        sem_post(&v->druid_sem);
    }
    pthread_mutex_unlock(&v->pot_mutex);
    sem_wait(&v->villager_sem);
    pthread_mutex_lock(&v->pot_mutex);
    v->current_portions--;
    pthread_mutex_unlock(&v->pot_mutex);
}

void villager_fight(villager_t *villager, int *fights_left)
{
    (*fights_left)--;
    printf("Villager %d: Take that roman scum! Only %d left.\n",
        villager->id, *fights_left);
}

void *villager_routine(void *arg)
{
    villager_t *villager = (villager_t *)arg;
    village_t *v = villager->village;
    int fights_left = v->nb_fights;

    printf("Villager %d: Going into battle!\n", villager->id);
    while (fights_left > 0) {
        villager_drink(villager);
        villager_fight(villager, &fights_left);
    }
    printf("Villager %d: I'm going to sleep now.\n", villager->id);
    return (NULL);
}
