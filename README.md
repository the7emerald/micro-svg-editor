# Micro SVG Editor

A desktop SVG editor written in **C++17 and Qt 5 Widgets** for COP290 at IIT Delhi. The coursework focused on software design practices: separating UI responsibilities, modeling shapes with a shared interface, and managing editing state and object ownership.

The application includes a custom SVG parser and serializer, mouse-based shape editing, an internal clipboard, and undo/redo. Qt provides the desktop widgets and painting primitives.

## Implemented features

- Create circles, rectangles, rounded rectangles, lines, text, freehand polylines, and regular hexagons.
- Select and drag objects to move them; resize them with bounding-box handles.
- Edit fill, stroke color, and stroke width; change text content and font size; adjust rectangle corner radii.
- Open and save SVG files containing the supported elements, including imported polygons and a limited subset of paths.
- Cut, copy, paste, undo, and redo. The internal clipboard persists when switching drawings within the application.
- Use toolbar controls or keyboard shortcuts for file and editing operations.

## Build and run

Requirements:

- A C++17 compiler, such as GCC or Clang.
- CMake 3.16 or newer and a build tool such as Make.
- Qt **5** development libraries with the Widgets component.
- A graphical desktop session to use the editor.

On Debian or Ubuntu, install the build dependencies:

```bash
sudo apt update
sudo apt install build-essential cmake qtbase5-dev
```

Clone the repository and run the helper script:

```bash
git clone https://github.com/the7emerald/micro-svg-editor.git
cd micro-svg-editor
./run.sh
```

The script configures and builds the application in `build/`, then launches it. Alternatively, run the same steps manually:

```bash
cmake -S . -B build
cmake --build build --parallel 2
./build/MicroSVGEditor
```

If Qt is installed outside the usual system locations, pass its installation prefix to CMake with `-DCMAKE_PREFIX_PATH=/path/to/qt5`.

## Using the editor

1. Choose **New** to create a canvas, or **Open** to load an SVG. Sample drawings are in [`testSVGs/`](testSVGs/).
2. Choose a shape tool, then click and drag on the canvas to create it. For text, click to place it and use the text controls to edit it. Choose a tool again to create another shape.
3. Click an object to select it. Drag the object to move it, or drag its bounding-box handles to resize it.
4. Use the enabled property controls to edit the selection. Click empty canvas space or press **Esc** to deselect.
5. Use **Save** or **Save As** to write an SVG file. Use a lowercase `.svg` extension.

The application opens files through its file dialog; it does not load a filename passed on the command line.

| Action | Shortcut |
| --- | --- |
| New / Open / Close drawing | `Ctrl+N` / `Ctrl+O` / `Ctrl+W` |
| Save / Save As | `Ctrl+S` / `Ctrl+Shift+S` |
| Undo / Redo | `Ctrl+Z` / `Ctrl+Y` |
| Cut / Copy / Paste | `Ctrl+X` / `Ctrl+C` / `Ctrl+V` |
| Deselect | `Esc` |

## Design and organization

The source is already divided into UI, canvas interaction, shape, and editing-state components. Larger classes have implementation files split by responsibility.

| Component | Responsibility |
| --- | --- |
| `MainWindow` | Coordinates the UI through Qt signals and slots; owns file operations and current-file state. |
| `MenuBar` / `ToolBar` | Expose file and editing controls. Menu actions are routed through the main window; property tools call the drawing area. |
| `DrawingArea` | Owns the shape collection and handles painting, selection, creation, movement, and resizing. |
| `GraphicsObject` and shape subclasses | Share style, transform, and serialization behavior while implementing shape-specific geometry, painting, and hit testing. |
| `ShapeTransform`, `BoundingBox`, `AnchorPoint` | Represent translation and scaling, selection bounds, and resize handles. |
| `ChangesStack` / `ClipBoard` | Store before/after SVG snapshots for undo/redo and serialized objects for the internal clipboard. |
| `parser.cpp` and shape parsers | Read supported SVG tags and attributes into shape objects; serializers produce SVG output. |

Shape objects and their owned transform/bounding-box data use `std::unique_ptr`; UI widgets use Qt parent ownership. The project also uses geometric hit testing, including ray casting for polygons, and separates geometry updates from rendering.

```text
src/
  main.cpp       Application entry point
  hFiles/        Class declarations and shared types
  cppFiles/      Implementations, split by component and responsibility
testSVGs/        Sample SVG files for manual checks
CMakeLists.txt   Build configuration
run.sh           Build and launch helper
DESIGN_DRAFT.md  Original development notes
```

[`DESIGN_DRAFT.md`](DESIGN_DRAFT.md) preserves the original working notes, including intermediate decisions and old TODOs. This README describes the current implementation.

## Project status and limitations

This is a coursework implementation with the core editing workflow in place. It is a small editor for a subset of SVG, with the following boundaries:

- Supported elements are `circle`, `rect`, `line`, `text`, `polygon`, `polyline`, and limited `path` elements. The path parser handles absolute `M`, `L`, `Q`, and `Z` commands in the format used by the examples. Paths cannot be created from the toolbar, and path clipboard/recreation operations are unsupported.
- Translation and scaling are implemented; rotation and general SVG transform support are outside the implemented subset.
- The parser is purpose-built and assumes simple SVG input. Groups, inherited styling, gradients, images, and other unsupported SVG content are not preserved on save. Use copies when trying externally produced files.
- Polylines are stroke-only; fill is ignored. The polygon creation tool creates regular hexagons, although imported polygons can contain other point sets.
- Opening a file, creating a canvas, or using **Save As** resets undo/redo history. Ordinary **Save** currently retains it.
- There is no unsaved-changes confirmation before replacing or closing a drawing.
- The repository contains sample files for manual verification, but no automated test suite or CI configuration. A successful build alone does not verify all editing interactions.
