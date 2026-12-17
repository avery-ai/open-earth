// SPDX-License-Identifier: MIT
// Extract complete OSM ways within a bounding box from a node-sorted PBF.
import parse from 'osm-pbf-parser';
import { createReadStream } from 'node:fs';
import { mkdir, writeFile } from 'node:fs/promises';
import { pipeline } from 'node:stream/promises';

const [input, directory = 'data', ...bounds] = process.argv.slice(2);
if (!input || (bounds.length && bounds.length !== 4)) {
  throw new Error('Usage: node osm.mjs file.osm.pbf [directory [west south east north]]');
}
const [west, south, east, north] = bounds.length
  ? bounds.map(value => value.trim() ? Number(value) : NaN)
  : [-73.984, 40.685, -73.967, 40.698];
if (!(west >= -180 && west < east && east <= 180 && south >= -90 && south < north && north <= 90)) {
  throw new Error('Invalid WGS84 bounding box');
}
const points = new Map();
const features = [];
const counts = { road: 0, path: 0, park: 0, building: 0 };
const inside = ([x, y], pad = 0) =>
  x >= west - pad && x <= east + pad && y >= south - pad && y <= north + pad;

function classify(t) {
  if (t.building && t.building !== 'no') return 'building';
  if (t.leisure === 'park') return 'park';
  if (t.area === 'yes' || t.tunnel === 'yes') return;
  if (/^(footway|path|steps|cycleway|pedestrian|bridleway)$/.test(t.highway)) return 'path';
  if (/^(residential|living_street|service|unclassified|road|((motorway|trunk|primary|secondary|tertiary)(_link)?))$/.test(t.highway)) return 'road';
}

function meters(t) {
  const match = t.height?.trim().match(/^([0-9.]+)\s*(m|ft|feet|')?$/i);
  const h = Number(match?.[1]) * (match?.[2] && !/^m$/i.test(match[2]) ? 0.3048 : 1);
  if (h > 0) return +h.toFixed(2);
  const levels = Number(t['building:levels']);
  return Number.isFinite(levels) && levels > 0 ? levels * 3 : 9;
}

function collect(item) {
  if (item.type === 'node') {
    const xy = [item.lon, item.lat];
    if (inside(xy, 0.005)) points.set(item.id, xy.map(n => +n.toFixed(7)));
    return;
  }
  if (item.type !== 'way') return;
  const { refs, tags, id } = item;
  const kind = classify(tags);
  if (!kind || refs.length < 2 || !refs.some(n => points.has(n))) return;
  const polygon = kind === 'building' || kind === 'park';
  if (polygon && (refs.length < 4 || refs[0] !== refs.at(-1))) return;
  const line = refs.map(n => points.get(n));
  if (!line.every(Boolean) || !line.some(p => inside(p))) return;
  if (polygon) {
    const area = line.slice(1).reduce((a, [x, y], i) =>
      a + (line[i][0] - x) * (line[i][1] + y - 2 * line[0][1]), 0);
    if (!area) return;
    if (area < 0) line.reverse();
  }
  features.push({
    type: 'Feature', id: 'way/' + id,
    properties: { kind, height: kind === 'building' ? meters(tags) : 0, name: tags.name || '' },
    geometry: polygon ? { type: 'Polygon', coordinates: [line] } : { type: 'LineString', coordinates: line }
  });
  counts[kind]++;
}

await pipeline(createReadStream(input), parse(), async function (batches) {
  for await (const batch of batches) for (const item of batch) collect(item);
});
if (!features.length) throw new Error('No matching ways within these bounds');
if (!bounds.length && (!features.some(f => f.properties.kind === 'park' && f.properties.name === 'Fort Greene Park')
    || Object.values(counts).includes(0))) throw new Error('Incomplete Fort Greene extract');
await mkdir(directory, { recursive: true });
await writeFile(directory + '/osm.geojson', JSON.stringify({
  type: 'FeatureCollection', attribution: '© OpenStreetMap contributors, ODbL 1.0', features
}) + '\n');
console.info(counts);
