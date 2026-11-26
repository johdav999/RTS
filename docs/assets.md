# Asset workflow

Use the installed `engine-skill`, `imagegen`, `trellis-asset`, and `assetmanager` skills as described in [AGENTS.md](../AGENTS.md).

## Art direction

Use large industrial silhouettes and distinguish traversable ice, snow-covered land, and dark open water at game zoom. Use warm practical lights around loading and production areas. Keep cargo and vehicle shapes readable in motion. [Breakwater Fjord concept](art/breakwater-fjord.png)

The concept was made with built-in ImageGen as repository artwork. [Generation prompt](art/breakwater-fjord-prompt.md)

## Original models

The first production prop brief is a shore crane with an amber lattice boom, rectangular base, and offset hook silhouette. Generate a clean three-quarter hero and consistent front, right, rear, and top reference views with ImageGen. Use the hero for TRELLIS.2 reconstruction at 1024 with a 4096 atlas. Keep raw output and provenance in an asset work directory. Author the PBR set with ImageGen, refine in Blender, and reimport the finished GLB. Verify the pivot, scale, texture sizes, and material bindings. Check the result close up and from the game camera. Keep editable sources and review files in `assets/work/` during production.

On a workstation with TRELLIS installed, verify that the 1024 cascade is available before starting a model. From the WebEngine checkout, run the following command using your local TRELLIS paths.

```powershell
python tools/trellis/trellis.py --jobs-root H:/TrellisLocal/jobs doctor --config H:/TrellisLocal/setup.json --resolution 1024
```

## Catalog models

Search AssetManager for port infrastructure and yard props. Use the thumbnail to confirm the visible silhouette and details, then inspect eligibility and dependencies for the chosen asset. The reviewed `KB3D_MIL_ShippingContainer_A_grp` candidate shows an olive-green corrugated container and is eligible for GLB export. It is a candidate for the export yard. Keep the catalog ID, source, applicable license, and any conversions in local asset records. Export selected models through AssetManager and store private working copies under `assets/local/`.

## WebEngine integration

Prepare runtime GLBs at the appropriate scale and level of detail. Use WebEngine's mesh and material import path, and verify placement, shadows, and overhead readability in the Windows build. Commit assets in the public project when their distribution terms allow publishing the source files. Keep runtime asset staging explicit so a new clone can reproduce the desktop prototype.
