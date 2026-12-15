ROS2 Assembly Studio
Purpose: Create robots visually and export .xacro files.

Architecture:

main ├─ Scene ├─ Camera ├─ Renderer └─ Shader

 Milestone: Render 3D grid and XYZ axes. -- milestone completed on 12/14/26 ~12AM
 milestone: Oribtal Camera-- completed 12/14/26~11pm
 next milestone: GUI's featuring settings/menu/menu-properties/import/export-files.
Future:  Robot parts Xacro exporter


_______________------future directories
JellyFish/
├── Future/
│   ├── roadmap.md
│   ├── architecture.md -- well devloped
│   ├── journal.md
│   └── known_issues.md --none at the mommet, everything compiles and 0 bugs as of 12/14/26


Quick paste: for newer people 
 recompile and debug: cmake --build . --config Debug
 Running an exe: dir -Recurse *.exe
 Executable--  .\Debug\JellyFish.exe or .\x64\Debug\JellyFish.exe
 Reconfiger-- cmake . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake