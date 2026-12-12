# Who builds what

Everyone gets the same amount of work:

- **Part 1: one system each** (code the others use), plus one piece of horror mode.
- **Part 2: the same content share for everyone** (models, animations, sounds).

## Part 1: systems

### Ahmed: engine, Scene 1 room, view buttons, sound
- [x] Build setup with GLFW, GLAD, GLM, stb_image, Assimp; write the steps in the README (day 1, others depend on it).
- [x] Window, OpenGL 3.3 core, main loop, `deltaTime`.
- [x] Shader class (load, compile, link, set uniforms).
- [x] Load textured models from files; each object has its own model matrix.
- [x] Input helper: "key held" and "key pressed once".
- [x] Scene 1 room: ground, walls, and boundary limits (min/max X and Z) for Kirolos.
- [x] On-screen buttons Top / Front / Side / Perspective, drawn in 2D, highlighted when active, pressed with F1–F4. They call Kirolos's camera functions.
- [x] Sound system: `playSound(name)`, background music, M to mute. The game must still run if sound files are missing.

### Kirolos: player and cameras
- [x] Textured player model: a GUC student (e.g. with a backpack).
- [x] WASD movement and arrow-key turning, multiplied by `deltaTime`.
- [x] Boundaries: the player can't leave the room.
- [x] First-person camera (at the player's eyes).
- [x] Third-person camera (behind, upper body visible).
- [x] Top, Front, Side cameras that show the whole room, while the player can still move. Esc returns to normal.
- [x] Camera functions for others: switch view, and "fly to this position, then come back" (used by Youssef).
- [x] Horror: camera shake.

### Mina: lighting, shaders, Scene 2 room
- [x] Main vertex + fragment shader with lighting computed in the shader on textured models.
- [x] Directional, point and spot light, each clearly visible on models in both rooms.
- [x] J / K / L change each light's intensity or colour; at least one light also animates on its own.
- [x] Scene 2 room: ground, walls, and boundary limits for Kirolos.
- [x] Horror: creepy lights (dim, flicker, moving spotlight), back to normal when off.

### Youssef: interactions, scene switching, horror mode
- [x] Interactive object: position, its own distance, its own viewing angle, its own camera position, an animation, a reset.
- [x] E triggers only when the player is within the distance and facing the object within the angle; otherwise nothing happens.
- [x] On trigger: camera flies to the object (object fills the screen), animation plays, then camera returns and the object resets.
- [x] Scene switching with 1 and 2, at any time, without restarting.
- [x] H toggles horror mode in both scenes and turns on all three parts (camera, lights, objects).
- [x] Horror: a simple way for everyone to register "how my object moves on its own in horror mode".

## Part 2: content (same for everyone)

Each member adds **4 models**: in each room, 1 interactive + 1 decor. 4 members × 2 = 8 models per room, 4 of them interactive.
Each scene uses all four animation types, and each member does two different types.

Scene 1 = BI computer lab, Scene 2 = Pharmacy lab. Desks, tables and the player don't count toward the 8.

| Member | Scene 1 interactive | Scene 1 decor (horror) | Scene 2 interactive | Scene 2 decor (horror) |
| --- | --- | --- | --- | --- |
| Ahmed | Office chair spins (rotate) | Whiteboard (shakes, tilts) | Flask liquid changes colour (colour) | Lab stool (slides by itself) |
| Kirolos | Server rack door slides open (move) | Trash bin (wobbles, tips) | Pill bottle grows huge (scale) | Anatomy skeleton (sways, head turns) |
| Mina | PC monitor turns on (colour) | Ceiling projector (turns on, swings) | Centrifuge spins (rotate) | Medicine cabinet (doors rattle) |
| Youssef | Stack of exam papers grows (scale) | Bookshelf (rattles) | Fume hood glass slides up (move) | Periodic table poster (tilts, falls) |

For each of your models:
- [x] Textured, placed so the room looks realistic.
- [x] Interactive ones: pick a distance, angle and camera position; make the response obvious (door opens, lamp lights up).
- [x] Decor ones: a slow horror animation (chair rocks, painting tilts).

Each member also adds **2 sounds** (8 total, bonus needs 5):

| Member | Sounds |
| --- | --- |
| Ahmed | Background music, interaction |
| Kirolos | Footsteps, boundary bump |
| Mina | Light key press, horror ambience |
| Youssef | Scene switch, horror toggle |

## Asset sources

Write where each model, texture and sound came from (free licenses only, e.g. CC0 / CC-BY).

| Asset | File | Added by | Source URL | License |
| --- | --- | --- | --- | --- |
| Player (man in suit, used in the game) | `assets/models/player/man_*.glb` | Mina |  |  |
| Old player (student with backpack, no longer used) | `assets/models/player/student*.obj` | Kirolos |  |  |
| Anatomy skeleton ("Free low-poly PBR / BSDF textured human skeleton" by AaronJOlson) | `assets/models/scene2/skeleton.glb` | Ahmed | https://sketchfab.com/3d-models/free-low-poly-pbr-bsdf-textured-human-skeleton-d0c9919aec004fd39d65ce7a7960969b | CC-BY 4.0 |
| Anatomy torso ("Lungs" by lhc206) | `assets/models/scene2/anatomy_torso.glb` | Ahmed | https://sketchfab.com/3d-models/lungs-c800e43598574754b2e1a2811fa766da | CC-BY 4.0 |
| Scene 1 room, lab furniture, whiteboard, exam papers, bookshelf and their textures | `assets/models/scene1/*` | Ahmed, Youssef | Own work, generated by `assets/models/scene1/generate_scene1.py` | Own work |
| Scene 2 room, flask, stool, fume hood, periodic table poster and their textures | `assets/models/scene2/*` | Ahmed, Youssef | Own work, generated by `assets/models/scene2/generate_scene2.py` | Own work |
| Background music, interaction, scene switch, horror toggle sounds | `assets/audio/*.wav` | Ahmed, Youssef | Own work, generated by `assets/audio/generate_sounds.py` | Own work |
| Footsteps, boundary bump | `assets/audio/footsteps.mp3`, `assets/audio/boundary_bump.mp3` | Kirolos |  |  |
| Light key press, horror ambience | `assets/audio/light_key.wav`, `assets/audio/horror_ambience.mp3` | Mina |  |  |
