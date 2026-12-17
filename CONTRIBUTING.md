# Build a piece of Earth

Fork the repository, create a branch and make a pull request against main. Use Node 22 or newer.

```sh
npm ci --ignore-scripts
npm test
npm run mesh
npm run preview
```

Open brooklyn.obj in Blender with Y up and negative Z forward. Each building is an OSM way in metres. Roofs and walls have their own groups. The buildings have no floor, textures or interiors. Open preview.html to inspect the source neighborhoods. The browser map draws simplified footprints separately from the OBJ.

## Choose a task

* **Geometry**. Start with the T junction in mesh.test.mjs. Try two unequal neighbors on the same long edge, an L-shaped footprint or a nearly collinear corner. Keep outward wall normals and avoid duplicate faces.
* **Architecture**. Add support for a roof type with a small test fixture and a before and after image. Avoid changing every building to fix a single address.
* **Data**. Add a reviewed extract using OSM.md. Include source, license, bounds, coordinate units and stable IDs. Use only public data that permits redistribution.

## How the code connects

mesh.mjs projects the bundled Brooklyn footprints to local coordinates. data/roofs.json replaces single heights on 30 matched ways with individual sections. Each ring uses local east and south coordinates in metres without repeating the closing point. The origin is defined in project() in mesh.mjs. The sample contains map geometry derived from OpenStreetMap under ODbL 1.0.

roof-core.mjs contains the same triangulation and wall splitting code used to build Brooklyn for Super Earth. It expects simple non-overlapping sections with no holes. It returns indices into a compact numeric array. Keep each batch below 65,536 numeric entries, triangles and walls. mesh.mjs writes one building at a time into the OBJ file from the generated indices.

## Pull request checklist

Include the problem, the feature ID or test case, how you verified it, and what changed visually. Run the four commands above. Keep generated OBJ files and private data out of Git. The map is ODbL 1.0 and the code is MIT. Reviewers handle publishing the website separately.

Run `npm run verify` for the local tests, sample mesh, portable block validation and offline preview.
