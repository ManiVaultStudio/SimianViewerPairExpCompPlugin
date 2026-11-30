# SimianViewerPairExpCompPlugin

A ManiVault view plugin for the pairwise expression-comparison panel in Cytosplore Simian Viewer. It is a chart and interaction component in the larger Simian workflow, where species and differential-expression datasets are coordinated with other views.

## How it fits

The view embeds a web chart and bridges chart interaction with C++ through Qt WebChannel. Its options accept two point datasets identified as differential-expression statistics, plus gene/species and selection context. The view consumes those inputs to present the pairwise comparison; dataset analysis and cross-view orchestration belong to the surrounding Simian and differential-expression plugins.

## Follow the implementation

- [`src/SimianViewerPairExpCompPlugin.cpp`](src/SimianViewerPairExpCompPlugin.cpp): plugin lifecycle and action wiring.
- [`src/SimianViewerPairExpCompOptionsAction.cpp`](src/SimianViewerPairExpCompOptionsAction.cpp): dataset filters and comparison options.
- [`src/SimianViewerPairExpCompWidget.cpp`](src/SimianViewerPairExpCompWidget.cpp): web-view bridge and chart messages.
- [`src/SimianViewerPairExpCompPlugin.json`](src/SimianViewerPairExpCompPlugin.json): plugin metadata.

## Build

Build with CMake 3.22+ in a ManiVault development environment with Qt 6 Widgets and WebEngineWidgets, plus ManiVault Core, PointData, and ClusterData. The target requests C++20.

```powershell
cmake -S . -B build -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault"
cmake --build build --config Release
```

For the complete workflow and linked views, see [`SimianViewerPlugin`](../SimianViewerPlugin/README.md).
