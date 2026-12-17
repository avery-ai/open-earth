export function classify(t) {
  if (t.building && t.building !== 'no') return 'building';
  if (t.leisure === 'park') return 'park';
  if (t.area === 'yes' || t.tunnel === 'yes') return;
  if (/^(footway|path|steps|cycleway|pedestrian|bridleway)$/.test(t.highway)) return 'path';
  if (/^(residential|living_street|service|unclassified|road|((motorway|trunk|primary|secondary|tertiary)(_link)?))$/.test(t.highway)) return 'road';
}

export function meters(t) {
  const match = t.height?.trim().match(/^([0-9.]+)\s*(m|ft|feet|')?$/i);
  const h = Number(match?.[1]) * (match?.[2] && !/^m$/i.test(match[2]) ? 0.3048 : 1);
  if (h > 0) return +h.toFixed(2);
  const levels = Number(t['building:levels']);
  return Number.isFinite(levels) && levels > 0 ? levels * 3 : 9;
}

