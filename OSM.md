# Fort Greene Park and Washington Square Park

The [Brooklyn](data/osm.geojson) and [Manhattan](data/manhattan/osm.geojson) extracts contain © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright) data and are available under the [Open Database License 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Keep visible OpenStreetMap attribution on maps and make the adapted database available under the same license when sharing. The extraction script uses the MIT license.

## Rebuild

Download [NewYork.osm.pbf from BBBike](https://download.bbbike.org/osm/bbbike/NewYork/NewYork.osm.pbf). The local input had SHA-256 `d128278787dc1de8f9abfad52d2768b3051c610d1239236b9059a5c18e7ae7f1`. BBBike updates its downloads, so newer inputs may produce different features. With Node.js 20 or later, run these commands from this folder.

```sh
npm install --no-save --package-lock=false osm-pbf-parser@2.3.0
node osm.mjs /path/to/NewYork.osm.pbf
node osm.mjs /path/to/NewYork.osm.pbf data/manhattan -74.006 40.724 -73.989 40.737
```

The first command after installation extracts Fort Greene Park. The second extracts Washington Square Park. For any other location, supply the output directory followed by west, south, east and north bounds in WGS84 decimal degrees. The script writes osm.geojson there and selects complete ways with at least one node inside the box. The default box lies between 73.984° W and 73.967° W and between 40.685° N and 40.698° N. Ways extending more than 0.005° beyond this box are omitted. Each ID identifies the source way, such as [way/20512138](https://www.openstreetmap.org/way/20512138).

Buildings and parks use simple closed outlines. Multipolygon relations and courtyards are not reconstructed. Roads and paths use centerlines, including sidewalks and steps. Height is in meters, from numeric height tags with optional meter or foot units, then an estimate of 3 m per tagged level, then a 9 m fallback. Non-buildings have zero height. Unnamed features have an empty name.

## Two-borough map

Run npm run tiles -- /path/to/NewYork.osm.pbf in a clean checkout to rebuild docs/tiles. The source snapshot is the same BBBike extract as above. The two NYC borough polygons are from https://data.cityofnewyork.us/resource/gthc-hcne.json filtered to boroname Brooklyn and Manhattan. A feature is assigned to the borough containing the center of its bounding box. Cross-boundary roads may extend beyond it. Simple named park relations with one joined outer ring are included. Inner holes are omitted. The 868 tree records are a filtered subset near Fort Greene. Tree heights are estimates.

Each gzip file contains JSON rows with ID, kind, name, height in metres, longitude/latitude pairs and borough. The index records full feature bounds and counts. data/roofs.json contains local projected section outlines for 30 matched lots, derived from the Brooklyn map. No other game data is needed.
