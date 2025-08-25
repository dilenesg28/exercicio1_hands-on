#include <stdio.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

// usados para sincronizar o acesso dos consumidores.
SemaphoreHandle_t xBinarySemaphore1 = NULL;
SemaphoreHandle_t xBinarySemaphore2 = NULL;

//fila de inteiros onde os valores são passados do produtor para os consumidores.
QueueHandle_t xQueue = NULL;

void Task1(void *pvParameters)
{
    // Task1 → produtora: gera valores inteiros sequenciais e coloca na fila.

    int value = 0;
    int vez = 1; // alterna entre semáforos
    while (1) 
    {
        value++;
        if(xQueueSend(xQueue, &value, portMAX_DELAY) == pdTRUE) {
            printf("[Produtor] Enviou %d\n", value);
            if(vez == 1) 
            {
                xSemaphoreGive(xBinarySemaphore1); // Libera o semáforo 1
                vez = 2; // Alterna para o semáforo 2
            } else 
            {
                xSemaphoreGive(xBinarySemaphore2); // Libera o semáforo 2
                vez = 1; // Alterna para o semáforo 1
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay de 1 segundo
    }
}

void Task2(void *pvParameters)
{
    while (1) 
    {
        //Task2 → consumidora: retira valores da fila, mas só quando o semáforo 1 é liberado.

        if(xSemaphoreTake(xBinarySemaphore1, portMAX_DELAY) == pdTRUE) 
        {
            int value;
            if(xQueueReceive(xQueue, &value, portMAX_DELAY) == pdTRUE) 
            {
                printf("[Consumidor 1] Recebeu %d\n", value);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1)); // Delay de 1 milisegundo
    }
}

void Task3(void *pvParameters)
{
    while (1) 
    {
        //Task3 → consumidora: retira valores da fila, mas só quando o semáforo 2 é liberado.

        if(xSemaphoreTake(xBinarySemaphore2, portMAX_DELAY) == pdTRUE) 
        {
            int value;
            if(xQueueReceive(xQueue, &value, portMAX_DELAY) == pdTRUE) 
            {
                printf("[Consumidor 2] Recebeu %d\n", value);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1)); // Delay de 1 milisegundo
    }
}

void app_main(void)
{
    // 3 filas
    // 2 semáforos 
    // 1 fila

    // Obs.: os semáforos e filas devem ser criados antes de iniciar as tasks

    xBinarySemaphore1 = xSemaphoreCreateBinary(); // Cria um semáforo binário
    xBinarySemaphore2 = xSemaphoreCreateBinary(); // Cria um semáforo binário    

    if (xBinarySemaphore1 == NULL && xBinarySemaphore2 == NULL) 
    {
        printf("Falha ao criar semáforo binário\n");
        return;
    }

    xQueue = xQueueCreate(10, sizeof(int)); // Cria uma fila com capacidade para 10 inteiros

    if(xQueue == NULL) 
    {
        printf("Falha ao criar fila\n");
        return;
    }

    xTaskCreate(Task1, // Função da task
                "Task1", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );

    xTaskCreate(Task2, // Função da task
                "Task2", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );

    xTaskCreate(Task3, // Função da task
                "Task3", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );

}
