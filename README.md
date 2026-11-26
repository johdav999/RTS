# Thaw Line

Thaw Line is a 3D Windows strategy game set around the Arctic shipping lanes in a fictional 2048. The Northern Compact, Boreal Directorate, and Free Ports League compete for the ports and factories that keep the region supplied. Factories turn imported materials into export goods, and successful shipments fund military production. As sea ice breaks up, a shortcut for trucks becomes a shipping channel.

![Breakwater Fjord concept art. At blue hour a truck crosses ice between two Arctic industrial ports while an icebreaker waits in the channel.](docs/art/breakwater-fjord.png)

## First desktop scenario

Breakwater Fjord is a single-player logistics prototype rendered by WebEngine's native Direct3D 12 backend. The workshop and export terminal are already set up. Route machinery shipments to earn 700 credits in export revenue before the 72-second shipping window ends. Use early export proceeds to buy a barge once the channel opens. Cargo runs repeat automatically and a closing ice road sends trucks inland. Changing routes restarts the current shipment.

| Control | Action |
| --- | --- |
| **I** | Use the winter crossing while it is open |
| **L** | Use the slower inland road |
| **B** | Commission a barge for 180 credits or switch to your existing barge |
| **R** | Restart the scenario |
| **Esc** | Close the game |

Use the route buttons for the same dispatch commands. Base construction, factions, and combat are design goals for later builds. [Game design](docs/design.md)

## Build on Windows

Use Git, CMake 3.22 or later, Python 3.12 or later, and a Visual Studio installation with the x64 C++ desktop workload and Windows SDK. The first dependency setup needs network access. Run from a PowerShell prompt in the directory that will contain both checkouts.

```powershell
git clone https://github.com/johdav999/RTS.git
git clone https://github.com/johdav999/WebEngine.git
git -C WebEngine checkout --detach f3a8b96937fe15763678e24d79b12f3637a88b30
& .\WebEngine\scripts\setup-windows.ps1
Set-Location RTS
cmake -S . -B build/desktop -A x64 -DBUILD_TESTING=OFF
cmake --build build/desktop --config Release --target thaw_line
.\build\desktop\Release\thaw_line.exe
```

The engine is a separate checkout. Pass `-DWEBENGINE_ROOT=C:/path/to/WebEngine` at configure time if yours lives elsewhere. The Windows build stages the SDL runtime and the UI font beside the executable.

Run the scripted D3D12 smoke scenario on a Windows machine with a working D3D12 device. It checks the closure, automatic reroute, barge purchase, export target, and deadline. It saves frozen and open-channel frames.

```powershell
.\build\desktop\Release\thaw_line.exe --smoke build/smoke
```

## Asset production

The playable prototype uses simple 3D blockout meshes so it builds from source without external art downloads. ImageGen concept art establishes the visual direction. The asset workflow covers original props built with TRELLIS.2, local catalog sourcing with AssetManager, and GLB integration through WebEngine. [Asset workflow](docs/assets.md)
