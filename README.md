## **Project**
This is an almost abandoned game engine! Ive kinda got stuck at the physics engine part where ur supposed to store vertices of terrain in a bounding volume hierarchy data structure (on cpu!) to eventually support convex against triangle collisions! But ive decided to focus more on my studies and social life, its quite lonely to work on this lmao. I have spent a lot of time on this though! The main libraries used are glfw for windowing, imgui for barebones editor, glm for math, vma for easier vulkan memory management, vkbootstrap for a 10 % easier vulkan API boilerplate, assimp for 3d model loading, nlohmann_json for testing serde and finally cr.h for hot reloading DLLs! Im building my own 3d physics engine, even custom GJK and EPA algorithms, gjk was only from articles! not epa though that was partially articles and ai assisted! Ive tried to abstain from using AI due to feeling loss of control on project and less fun overall, but i cant deny its effect on getting me this far, gemini/claude was quite useful many times.

vulkan sdk is required to run this project, all else is packed into it. Also this has only been tested on Windows! Main controls as of now, is for moving z,x,c,v, backspace for jumping, left click to spawn cube, right click to spawn a moving sphere in your direction. R for testing reload animations, (weird controls due to coding this on a glove80!) 



IF using vscode, you can easily build the shooter prototyope via ctrl shift p -> run task -> "create GAMEDLL files" and then doing  ctrl shift p -> run task -> "Build  Game DLL  (Debug)" then press run! you probably need the C/C++ extenions plus CMake Tools extensions both provided by microsoft in vscode extensions

Main notable points of interests are : 

- Gpu driven skeletal animations (hardcoded to 100 fps)
- XPBD based 3D Physics engine (no inertia or friction!) only supports convex vs convex 
- Custom ECS implementation (~500 loc)
- Clear split between game and game engine (game is in a DLL!)
- No custom scripting lang, (only c++)
- Renderer with vulkan (only rendering normals, no fancy shadow mapping this time!)
- Clear overview of main engine loop (i think so atleast!)
- Traces of event driven implementation... (I can have lots of discussions surrounding game events implementation)




![alt text](<Recording 2026-12-13 195624.gif>)
![alt text](<Recording 2026-08-19 222026.gif>)
