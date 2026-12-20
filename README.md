# 3D Car Simulation

## Graduation Project Documentation

**Project:** Interactive 3D Car Simulation  
**Technology:** C++20, OpenGL 3.3 Core Profile, GLFW, GLAD, GLM, stb_image, and miniaudio  
**Target Platform:** Windows x64  
**Development Environment:** Visual Studio 2022 and MSVC

---

## 1. Abstract

This project is an interactive, real-time 3D car simulation developed with C++ and OpenGL. It demonstrates core computer graphics concepts, including mesh construction, vertex buffers, shader programming, texture generation, matrix transformations, camera systems, lighting, model rendering, user interaction, and audio integration.

The application provides a full-screen driving environment with an animated vehicle, a continuous road, roadside trees and billboards, collectible coins, a day/night system, two camera modes, a graphical heads-up display (HUD), and engine audio whose volume and pitch respond to vehicle speed.

---

## 2. Project Objectives

The project was designed to achieve the following objectives:

- Implement a real-time 3D environment using OpenGL.
- Apply vertex, index, model, view, and projection transformations.
- Construct geometric models procedurally using C++.
- Use shaders to implement ambient, diffuse, and specular lighting.
- Support keyboard and mouse interaction.
- Implement a follow-camera and a forward-facing camera.
- Demonstrate acceleration, braking, steering, friction, collision response, and wheel rotation.
- Generate textures, including checkerboard textures and road markings.
- Integrate external image and audio assets.
- Display an interactive graphical HUD.
- Organize the implementation into reusable modules.

---

## 2.1 Team Distribution

Responsibilities are divided by complete features rather than by whole files. Some features span multiple source files; each member is responsible for tracing the feature from its input or state update through rendering and the final on-screen result. Build setup, integration, and final testing are shared team responsibilities rather than being assigned as one member's easier substitute for a technical feature.

| Team Member | Complete Feature Area | Related Code | What the Member Owns |
|---|---|---|---|
| **Abdelrahman Mohamed Mahmoud Elsayed** | Application flow and camera system | `main.cpp` (initialization, frame loop, view/projection setup); camera state in `globals.h`; camera input callbacks in `car.cpp` | Trace application startup to the render loop; explain both camera modes, mouse orbit and zoom; demonstrate and test camera switching and camera controls |
| **Ammar Tarek Salama Mohamed** | Vehicle controls, movement, and collisions | `car.cpp`, `car.h`; vehicle state and constants in `globals.h` | Trace keyboard input into acceleration, braking, friction, steering, wheel animation, and collision response; demonstrate and test vehicle controls and road/tree boundaries |
| **Ammar Yasser Anwar Hamed** | OpenGL rendering pipeline and lighting | Shader and mesh/rendering code in `renderer.cpp`, `renderer.h`; `Mesh` in `globals.h`; `src/glad.c` | Explain the vertex/index data flow, VAO/VBO/EBO, procedural primitives, Model/View/Projection transforms, shader stages, and ambient/diffuse/specular lighting; demonstrate a rendered object and its lighting |
| **Ali Abdeltawab Abdelrahman Suleiman** | Environment and world rendering | `world.cpp`, `world.h`; environment draw calls in `main.cpp` | Trace how road surroundings are positioned and drawn; explain day/night lighting, sun/moon, trees, billboards, and road borders; demonstrate and test the environment features |
| **Ahmed Abdellatif Abdelaziz** | Gameplay feedback: collectibles, HUD, and engine audio | Coin/score code in `world.cpp`, `world.h`; HUD code in `renderer.cpp`, `renderer.h`; engine audio section in `main.cpp` | Trace a coin from initialization to collection, score update, and HUD display; explain speedometer values/colors and speed-responsive audio; demonstrate and test scoring, HUD, and audio behavior |

### Equal Responsibilities for Every Member

Each team member has the same preparation and presentation requirements:

