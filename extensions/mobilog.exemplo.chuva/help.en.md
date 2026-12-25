# Where it rains

Shows the rain that the scenario's weather simulates, now and over time.

- **On the map** (layer *Where it rains*): a dark dot where it rains most and a blue one at the place you
  choose, each with its mm/h right now (the numbers show when the map is close).
- **In the panel** (Extensions → Where it rains): the maximum, the mean of the area, how much of it is wet
  and the wind. **Ir até onde chove mais** takes the map there.
- **At a point:** press **Escolher no mapa**, then the place. The rain there is followed from then on.
- **Over time:** the maximum and the mean of the last four simulated hours, in a chart you can pin to the map.

It works on the **weather**: turn it on in Área → O que é simulado. While it is off, the extension waits.
The traffic may be on or off.

The values change every simulated minute. The area is the scenario's, with a margin of 5 km.

Permissions: read the simulation's fields (the rain and the wind), draw on the map and map tools (the tap
that chooses the point).

The code is in [extensions/mobilog.exemplo.chuva](https://github.com/edcarllos/mobilog-extensions/tree/main/extensions/mobilog.exemplo.chuva) and uses only the C SDK (`sdk/include/mobilog_ext.h`).
