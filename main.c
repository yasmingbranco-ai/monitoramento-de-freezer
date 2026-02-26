#include <stdio.h>
#include <stdlib.h>     // rand() e srand()
#include <time.h>       // time()
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

int tempo = 10;
#define entrada 5
bool led=0;

void app_main(void)
{
  gpio_set_direction(4,GPIO_MODE_OUTPUT); //led probelma
  gpio_set_direction(entrada,GPIO_MODE_OUTPUT); //led aviso
  // Inicializa a semente do gerador
  srand((unsigned int) time(NULL));

  while (1)
  {
    // Intervalo desejado
    int min = 0;
    int max = 100;

    // Fórmula para intervalo personalizado
    int numero = (rand() % (max - min + 1)) + min;
    {
      if (numero>40) { //temperatura alta
        if (tempo>0) tempo--;    
        printf("  %d (alta), %d (contagem)\n", numero, tempo); 
        gpio_set_level(entrada,1);
      }
      if (numero<=40) {  //temperatura normal
        tempo=10;
        printf("  %d (normal), %d (contagem)\n", numero, tempo);
        gpio_set_level(entrada,0);
      }
      vTaskDelay(pdMS_TO_TICKS(900));
      if (tempo==0) 
      {
        printf("a porta do freezer esta aberta!\n");
        led=!led;
        gpio_set_level(4,led);
        vTaskDelay(100 / portTICK_PERIOD_MS);
      }
    }
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}




    