- Study the complete feature assigned in the table, including code located in other modules where that feature crosses files.
- Prepare an approximately equal presentation segment of two minutes.
- Explain the feature's purpose, important state/data, and the flow from input/update to visible result.
- Demonstrate one normal-use case and one edge case.
- Prepare and run at least three focused test cases for the feature.
- Be ready to answer at least three questions about implementation choices and relevant graphics/programming concepts.

### Individual Study Checklist

#### Abdelrahman Mohamed Mahmoud Elsayed — Application Flow and Camera

- Explain initialization, callbacks, frame timing, and how the main loop coordinates updates and drawing.
- Trace camera state from mouse/keyboard input into view-matrix construction.
- Compare the external follow camera with the forward-facing camera.
- Demonstrate camera switching, orbit, zoom limits, and application exit.

#### Ammar Tarek Salama Mohamed — Vehicle Controls and Motion

- Trace movement input through `processKeys()` and `updateCar()`.
- Explain speed limits, reverse motion, friction, hand brake, steering, and wheel rotation.
- Explain the road-boundary and tree-collision responses.
- Demonstrate acceleration, turning, braking, and collision behavior.

#### Ammar Yasser Anwar Hamed — Rendering Pipeline and Lighting

- Explain vertex layout and the roles of VAO, VBO, and EBO.
- Trace a mesh from its CPU vertex/index arrays to an OpenGL draw call.
- Explain Model, View, and Projection transformations and the shader stages.
- Explain ambient, diffuse, and specular lighting and demonstrate their effect.

#### Ali Abdeltawab Abdelrahman Suleiman — Environment and World Rendering

- Explain how the environment is placed relative to the moving vehicle.
- Trace the day/night toggle into sky, sun/moon, and lighting changes.
- Explain how trees, billboards, and road borders are composed and drawn.
- Demonstrate day/night switching and inspect the roadside environment.

#### Ahmed Abdellatif Abdelaziz — Gameplay Feedback

- Trace coin initialization, proximity detection, scoring, and coin recycling.
- Explain how the score and speed values are represented in the HUD.
- Explain how the HUD uses orthographic projection and color feedback.
- Trace vehicle speed into engine volume and pitch changes.
- Demonstrate coin collection, score display, speedometer feedback, and engine audio.

### Shared Team Duties

- Every member must be able to build and run the complete project using `build.ps1` and `run.ps1`.
- Review the project configuration, assets, and dependencies together; build/release work is not a replacement for an implementation assignment.
- Each member reviews one test case from another member's feature and confirms integration before the final presentation.
- Before submission, the team runs the full application from a fresh clone and verifies all assigned demonstrations.

---

## 3. Key Features

### 3.1 Vehicle Simulation

- Forward and reverse motion
- Acceleration and natural friction
- Hand-brake control
- Speed-dependent steering
- Smooth steering-angle transitions
- Animated wheel rotation
- Simple front-wheel steering geometry
- Road and roadside collision boundaries
- Maximum vehicle speed enforcement

### 3.2 3D Environment

- Procedurally segmented road and ground
- Repeating ground and road textures
- Roadside curbs
- Procedural trees
- Image-textured billboards
- Dynamic repositioning of scene segments relative to the vehicle
- A third-person and forward-facing camera

### 3.3 Day and Night Modes

- Day mode with a blue sky and warm daylight
- Night mode with a dark sky and moon
- Automatically updated sky, light color, and light position
- Instant transition through the `T` key

### 3.4 Collectible Coins

- Twenty coins in the initial environment
- Horizontal-position cycling
- Rotation animation
- Distance-based collection detection
- A numerical score counter
- Automatic recycling of collected or passed coins

### 3.5 Graphical HUD

- Circular speedometer
- Speed displayed in km/h
- Green, yellow, and red speed indications
- Active vehicle speed needle
- Coin-score display
- Camera-mode indicators

### 3.6 Engine Audio

- WAV audio playback using miniaudio
- Continuous looping playback
- Smooth volume changes according to vehicle speed
- Dynamic pitch variation according to vehicle speed

---

## 4. System Requirements

