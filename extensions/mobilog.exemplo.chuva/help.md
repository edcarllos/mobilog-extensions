# Onde chove

Mostra a chuva que o clima do cenário simula, agora e ao longo do tempo.

- **No mapa** (camada *Onde chove*): um ponto escuro onde chove mais e um azul no lugar que você escolher,
  cada um com os mm/h de agora (os números aparecem com o mapa de perto).
- **No painel** (Extensões → Onde chove): o máximo, a média da área, quanto dela está com chuva e o vento.
  **Ir até onde chove mais** leva o mapa até lá.
- **Num ponto:** toque em **Escolher no mapa** e depois no lugar. A chuva ali passa a ser acompanhada.
- **Ao longo do tempo:** o máximo e a média nas últimas quatro horas simuladas, num gráfico que dá para
  fixar no mapa.

Ela trabalha com o **clima**: ligue-o em Área → O que é simulado. Com ele desligado, a extensão espera. O
trânsito pode estar ligado ou não.

Os valores mudam a cada minuto simulado. A área considerada é a do cenário com uma margem de 5 km.

Permissões: ler os campos da simulação (a chuva e o vento), desenhar no mapa e ferramentas no mapa (o
toque que escolhe o ponto).

O código está em [extensions/mobilog.exemplo.chuva](https://github.com/edcarllos/mobilog-extensions/tree/main/extensions/mobilog.exemplo.chuva) e usa só o SDK em C (`sdk/include/mobilog_ext.h`).
