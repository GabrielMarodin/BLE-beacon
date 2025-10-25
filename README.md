# BLE_Beacon

Funcionamento:
1. Inicia a memória
2. Libera a memória do bluetooth (não é utilizado)
3. Inicia o controlador e o BLE
4. Loop
  - Atualiza o beacon com o dado do sensor
  - inicia o broadcast
  - faz o broadcast por 10 segundos
  - termina o broadcast
  - entra em deep sleep por 1 hora