### Software Requirements

| Requirement | Version or Description |
|---|---|
| Operating System | Windows 10 or Windows 11 |
| Architecture | 64-bit (x64) |
| IDE | Visual Studio 2022 |
| Language | C++20 |
| Graphics API | OpenGL 3.3 Core Profile |
| Build Tool | MSBuild or Visual Studio |
| Windows SDK | A compatible Windows 10 or 11 SDK |

### Development Workload

Install the following Visual Studio workload:

```text
Desktop development with C++
├── MSVC C++ build tools
├── C++ core features
└── Windows 10 or 11 SDK
```

---

## 5. Dependencies

The project uses libraries included inside the repository.

| Library | Location | Purpose |
|---|---|---|
| GLFW | `Project1/include/GLFW`, `Project1/lib` | Window creation, input handling, and OpenGL context management |
| GLAD | `Project1/include/glad`, `Project1/src/glad.c` | Loading OpenGL function pointers |
| GLM | `Project1/include/glm` | Vectors, matrices, transformations, projections, and viewing |
| stb_image | `Project1/include/stb_image.h` | Loading the billboard image |
| miniaudio | `Project1/include/miniaudio.h` | Loading and playing engine audio |
| OpenGL32 | Windows system library | Native OpenGL support |

---

## 6. Project Structure

```text
Project1/
├── Project1.slnx
├── README.md
└── Project1/
    ├── main.cpp
    ├── globals.h
    ├── car.cpp
    ├── car.h
    ├── renderer.cpp
    ├── renderer.h
    ├── world.cpp
    ├── world.h
    ├── src/
    │   └── glad.c
    ├── include/
    │   ├── glad/
    │   ├── GLFW/
    │   ├── glm/
    │   ├── KHR/
    │   ├── miniaudio.h
    │   └── stb_image.h
    ├── lib/
    │   ├── glfw3.lib
    │   └── glfw3dll.lib
    ├── Car Sound.wav
    ├── image_1.jpg
    └── Project1.vcxproj
```

### Core Modules

| Module | Responsibility |
|---|---|
| `main.cpp` | Application initialization, main loop, scene orchestration, and cleanup |
| `globals.h` | Shared constants, global variables, and the `Mesh` structure |
| `car.cpp/.h` | Keyboard and mouse callbacks, vehicle update logic, and vehicle rendering |
| `renderer.cpp/.h` | Shaders, geometric mesh construction, textures, and HUD rendering |
| `world.cpp/.h` | Day/night lighting, sky objects, trees, billboards, curbs, and coins |
| `src/glad.c` | GLAD implementation |

---

## 7. Building the Project

For a one-click setup, clone the repository and run:

```powershell
Set-Location "<repository-folder>"
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Configuration Debug -Platform x64
powershell -ExecutionPolicy Bypass -File .\run.ps1 -Configuration Debug
```

`build.ps1` automatically searches for Visual Studio or Visual Studio Build Tools and invokes MSBuild.

### Method 1: Visual Studio

1. Open `Project1.slnx`.
2. In the Visual Studio toolbar, select:
   - Configuration: `Debug` or `Release`
   - Platform: `x64`
3. Select **Build > Build Solution**.
4. Press `F5` to run with debugging or `Ctrl+F5` to run without debugging.

### Method 2: MSBuild

Open **Developer PowerShell for VS 2022** and execute:

```powershell
Set-Location "D:\0_College_Materials\4_Year & 1_Term\Computer Graphics\pro\Project1"

$msbuild = "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"

& $msbuild "Project1.slnx" /p:Configuration=Debug /p:Platform=x64 /m
```

To build a Release configuration:

```powershell
& $msbuild "Project1.slnx" /p:Configuration=Release /p:Platform=x64 /m
```

The exact MSBuild path depends on the Visual Studio installation location.

### Project Include and Library Settings

The project should use paths relative to the project directory:

```text
Additional Include Directories:
$(ProjectDir)include

Additional Library Directories:
$(ProjectDir)lib
```

