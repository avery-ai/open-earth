// Input is a JSON array from NYC Parks Forestry Tree Points, dataset hn5i-inap.
import {readFileSync, writeFileSync} from 'node:fs'
const trees = JSON.parse(readFileSync(process.argv[2]))
const features = trees.filter(t => t.location && t.tpstructure === 'Full' && t.tpcondition !== 'Dead' && +t.dbh > 0 && +t.dbh <= 90)
  .map(t => ({
    type:'Feature', id:'nyc-tree/'+t.objectid, geometry:t.location,
    properties:{kind:'tree',name:t.genusspecies || 'Tree', diameterInches:+t.dbh,
      height:Math.round(Math.min(23,3+2.85*Math.sqrt(+t.dbh))*10)/10, estimatedHeight:true}
  }))
writeFileSync('data/trees.geojson', JSON.stringify({type:'FeatureCollection',features}))
console.log(features.length+' trees')
