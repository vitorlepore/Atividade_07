#include <zephyr/kernel.h>
#include <stdio.h>

volatile int saldo_vitrine = 0;

K_SEM_DEFINE(sem_paes, 0, 10);  // Começa com 0 pães disponíveis
K_SEM_DEFINE(sem_vagas, 10, 10); // Começa com 10 vagas livres na vitrine

// Mutex, garantindo exclusão mútua na escrita do print e alteração do contador
K_MUTEX_DEFINE(vitrine_mutex);

void padeiro_thread(void *p1, void *p2, void *p3) {
    while (1) {
        k_msleep(1000); // Tempo de produção do pão
        
        // Consome uma vaga, se a vitrine estiver cheia (vagas=0), o padeiro bloqueia
        k_sem_take(&sem_vagas, K_FOREVER);
        
        k_mutex_lock(&vitrine_mutex, K_FOREVER);
        saldo_vitrine++;
        printk("[PADEIRO] Semas - Colocou pao. Saldo: %d\n", saldo_vitrine);
        k_mutex_unlock(&vitrine_mutex);
        
        // Incrementa o semáforo de pães, liberando os clientes que estavam bloqueados
        k_sem_give(&sem_paes);
    }
}

void cliente_thread(void *p1, void *p2, void *p3) {
    while (1) {
        k_msleep(1500); // Tempo de consumo do pão
        
        // Consome um pão, se a vitrine estiver vazia (paes=0), o cliente bloqueia 
        k_sem_take(&sem_paes, K_FOREVER);
        
        k_mutex_lock(&vitrine_mutex, K_FOREVER);
        saldo_vitrine--;
        printk("[CLIENTE] Semas - Retirou pao. Saldo: %d\n", saldo_vitrine);
        k_mutex_unlock(&vitrine_mutex);
        
        // Incrementa o semáforo de vagas, avisando ao padeiro que há espaço livre
        k_sem_give(&sem_vagas);
    }
}

K_THREAD_DEFINE(padeiro_id, 1024, padeiro_thread, NULL, NULL, NULL, 7, 0, 0);
K_THREAD_DEFINE(cliente_id, 1024, cliente_thread, NULL, NULL, NULL, 7, 0, 0);

int main(void) {
    printk("=== Padaria Sincronizada com Semaforos Iniciada ===\n");
    return 0;
}