The linker dependencies are:

```text
glfw3.lib
opengl32.lib
```

Older absolute paths or an incompatible platform toolset should be replaced or retargeted to the currently installed Visual Studio toolset.

---

## 8. Running the Project

After a successful build, run the generated executable from the project directory:

```powershell
Set-Location "D:\0_College_Materials\4_Year & 1_Term\Computer Graphics\pro\Project1\Project1"
& "..\x64\Debug\Project1.exe"
```

For the Release build:

```powershell
Set-Location "D:\0_College_Materials\4_Year & 1_Term\Computer Graphics\pro\Project1\Project1"
& "..\x64\Release\Project1.exe"
```

The asset working directory is located in `Project1`, where:

- `Car Sound.wav` contains the engine audio.
- `image_1.jpg` contains the billboard texture.

The application includes asset-directory discovery in `main.cpp` so that the project can locate these files from different executable working directories.

---

## 9. User Controls

| Input | Function |
|---|---|
| `W` or `Up Arrow` | Accelerate forward |
| `S` or `Down Arrow` | Brake or reverse |
| `A` or `Left Arrow` | Turn left |
| `D` or `Right Arrow` | Turn right |
| `Space` | Hand brake |
| `C` | Switch between camera modes |
| `T` | Toggle day and night |
| Left mouse button + mouse movement | Rotate the external camera |
| Mouse wheel | Change camera distance |
| `Esc` | Exit the application |

---

## 10. Rendering Architecture

### 10.1 OpenGL Initialization

The application:

1. Initializes GLFW.
2. Requests an OpenGL 3.3 Core Profile context.
3. Enables 4-sample multisampling.
4. Creates a full-screen window on the primary monitor.
5. Loads OpenGL functions through GLAD.
6. Enables depth testing.

### 10.2 Mesh Representation

The project represents a rendered mesh with a VAO, VBO, EBO, and element count:

```cpp
struct Mesh {
    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;
    unsigned int count;
};
```

Each vertex contains eight floating-point values:

```text
Position       3 components
Normal         3 components
Texture UV     2 components
```

### 10.3 Procedural Geometry

The renderer module constructs:

- Boxes
- Cylinders
- Spheres
- Ground segments
- Road segments

Models are generated as CPU-side vertex and index arrays and copied to GPU buffers.

### 10.4 Shader Pipeline

The shader program receives:

| Uniform | Purpose |
|---|---|
| `model` | Converts object coordinates to world coordinates |
| `view` | Converts world coordinates to camera coordinates |
| `projection` | Applies perspective or orthographic projection |
| `lightPos` | Determines the light direction |
| `viewPos` | Determines the viewer position for specular highlights |
| `lightColor` | Controls ambient and direct lighting color |
| `objectColor` | Provides a solid material color |
| `useTexture` | Switches between solid color and texture rendering |
| `tex` | Samples the active 2D texture |
| `isHUD` | Disables 3D lighting calculations for HUD elements |

The Fragment Shader combines:

- Ambient lighting
- Diffuse lighting
- Specular highlights
- Surface texture or solid color

### 10.5 Camera System

The external camera is calculated from the vehicle position and orientation:

```text
Camera position = vehicle position
                + rotated offset
                + camera height
```

The forward camera places the viewpoint ahead of the vehicle and points toward the vehicle.

Perspective projection is used for the 3D scene:

```text
Field of View: 60 degrees
Near Plane:    0.1
Far Plane:     600
Aspect Ratio:  1280 / 720
```

Orthographic projection is used for the HUD.

---

## 11. Vehicle Physics

The vehicle update uses frame-time values to keep motion approximately independent of frame rate.

### Acceleration

The forward speed increases while `W` or `Up Arrow` is pressed.

```cpp
carSpeed += CAR_ACCEL * dt;
```

### Braking and Reverse

The backward control reduces vehicle speed and permits reverse motion.

```cpp
carSpeed -= CAR_BRAKE_F * dt;
```

