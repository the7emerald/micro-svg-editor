# Original design and development notes

These notes were written during development and include intermediate decisions and outdated TODOs. See [README.md](README.md) for the current feature set, architecture overview, setup, and limitations.

## Project structure
- main.cpp: entry point of the application, sets up the main window and starts the event loop
- mainWindow.cpp: implementation of the MainWindow class, which is the main application window
- menuBar.cpp: implementation of the MenuBar class, which creates the menu bar with buttons and emits signals whenever a button is pressed
- toolBar.cpp: implementation of the ToolBar class, which creates the toolbar with buttons for shape editing and directly calls functions on drawing canavas when those buttons are pressed
- drawingArea.cpp: implementation of the DrawingArea class, which is the canvas where shapes are drawn and manipulated

## Routing of signals
- MenuBar shows buttons and emits signals when they are pressed
- the MainWondow coordinates signals between menubar and toolbar and drawing area
- All the file handling like open,save are done by mainWindow as its the main central class and shd handle the file and maintain the file path for the current drawing
- ToolBar however directly calls functions on the drawing area for shape editing as those are more direct interactions and dont need to be routed through the main window
- the drawing area emits signals when shapes are selected or deselected, and the main window can use these signals to update the state of the menu bar and tool bar accordingly (e.g., enabling or disabling certain buttons based on whether a shape is selected)
- the drawingArea doesnt directly call functions on menu and tool bar -- all are routed using signals via the mainWindow
- thus mainWindow acts as the main router for signals from menuBar and drawingArea but toolBar directly calls functions on drawingArea for shape editing
- thus the dependencies are as follows:
   - MainWindow -> ToolBar (mainWindow can call functions on toolBar to update its state based on signals from drawingArea)
   - MainWindow -> MenuBar (mainwindow refers to menubar for signals )
   - ToolBar -> DrawingArea (toolBar directly calls functions on drawingArea for shape editing)

- thus, this architecutre makes the mainWindow play the role of orchestrator and avoids circular dependecies
- the back communication from compoenents to mainWindow is done using Qt signals
   - DrawingArea -> MainWindow (signals emitted by drawingArea are handled by mainWindow to update menu and tool bar state)
   - MenuBar -> MainWindow (signals emitted by menuBar are handled by mainWindow)


## HelperFunctions
- toQColor: converts a string in the format of "black" or "#fffff" to a QColor object
- isNumber: checks if a string is a number
- generateRandomId: generates a unique hash code for an object
- removeEndline: removes endline characters from a string
- removeSpaces: removes spaces from a string

## ShapeEnums
- ShapeType: an enum class that defines the types of shapes supported (e.g., Circle, Rectangle, Path, etc.)
- Functions to map between string representations of shape types and the enum values, such as `stringToShapeType` and `shapeTypeToString`.

## Parser
- parseSVG: takes an SVG file path as input, reads the XML content, and creates objects of the supported shape types based on the tags and attributes in the SVG file.

## MainWindow
### MainWindow file
- Handles the main application window, including setting up the menu bar, tool bar, and drawing area. It also manages the routing of signals between these components
- updates the state of the menu and tool bar based on the selection of shapes in the drawing area.

### File Interactions
- **handles file operations** like opening and saving SVG files.
- uses a enum for denoting the current file state i.e. whether a new file is open, no file is open or a file with path is open
- maintains the current file path for the drawing and updates it when a new file is opened or saved

## MenuBar
- Creates the menu bar with buttons for file operations (e.g., New, Open, Save, Save As) and emits signals when these buttons are pressed. The MainWindow connects to these signals to perform the corresponding operations.

