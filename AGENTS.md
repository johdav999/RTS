# Thaw Line project instructions

- Use the `engine-skill` for WebEngine rendering, scene construction, desktop hosting, and controls. Link application code to `WebEngine::Desktop` and keep Thaw Line rules in this repository. Read the selected engine revision's `AGENTS.md` and `architecture.md` when work reaches engine interfaces or build boundaries.
- Use `imagegen` for original raster concepts, model references, and textures. Record the prompt and the asset's purpose alongside the selected image or its provenance record.
- Use `trellis-asset` for original static 3D props requested for Thaw Line. Keep the references and editable source together and validate the runtime GLB through the engine at RTS camera distance.
- Use `assetmanager` for existing model candidates. Review thumbnails, use the catalog's selection and delivery workflow, and keep source models with restricted distribution in `assets/local/` when working in the public repository.
- Follow the [asset workflow](docs/assets.md) for staging. The [game design](docs/design.md) describes the intended game and the current prototype boundary.
- Build the Windows Release target after code changes. Run the D3D12 smoke scenario for desktop or logistics changes. Record the actual runtime evidence separately from planned features.