### Friction

When no acceleration or braking key is active, friction gradually reduces forward or reverse motion.

### Hand Brake

The Space key applies an additional speed reduction.

### Steering

Steering is proportional to vehicle speed:

```text
turnFactor = carSpeed / MAX_SPEED
```

The vehicle remains difficult to turn at low speed and turns progressively faster at higher speed.

### Road Collision

Two forms of collision response are implemented:

- The vehicle is constrained to the road width.
- A collision with a tree creates a small displacement and reverses speed partially.

---

## 12. World Construction

### Road and Ground

The ground and road are divided into repeatable segments. Segment positions are calculated around the vehicle location, creating the appearance of continuous movement through an extensive environment.

### Trees

Trees are generated on both sides of the road using:

- A textured box for the trunk
- Three scaled boxes for foliage
- Position recalculation based on the vehicle

### Billboards

Billboards contain:

- Two vertical supports
- A dark frame
- An image-textured panel

The billboard texture is loaded from `image_1.jpg`. If loading fails, the application uses a generated fallback texture.

### Coins

The `Coin` structure stores:

```cpp
struct Coin {
    glm::vec3 pos;
    bool collected;
    float rot;
};
```

Each coin rotates continuously and is marked as collected when it is close to the vehicle. Collected coins increase the score and are later recycled.

---

## 13. Application Execution Flow

The main execution sequence is:

```text
Start Application
→ Locate Asset Directory
→ Initialize GLFW
→ Create Full-Screen Window
→ Load OpenGL with GLAD
→ Initialize Engine Audio
→ Compile and Link Shaders
→ Create Meshes
→ Generate Textures
→ Load Billboard Image
→ Initialize Coins
→ Enter Render Loop
→ Process Input
→ Update Vehicle
→ Update Camera
→ Update Coins
→ Update Engine Audio
→ Render World
→ Render Vehicle
→ Render HUD
→ Swap Buffers
→ Cleanup and Exit
```

---

## 14. Module Reference

### `main.cpp`

| Function or section | Responsibility |
|---|---|
| `setAssetWorkingDirectory()` | Locates the asset directory |
| `main()` | Initializes and starts the application |
| Main render loop | Updates and renders each frame |
| Cleanup section | Releases audio and mesh resources |

### `car.cpp`

| Function | Responsibility |
|---|---|
| `framebuffer_size_callback()` | Updates the OpenGL viewport |
| `key_callback()` | Handles Esc, camera, and day/night keys |
| `processKeys()` | Reads continuous movement keys |
| `mouse_button_callback()` | Starts or stops mouse camera control |
| `cursor_pos_callback()` | Updates camera yaw |
| `scroll_callback()` | Changes camera distance |
| `drawCar()` | Renders the complete vehicle |
| `updateCar()` | Updates movement, steering, rotation, and collisions |

### `renderer.cpp`

| Function | Responsibility |
|---|---|
| `compileShader()` | Compiles a shader and reports errors |
| `makeProgram()` | Creates and links the shader program |
| `buildBox()` | Builds a box mesh |
| `buildCylinder()` | Builds a cylinder mesh |
| `buildSphere()` | Builds a sphere mesh |
| `buildGround()` | Builds a ground mesh |
| `buildRoad()` | Builds a road mesh |
| `makeColorTex()` | Generates a solid texture |
| `makeCheckerTex()` | Generates a checkerboard texture |
| `makeRoadTex()` | Generates a road texture |
| `loadTexture()` | Loads an image using stb_image |
| `setModel/setColor/setTex()` | Updates rendering uniforms |
| `drawDigit()` | Constructs a seven-segment-style digit |
| `drawHUD()` | Draws speed and score information |

### `world.cpp`

| Function | Responsibility |
|---|---|
| `getDayNightColors()` | Provides environment lighting colors |
| `drawSkyAndSun()` | Draws the sun or moon |
| `drawTree()` | Draws a complete tree |
| `drawBillboards()` | Draws textured billboards |
| `drawRoadBorders()` | Draws road curbs |
| `initCoins()` | Initializes collectible coins |
| `updateCoins()` | Updates rotation and collection |
| `drawCoins()` | Renders coins |