## ToolBar
- Creates the toolbar with buttons for shape editing (fill, stroke, font size) and for creating shapes
- opens color and number input dialogs for editing shape properties when the corresponding buttons are pressed
- directly calls functions on the drawing area to apply the changes to the selected shapes when the buttons are pressed
- no routing through the main window
### ToolBar File
- defines the UI layout and maps buttons to their corresponding functions for shape editing and creation
- provides functions to toggle the toolBar buttons based on the selection of shapes in the drawing area (e.g., enabling fill and stroke buttons when a shape is selected)
### toolbar button actions
- provides functions to open a number or string or color dialog box to take input
- defines the methods that are called when the toolbar buttons are pressed, which in turn call the corresponding functions on the drawing area to apply the changes to the selected shapes

## GraphicsObject
### owenerhsip of pointers
- GraphicsObject → owns Transform
- GraphicsObject → owns BoundingBox
- BoundingBox → references Transform (non-owning)
### Structure
- The base file intializes the uniqeu poitners and porvides general setters and getter functions
- the transform file provides functions related to transformations like move, scale, get global coordinates etc.
- the render file provides functions related to rendering the shape and its bounding box
- the serialization file provides functions to serialize the shape back to svg format for saving
- the parser file provides functions to parse the shape from svg format and initialize the shape objects accordingly
- the attribute parser file provides functions to parse the common attributes like fill, stroke, stroke-width etc. for all shapes and set them in the shape objects
- The transform file deals only with the custom Transform Struct i.e. all the functions in that file edit only the transfomr struct of the object
- the renderer functions are responsible for parsing that transform and applying them to the corresponiding coordinates of the shape for rendering and also update the bounding box and render it
- Thus, the Transform struct acts as a mode of communication between the transform and the renderer functions
- the transform functions just update the parsedTransforms -- the renderer when called updates the coordinates of the shape and calls the update on bounding box as now it needs to render and must have the correct values
- the transform functions dont affect the bounding box since the bounding box need not have the correct coordinates if it isnt being redered at the moment
- the bbox doesnt store any reference to the main shape and is always updated by the shape at render time so one might think that just have one bbox in the canvas and every shape resuses it but the current method helps to increase the scope of the objet when we move on to multiple selections at the same time, which wud need each shape having its own bbox

## Circle
- Circle class inherits from GraphicsObject and implements the specific attributes and methods for a circle shape, such as radius, center coordinates, and rendering logic.
- The Circle class also implements the parsing logic to initialize its attributes from the SVG file and the serialization logic to convert its attributes back to SVG format for saving.
- The Circle class also handles the application of transformations to its attributes for rendering and updating the bounding box accordingly.
- circle scale is little specail: it doesnt track delta x of mouse pos and scale accordingly as we need to maintina 1:1 ratio and a (1,0) move followed by (0,1) move should result in 1pixel increase by first and no increase by second move but if we track delta than we wud change by 1px in both moves and thus the acnhor point could not be tracked easily by mouse
- The circle class underMOuse is also special as it takes in the case when the fill is none and thus allow selection only by clicnking the stroke and not the interior

## Line
- Line class inherits from GraphicsObject and implements the specific attributes and methods for a line shape, such as start and end coordinates, and rendering logic.
- The Line class also implements the parsing logic to initialize its attributes from the SVG file and the serialization logic to convert its attributes back to SVG format for saving.
- The Line class also handles the application of transformations to its attributes for rendering and updating the bounding box accordingly.
- it uses geometry and the logic of distance from point to line segment to check if its under mouse for selection : allows some tolerance as set in the graphics object class for easier selection


## Path
- path is a versatile object and can be used to geerate any shape
- since it was not explciityl needed byy the assignment i implemented only the M, L, Q and Z commands for now but more can be added to make it more robust
- i added it so that any path tag can be read from the svg and rendered although there is no option to create a path object from the toolbar
- also the path relies on Qt for getting the bounding box and uses QTransform for scaling instead of manually editing the coordinates: i left is as of this as it wasnt required in assignmenet

