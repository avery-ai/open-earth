# Open Earth

[Explore a 3D Brooklyn street](https://avery-ai.github.io/open-earth/street.html) · [Download the model](https://avery-ai.github.io/open-earth/output/ThirdStreet.glb) · [Get collision boxes](https://avery-ai.github.io/open-earth/output/collision.json) · [Explore the New York map](https://avery-ai.github.io/open-earth/)

Help build an open 3D world that people can use in their own games. Start with a Brooklyn block, generate city geometry from open map data, or contribute a generator for the architecture of your neighborhood.

## Put Brooklyn in your game

Download the GLB above and import it into a glTF 2.0 viewer or engine. The block has 29 separate brownstones, stoops, windows, ironwork, street trees, pavement and an asphalt road. Units are metres with Y up. [The Three.js example](example.html) loads the same standalone asset you can download.

The collision file provides full box sizes and centers for houses, sidewalks and the road. Supply your physics engine's static box constructor as the third argument. The example viewer only counts the boxes. Trees, stairs and railings need finer colliders. For engines that change units or axes on import, apply that same transform to each box.

```js
import {addBrooklyn} from './brooklyn/load.js'
await addBrooklyn(scene, '/assets/', (name, center, size) => {
  // Register a static box in your physics engine. Half extents are size / 2.
})
```

[Brownstone.h](brooklyn/Brownstone.h) and [BrooklynTrees.h](brooklyn/BrooklynTrees.h) are portable versions of the exterior generation code used by Super Earth. The exporter builds static leaves and simpler PBR materials. It does not include the game's renderer, interiors, people, gameplay or destruction. The block is a detailed example and is separate from the citywide footprint models.

## Contribute code

Fork the project, install Node.js 22+ and a C++17 compiler, and run these commands from the repository root. Set CXX to your compiler path if needed. The example opens at http://127.0.0.1:48129/ after you start it.

```sh
npm ci --ignore-scripts
npm test
npm run brooklyn
npm run example
```

Edit a procedural facade, add a tree species, improve the lighting, or add another neighborhood style. Include a before and after image and a test with your pull request. [Contributor guide](CONTRIBUTING.md) · [Suggest a place](https://github.com/avery-ai/open-earth/issues/new?template=place.md)

## Build your city

The same [roof and shared wall code](roof-core.mjs) used for Brooklyn turns mapped footprints into OBJ geometry. Use a fresh output directory for each build. The report lists any skipped or repaired shapes. The OBJ files use metres and Y up, without the detailed street's materials.

```sh
# Build both included boroughs, or just Manhattan.
npm run city -- docs/tiles output/nyc
npm run city -- docs/tiles output/midtown-and-beyond Manhattan

# Bring your own node-sorted OpenStreetMap extract. Replace the example bounds.
node osm.mjs region.osm.pbf output/district -74.006 40.724 -73.989 40.737
npm run city -- output/district/osm.geojson output/model
```

Custom areas use a local origin at the first building. Only use small areas with this local projection. For the bundled NYC data, all tiles use the same Brooklyn origin. Thirty matched Fort Greene buildings have multiple roof sections.

## Coverage

| Area | Building outlines | Road segments | Paths | Parks | Survey trees |
|---|---:|---:|---:|---:|---:|
| Brooklyn | 330,907 | 24,242 | 88,415 | 436 | 868 |
| Manhattan | 45,416 | 12,380 | 43,216 | 399 | 0 |

These are features extracted from the bundled snapshot. Counts are not a census. Tree data covers a small area near Fort Greene. Many heights are estimated. The browser map streams 331 tiles as you pan. It uses simple outlines, including for buildings with setbacks. It does not provide complete land cover, complex multipolygons or the other three boroughs.

Check [the Empire State Building](https://avery-ai.github.io/open-earth/#empire-state-building) by selecting the central footprint. Its source is [way 34633854](https://www.openstreetmap.org/way/34633854) and its OBJ object is way_34633854 in -7399_4074.obj. [Coverage tests](coverage.test.mjs) recount every tile and check six named landmarks.

## Sources and permissions

- Original code is [MIT](LICENSE). The vendored Three.js files have [their own MIT notice](docs/three/LICENSE). [Poly Haven materials](brooklyn/materials/CREDITS.txt) are CC0.
- The map database, derived footprints, lot layouts and combined map data are [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Credit [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Keep source attribution when sharing models. See [data and rebuild notes](OSM.md).
- [NYC borough boundaries](https://data.cityofnewyork.us/d/gthc-hcne) and [NYC Parks Forestry Tree Points](https://data.cityofnewyork.us/d/hn5i-inap) come from NYC Open Data. [City terms](https://www.nyc.gov/main/terms-of-use).