---

## 15. Asset Requirements

The following assets must remain beside the source project:

| File | Purpose |
|---|---|
| `Car Sound.wav` | Engine sound |
| `image_1.jpg` | Billboard image |

The application prints loading messages to the console. Missing image data produces a generated fallback texture.

---

## 16. Testing and Verification

### Build Verification

The project should be verified in the following configurations:

| Configuration | Platform | Purpose |
|---|---|---|
| Debug | x64 | Development and debugging |
| Release | x64 | Final demonstration build |

### Functional Test Cases

| Test | Expected Result |
|---|---|
| Run the executable | A full-screen OpenGL window appears |
| Press `W` | The vehicle accelerates |
| Press `S` | The vehicle brakes or reverses |
| Press `A`/`D` | The vehicle turns according to speed |
| Press `Space` | The vehicle slows faster |
| Press `C` | The camera changes mode |
| Press `T` | The scene changes between day and night |
| Move close to a coin | The score increases |
| Exit the road | The road-side boundary is enforced |
| Use the mouse wheel | Camera distance changes |
| Press `Esc` | The application closes safely |

### Compatibility Test

Before submission, verify:

- The project builds on a clean Visual Studio installation.
- All include and library paths are relative to `Project1`.
- No old machine-specific paths remain.
- The Debug and Release executables run successfully.
- All assets are included.
- The camera and HUD remain visible on the demonstration display.

---

## 17. Known Limitations

- The vehicle uses simplified kinematic movement rather than a physics engine.
- No tire-road friction model or suspension system is implemented.
- Collision is limited to road boundaries and nearby trees.
- Coins use a simple circular distance threshold.
- Day/night transitions are immediate.
- The project has no menu or level-selection interface.
- The sun and moon are represented as simple textured spheres.
- The road is procedural and does not contain a physics-based terrain model.

These limitations are appropriate for a focused Computer Graphics project and allow the implementation to remain understandable, modular, and maintainable.

---

## 18. Future Enhancements

The project may be extended with:

- A real-time physics engine
- PBR materials and environment maps
- Smooth day/night interpolation
- Shadows and multiple lights
- Sky gradients and atmospheric effects
- Traffic and AI-controlled vehicles
- Particle effects for wheels and braking
- A start menu and pause menu
- Saveable scores and best-time records
- A dedicated 2D GUI library
- Collision detection using oriented bounding boxes or convex shapes
- Unrealistic or realistic vehicle handling modes
- Multiplayer or replay support

---

## 19. Troubleshooting

### Platform Toolset Not Found

If Visual Studio reports an unsupported toolset such as `v145`, retarget the project to the installed toolset, generally `v143` for Visual Studio 2022.

### Missing Include Files

Verify:

```text
$(ProjectDir)include
```

is configured as an additional include directory.

### Missing Library or External Symbol

Verify:

```text
$(ProjectDir)lib
```

is configured as an additional library directory and that the project links:

```text
glfw3.lib
opengl32.lib
```

### Missing Visual C++ Runtime

If an executable reports missing MSVC DLL files, install the matching Visual C++ Redistributable:

```powershell
winget install --exact --id Microsoft.VCRedist.2015+.x64 --source winget
```

### Black Screen

Confirm that:

- The graphics driver supports OpenGL 3.3.
- The full-screen window has acquired focus.
- GLAD has loaded successfully.
- The executable was built for x64.

---

## 20. Conclusion

This project demonstrates the practical integration of modern C++ and OpenGL to create an interactive 3D simulation. It combines geometric modeling, shaders, matrices, camera systems, textures, input handling, simple physics, collision response, environmental states, game-style scoring, and audio feedback.

The modular structure separates rendering, vehicle behavior, and world objects. This organization supports maintenance, debugging, extension, and clear presentation as a graduation project.