## Polygon
- Polygon class inherits from GraphicsObject and implements the specific attributes and methods for a polygon shape, such as a list of points, and rendering logic.
- The Polygon class also implements the parsing logic to initialize its attributes from the SVG file and the serialization logic to convert its attributes back to SVG format for saving.
- The Polygon class also handles the application of transformations to its attributes for rendering and updating the bounding box accordingly.
- for polygon, I used raycat to detect mouse inside the poylgon
- thus, all functions work for any random poylgon like octagon, trapezium, any polygon
- although the create function allows only a regualar hexagon to be created as stated in the assignmenet
- the plygon uses min and max coords and thus doesnt take into account the stroke width while creating bbox

## Polyline
- Polyline class inherits from GraphicsObject and implements the specific attributes and methods for a polyline shape, such as a list of points, and rendering logic.
- The Polyline class also implements the parsing logic to initialize its attributes from the SVG file and the serialization logic to convert its attributes back to SVG format for saving.
- The Polyline class also handles the application of transformations to its attributes for rendering and updating the bounding box accordingly.
- the polyline doesnt support fill as it is just a line and not a closed shape -- if fill is passed in the svg it is ignored and if fill is applied from the toolbar it is also ignored
- although polyline can be rendered as a path allowing fill but the Qt fill doesnt match with the actual svg fill and thus wud be misleading
- as the poyline has only stroke and no fill, its importatn to take into account the stroke with and thus we use Qt's .boundingBox option to get the bounding box of the polyline

## Rect
- Rect class inherits from GraphicsObject and implements the specific attributes and methods for a rectangle shape, such as width, height, corner radius, and rendering logic.
- The Rect class also implements the parsing logic to initialize its attributes from the SVG file and the serialization logic to convert its attributes back to SVG format for saving.
- The Rect class also handles the application of transformations to its attributes for rendering and updating the bounding box accordingly.
- the rect class also handles the case of rounded rects by taking in the corner radius attribute and applying it during rendering and also during parsing and serialization
- uses pure maths to detect underMouse condition

## Text
- Text class inherits from GraphicsObject and implements the specific attributes and methods for a text shape, such as text content, font size, and rendering logic.
- The Text class also implements the parsing logic to initialize its attributes from the SVG file and the serialization logic to convert its attributes back to SVG format for saving.
- The Text class uses Qt boudning box function to get bbox else we need to deal with glyph and stuff if using pure maths
- uses a default font style
- text parsing allows the use of &gt; and &lt; for > and < just like svg does


## SVG
- inhertis fromg raphicsObject
- setup like this to allow canvas resize and move and all functionalities in future extensions of the project
- currently the svg object is not rendered as it is just a container for all the other objects and thus it doesnt have any specific attributes or rendering logic but it can be extended in the future to render the background or something like that if needed

## ShapeTransform
- a custom transform object that maintains the shapes current translate and scale
- can be easily extended for rtoation
- acts as medium of communication between transform adn redner functions
- it is kind of a transformation matrix between the local and global coordingates of a shape

## Clipboard
- maitnains a string with the xml of the copied object
- saves the clip as copy/cut/none 
- gives otpion to retrieve the clipboard content for pasting and also to clear the clipboard when needed

## AnchorPoint
- defines structs and enums for anchor points and handles
- provides struct to save the location of anchor point and the type of anchor point (e.g., top-left, top-right, bottom-left, bottom-right, etc.)
- has functions to map the anchor types to their anchor scales
- porvides constratint on anchor scale to be -1 1 0

## Bounding Box
- each shape has one
- the bounding box is updated at render time based on the current coordinates of the shape and its stroke width
- the bounding box is rendered as a rectangle around the shape when it is selected
- contains acnhor handles for scaling and resizing the shape
- the anchor handles are rendered as small circles at the corners and midpoints of the bounding box

## ME NAHI LIKH RAHA AB



## Google style guide
- Include headers in the following order: Related header, C system headers, C++ standard library headers, other libraries' headers, your project's headers. Separate each non-empty group with one blank line.


