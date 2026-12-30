# Novidades / Changes

## Depois do app 0.26 / after app 0.26

- Resolvedores: entre duas soluções inviáveis (um pedido já atrasado, por exemplo), o app fica com a mais perto de ser
  viável, e não com a mais barata. Os pacotes publicados não mudam. Em C++, `VrpSolution` ganhou `violation`.
- Formato: um módulo que usa uma variável global que não existe é recusado; um catálogo ou uma assinatura com campos do
  tipo errado não param mais o app; tirar uma extensão da loja de um
  servidor tira todas as versões dela.
- Solvers: of two infeasible solutions (an order already late, for instance), the app keeps the nearest to feasible, not
  the cheapest. Published packages don't change. In C++, `VrpSolution` has a new field, `violation`.
- Format: a module that uses a global variable that doesn't exist is refused; a catalog or a signature with fields of the
  wrong type no longer stops the app; taking an extension out of a server's store takes
  out every version of it.

## Com o app 0.23 / with app 0.23 — alagamentos / floods

- Módulo novo, `alagamentos`, com o campo `agua` (cm). O `check` o conhece, e o `test` responde com água de exemplo.
- A new module, `alagamentos` (the floods), with the field `agua` (cm). `check` knows it, and `test` answers with sample water.

## 2026-12 — campos das queimadas / the wildfires' fields

- Módulo novo, `queimadas`, com os campos `fogo`, `queimado`, `chegada` e `fumaca`; o clima ganha `umidade`. O que
  é cada um, e como ler uma grade que cresce com o fogo, está em `docs/pt/conceitos.md`. Nenhuma função nova.
- `mobilog_ext`: o `check` conhece `queimadas`, e o `test` responde com um fogo de exemplo a quem o declara.
- A new module, `queimadas` (the wildfires), with the fields `fogo`, `queimado`, `chegada` and `fumaca`; the weather
  gets `umidade`. What each one is, and how to read a grid that grows with the fire, is in `docs/en/concepts.md`.
  No new functions.
- `mobilog_ext`: `check` knows `queimadas`, and `test` answers with a sample fire to whoever declares it.

## 2026-12 — módulos da simulação e campos / simulation modules and fields

- Manifesto: `modules`, os módulos da simulação de que a extensão precisa ligados (`trafego`, `clima`). Sem o
  campo vale `["trafego"]`, e os pacotes já publicados continuam iguais. Com um deles desligado no cenário, a
  extensão espera e o app diz por quê. O índice da loja o leva quando não é só o trânsito.
- API: `field.list` e `field.read`, com a permissão nova `campos.ler`, leem as grades que os módulos calculam
  (a chuva, o vento). No SDK, `mlx_field_version`, `mlx_field_read` e `mlx_field_at` (C) e `mlx::Field` (C++).
  Nada que já existia mudou de número ou de formato.
- `mobilog_ext`: o `check` avisa de módulos que não conhece e recomenda `minAppVersion` a quem usa o que é
  novo; o `test` responde com campos de exemplo a quem declara `clima`.
- Extensão nova: Onde chove (`mobilog.exemplo.chuva`).
- Manifest: `modules`, the simulation modules the extension needs on (`trafego`, `clima`). Without the field it
  is `["trafego"]`, and the packages already published stay the same. While one of them is off in the scenario,
  the extension waits and the app says why. The store's index carries it when it isn't just the traffic.
- API: `field.list` and `field.read`, with the new permission `campos.ler`, read the grids the modules compute
  (the rain, the wind). In the SDK, `mlx_field_version`, `mlx_field_read` and `mlx_field_at` (C) and
  `mlx::Field` (C++). Nothing that already existed changed its number or format.
- `mobilog_ext`: `check` warns about modules it doesn't know and recommends `minAppVersion` to whoever uses what
  is new; `test` answers with sample fields to whoever declares `clima`.
- New extension: Where it rains (`mobilog.exemplo.chuva`).

## 2026-11 — `icon` das contribuições sai / contributions' `icon` removed

- Manifesto: o `icon` de cada item de `contributes` não é mais lido (o app nunca o usou; o ícone
  mostrado é o da extensão, `icon` e `iconMono`). Manifestos que o trazem continuam válidos.
- Manifest: the `icon` of each `contributes` item is no longer read (the app never used it; the icon
  shown is the extension's, `icon` and `iconMono`). Manifests that carry it stay valid.

## 2026-11 — ícone de uma cor / one-colour icon

- Manifesto: `iconMono` (opcional, recomendado), o símbolo numa cor só; o app o pinta na cor do tema nas
  abas, na barra do celular e nos cabeçalhos (Mobilog 0.20.0). O índice da loja leva o SVG; o `check`
  o desenha como o `icon` e recomenda quando falta; os modelos e as 5 oficiais já têm o seu.
- Manifest: `iconMono` (optional, recommended), the symbol in one colour; the app paints it in the
  theme's colour in its tabs, the phone's bar and the headers (Mobilog 0.20.0). The store's index
  carries the SVG; `check` draws it like `icon` and recommends it when missing; the templates and the
  5 official ones have theirs.

## 2026-10 — o repositório público / the public repository

- A biblioteca do formato `.mlx`, o SDK e o `mobilog_ext` saem do Mobilog para cá (MIT).
- A Loja Mobilog: `mobilog_store/`, índice assinado, publicação pelo CI a partir do código revisado.
- `mobilog_ext`: `new`, `build` (sem CMake, reprodutível), `check`, `test` (sem o app, inclusive
  resolvedores), `catalog`, `doc`.
- As 5 extensões oficiais com ícones, capturas, textos em inglês e novidades.
- Manuais em português e inglês, FAQ, diretrizes, especificação do formato.
