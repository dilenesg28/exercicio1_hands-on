# exercicio1_hands-on
Exercício feito em sala, hands-on.

Veja o arquivo: exercicio.c

## Descrição do Exercício

Crie uma aplicação com FreeRTOS, com 3 threads.

A thread 1 envia o dado para uma fila de buffer (int) de 10 posições.

As threads 2 e 3 esperam o buffer, e são notificadas pela thread 1 que existe dado na fila de buffer. As notificações devem ser feitas de maneira intercalada, sendo uma vez para a thread 2 e na seguinte para a thread 3, assim sucessivamente.
## Explicação
Esse código é um exemplo de sincronização de produtor/consumidor usando fila + dois semáforos binários.
Garantindo que os consumidores se alternem no processamento dos dados enviados pela Task1.