## What all done
### SUpported tags
- path : supports M, L, Q and Z commands (absolute) -- more can be added
- circle
- rect (rounded also)
- polygon 
- text
- polyline

## My area
- main.cpp - takes in path of svg file, reads its xml and calls the parser file
- parser.cpp pareses it elegantly (hehe) including edge cases and creates objeects of the said types.
- each type has deafult params if some params are absent in the xml (those params are also the deafult params that xml interprets if they are misisng in the tags)
- if the object has no id than i assign it a random unique hash code 

- path parsing-- remove whitepace se dikkat aa rhi thi as voh d attirbute ki value mess up kr rha tha
- so i edited the main parser to skip whitepsaces manually and thus now it doesnt mess up the strings

- text parsing: doesnt end with /> tags instead has <> and </> tags and this switch to getline with delimiter

- polyline doesnt support fill: if u pass in fill - ignored

- the stroke width also scales up with the scal transform --put setCosmetic to true
- stroke width now doesnt scale in Qt but it does in svg -- so added a attribute during deparsing "vector-effect="non-scaling-stroke" to prevent this

- added shortcut keys 
   - ctrl+o for open
   - ctrl+n for new
   - ctrl+w for close
   - ctrl+s for save
   - ctrl+shift+s for save as

- if new file is open : file="!new!"
- if no file is open : file=""
- else file has its path 

- using raycast algo to find bbox for poylgon : url [https://www.geeksforgeeks.org/cpp/point-in-polygon-in-cpp/#method-1-using-raycasting-algorithm]

## TODO
- add lower upper case checks
- path currently supports only M, L, Q and Z commands but there are more commands like C, S, H, V etc. that can be added to make it more robust
- add more attributes to the objects like fill, stroke, stroke-width etc. and parse them
- inkscape has mm for dimensions and some ratio mess -- see that
- path me no fill wala case handle
- rect me no fill wala case handle
- bounding box ke circles and stroke getting scaled up -- dont want it
- polygon and polyline me need to add bounding box, and all stuff
- trying to reduce dimesnions to zero causes some issues -- handle that
- clicking in empty space on drawing canvas(widthxheight) deseclts but clicking somewhere else doesnt
- text me font-size parsing does some errors -- QT me font size is in points but in svg it is in pixels -- even when i tried setPixelSize -- still some extra size in Qt -- fix that

- see QmenuBar and QToolbar vs QWidget
- use QTransform only for text
- for rest all just chnage the geomatry values using the conversion formula and eevything wud work gud
- give rounded rect radius edit feature
- heaxagon scaling -- currently only one anchor point tested


## My knowedge

- Qpainter : renderer hints: tells how to render like which modes like aliasing, antialiasing etc. to use
- antialiasing vs aliasing: Aliasing is a digital image artifact that causes jagged, pixelated edges ("jaggies") or moiré patterns, resulting from undersampling high-frequency details. Anti-aliasing is a collection of techniques used to minimize these, creating smoother, more realistic images by blending edge pixels with the background or by increasing rendering resolution


- use init method and not costuctor in graphics object as it wants to call a function of its child so the child needs to get constructed completely
- we cant use the child ovveriredn functions from isnide the ocnstutcor of the parent class as the child class is not yet fully constructed at that time and it can lead to undefined behavior. The virtual function mechanism relies on the vtable, which is set up during the construction of the object. If you call a virtual function from the constructor of a base class, it will not call the overridden version in the derived class because the derived class's constructor has not yet been executed, and its vtable has not been set up. This can lead to unexpected results or crashes if the base class's constructor calls a virtual function that is meant to be overridden in the derived class. Therefore, it's generally recommended to avoid calling virtual functions from constructors and instead use an initialization method that can be called after the object is fully constructed.

- when i retun back the uniqe ptr vector : ideally they cant be copied but returning them is kind of calling the `move` function and thus it moves the owenrhsip to the return vector i.e. to the drawing areas vector
