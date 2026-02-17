# Thistle2D
Hi! This is a 2D game engine and sample game made using the engine. The original purpose of this project was as a small challenge for myself to create a game engine and game in the shortest amount of time possible. 
I got a bit carried away with the game part of this, and didn't end up finishing all parts of the engine, including audio or particles sadly. I did a similar project near the end of my time in university in 2019, and I wanted to do something similar now that I've been working in the industry for a few years. Didn't want to think about build systems or performance, just making a Visual Studio solution and write code using the STL. 

### Time breakdown
I don't have a write up of how long this project took this time, I just took my time and enjoyed myself. My estimate for the total project is probably 70-100 hours. The engine is still missing some major features, as this time I focused more on making a game with progression and art. 

### External Libraries
* GLAD
* GLFW
* STB Image
* GLM
* One header file from Randy Gaul's cute_framework (cute_time.h)

### Build instructions
* There are built executables for Debug and Release in the `bin` folder.
* Otherwise it uses VS2022 as a build system for windows only. 
    * I was honestly quite tired of dealing with CMake at work. 

### Architecture
* Single threaded
* No custom memory allocator
* The engine is a global list of "Context"s that the Application runs in order each frame.
* Then the Application has a pointer to an interface of the game layer, which updates after all of the Contexts.
* The Application update handles maintaining a stable framerate.
* The Contexts are:
    * Graphics
    * Input
    * Physics
    * Global Blackboard
    * Game Object Manager
    * Event Manager 
    * Game Object Factory
* Game Objects
    * I've only ever implemented game objects using Entity/Component or Entity/Component/System architectures, but professionally and on personal projects, so I decided to try out the older OOP pattern of using an inheritance tree of GameObject types.
    * The base types were:
        * GameObject
            * MoveableObject
                * RenderableObject
                    * PhysicalObject
            * TriggerObject
                * CircleTrigger
                * BoxTrigger
* Much of the code was recycled from other small personal projects, like the Event Manager, string hashing, the Input Manager, the camera shake, and for Graphics I used learnopengl.com.
* Some new things I made were the Blackboard (used for most of the game data) and the RecyclingList type.

### Game
I decided to do a simple Vampire-Survivors-like game (having played it just once at the time), with a wizard shooting orbs to kill waves of zombies, followed by a choice of 3 random upgrades to the orbs. 
In wrapping up the game, I didn't have the time to make a game over screen for win or lose, so if you die or if you finish the waves scripted out, the application just quits. 
I didn't want to bother with sprite animation or spine animation, so I just made a simple controller to tilt the character sprites back and forth, and it was a fun, cute style. Assets were made using Pixil. Original project files are in the `Assets/Originals` directory.

### Final takeaways
This was fun, and I'll definitely do it again, but next time I'll use a library like Raylib to avoid spending so much time getting sprites to render on the screen, and more time to spend on a working audio engine!