# Open Earth

[Explore the map](https://avery-ai.github.io/open-earth/) · [Add a place](https://github.com/avery-ai/open-earth/issues/new?template=place.md)

Help us rebuild the world digitally, one block at a time. Start with something you know better than a map does. A missing path through a park, a building that's too tall, the trees on your block. We want an open map people can use in games, art and simulations.

Our first two areas surround Fort Greene Park in Brooklyn and Washington Square Park in Manhattan. The preview shows simplified buildings, roads, paths, parks and a Brooklyn tree inventory. It's an editable starting point. Some heights are estimates.

[![Explore Fort Greene Park](docs/fort-greene.png)](https://avery-ai.github.io/open-earth/)

## Contribute in a minute

1. [Open the map](https://avery-ai.github.io/open-earth/), select a neighborhood and click a feature.
2. Choose **Suggest a correction**. GitHub fills in its ID. Describe what should change and how you know. You can also change the name or height, download the proposed edit and paste its contents into the issue.
3. If your neighborhood isn't here yet, [add a place](https://github.com/avery-ai/open-earth/issues/new?template=place.md). Anyone can suggest a location. A GitHub account is required to submit an issue.

Suggestions are public and reviewed before inclusion. Keep personal information out. Submit only your own observations or sources that permit reuse. No proprietary maps, game assets or street imagery. Contributions to the combined map are under ODbL 1.0. Code contributions are MIT.

## Make your own version

Use Node.js 22 or later. The sample data and preview need no packages.

```sh
node --test test.mjs
node preview.mjs
```

Open preview.html in a browser. Drop in your own data with **Open GeoJSON**. Local files stay on your device. The viewer understands WGS84 longitude and latitude, with kind set to building, park, path, road or tree. Heights are in meters.

Run `node build.mjs layers.json` for Brooklyn or `node build.mjs manhattan.json` for Manhattan to export world.geojson. Each manifest lists the sources in order. Swap a file to replace a layer, or append a credited file to apply corrections. Keep the original ID so an update survives future imports. A missing target stops the build. To change an entire shape, use action replace and provide its full geometry and properties. To delete it, use remove. A new feature needs a unique string ID and no action.

Example edit format for a fictional tree

```json
{"type":"FeatureCollection","features":[{"type":"Feature","id":"example/tree-1","geometry":null,"properties":{"action":"update","height":12}}]}
```

For another city, see [extracting an area](OSM.md). After reviewing changes, regenerate preview.html and copy it to docs/index.html for Pages. The game can separately test selected corrections. Edits do not change a live game.

## Sources and permissions

- Code is [MIT](LICENSE). Map data is separate. The combined database and OSM extracts are available under [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Credit [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Download the source [data](data) and see [OSM.md](OSM.md) for limitations.
- [NYC Parks Forestry Tree Points](https://data.cityofnewyork.us/d/hn5i-inap), [NYC terms](https://www.nyc.gov/main/terms-of-use). The bundled subset uses inventory coordinates and trunk diameters near Fort Greene. Heights are estimates. Run `node trees.mjs survey.json` on a downloaded NYC JSON array to rebuild from an updated survey.
