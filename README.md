# Micro SVG Editor

## How to run the project
### Using Shell Script
1. Make the run script executable:
   ```bash
   chmod +x run.sh
   ```
2. Run the project:
   ```bash
   ./run.sh
   ```
### Directly using Cmake Commands
1. Create a build directory and navigate into it:
   ```bash
   mkdir build
   cd build
   ```
2. Run CMake to configure the project:
   ```bash
   cmake ..
   ```
3. Build the project:
   ```bash
   cmake --build .
   ```
4. Run the project:
   ```bash
   ./MicroSVGEditor
   ```

### Using CMake - Method 2
1. Run CMake to configure and build the project in one step:
   ```bash
   cmake -S . -B build && cmake --build build
   ```
2. Run the project:
   ```bash
   ./build/MicroSVGEditor
   ```
## Using the editor
- First create a new canvas or open an file to be able to use the editor
- Use anchor points for resize
- Click an object and drag to move
- Click an object and click a edit button to edit its properties
- Open/Close/Save files with the buttons provided
- Undo/Redo/Copy/Paste with the buttons provided
- Shortcuts are also provided
   - Ctrl+Z for undo
   - Ctrl+Y for redo
   - Ctrl+X for cut
   - Ctrl+C for copy
   - Ctrl+V for paste
   - Ctrl+S for save
   - Ctrl+Shift+S for save as
   - Ctrl+O for open
   - Ctrl+N for new file
   - Ctrl+W for close file

## What is permitted in the editor
- All the said tags can be created, move, resize, color edited and rendered
   - Circle
   - Rectangle
   - Rounded Rectangle
   - Line
   - Text
   - FreeHand
   - Hexagon
- Path tags can be rendered if a file is opened which already contains one or more path tags
- although path tags dont support copy paste, they can only support basic movement, resize, and color editing
- saving the file leads to reset of the undo/redo stack, so you cannot undo/redo to things once the file is saved
- alhtough clipboard remembers accross files
