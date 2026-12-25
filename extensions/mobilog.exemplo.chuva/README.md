# Onde chove · Where it rains

Lê a chuva e o vento que o clima do cenário simula: onde chove mais, a média da área e a chuva num ponto escolhido. Funciona também sem o trânsito. É o exemplo de `modules` e da leitura de campos.

Reads the rain and the wind that the scenario's weather simulates: where it rains most, the mean of the area and the rain at a point you choose. It also works without the traffic. This is the example of `modules` and of reading fields.

- **id:** `mobilog.exemplo.chuva` · **versão / version:** 1.0.0 · **licença / license:** MIT
- **linguagem / language:** C (só o SDK, sem biblioteca C) / C (the SDK only, no C library)
- **módulos / modules:** clima
- **permissões / permissions:** campos.ler, mapa.desenhar, mapa.ferramentas
- **manual:** [help.md](help.md) · [help.en.md](help.en.md) · **novidades / changes:** [CHANGELOG.md](CHANGELOG.md)

```sh
mobilog_ext build extensions/mobilog.exemplo.chuva
mobilog_ext test extensions/mobilog.exemplo.chuva
mobilog_ext check extensions/mobilog.exemplo.chuva
```

Uma extensão oficial do Mobilog: só o mantenedor publica versões novas. Sugestões e correções por
pull request são bem-vindas. / An official Mobilog extension: only the maintainer publishes new
versions. Suggestions and fixes by pull request are welcome.
