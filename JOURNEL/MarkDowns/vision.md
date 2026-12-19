ROS2 Assembly Studio
Purpose: Create robots visually and export .xacro files.

Architecture:

main ├─ Scene ├─ Camera ├─ Renderer └─ Shader

 -Milestone: Render 3D grid and XYZ axes. -- milestone completed on 12/14/26 ~12AM
 -milestone: Oribtal Camera-- completed 12/14/26~11pm
-milestone: Foundation completed 12/16/26 (GUI's featuring settings/menu/menu-properties/import/export-files.)
-Next Milestone: Parts implentation


_______________------future directories
JellyFish/
├── Future/
│   ├── roadmap.md
│   ├── architecture.md -- well devloped
│   ├── journal.md --done
│   └── known_issues.md --none at the mommet, everything compiles and 0 bugs as of 12/14/26
│   └──  UI.mdfinish testing and implenting the basic foundation of the UI, and editorial values are later to come.
│   
│  CURRENT OBJECTIVE:
JellyFish/
│
├── include/
│   ├── core/
│   │   ├── Model.h -implented 
│   │   └── Scene.h
│   │
│   └── parts/
│       ├── Part.h  -implented  wokring on the .cpp(Now)
│       ├── BoxPart.h -implented  -implented  wokring on the .cpp(Now)
│       ├── CylinderPart.h   -implented  (later)
│       ├── SpherePart.h   -implented   (later)
│       ├── WheelPart.h   -implented    (later)
│       ├── Face.h       -implented     (later)
│       └── Joint.h     -implented      (later)
│
└── src/
    ├── core/
    └── parts/ now implementing 
    
future rendering classes {Mesh, Material, Texture, RenderPass}






Quick paste:
 recompile and debug: cmake --build . --config Debug
 Running an exe: dir -Recurse *.exe
 Executable--  .\Debug\JellyFish.exe or .\x64\Debug\JellyFish.exe
 Reconfiger-- cmake . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake