# Who builds what

Everyone gets the same amount of work:

- **Part 1: one system each** (code the others use), plus one piece of horror mode.
- **Part 2: the same content share for everyone** (models, animations, sounds).

## Part 1: systems

### Ahmed: engine, Scene 1 room, view buttons, sound
- [ ] Build setup with GLFW, GLAD, GLM, stb_image, Assimp; write the steps in the README (day 1, others depend on it).
- [ ] Window, OpenGL 3.3 core, main loop, `deltaTime`.
- [ ] Shader class (load, compile, link, set uniforms).
- [ ] Load textured models from files; each object has its own model matrix.
- [ ] Input helper: "key held" and "key pressed once".
- [ ] Scene 1 room: ground, walls, and boundary limits (min/max X and Z) for Kirolos.
- [ ] On-screen buttons Top / Front / Side / Perspective, drawn in 2D, highlighted when active, pressed with F1–F4. They call Kirolos's camera functions.
- [ ] Sound system: `playSound(name)`, background music, M to mute. The game must still run if sound files are missing.

### Kirolos: player and cameras
- [ ] Textured player model that fits the theme.
- [ ] WASD movement and arrow-key turning, multiplied by `deltaTime`.
- [ ] Boundaries: the player can't leave the room.
- [ ] First-person camera (at the player's eyes).
- [ ] Third-person camera (behind, upper body visible).
- [ ] Top, Front, Side cameras that show the whole room, while the player can still move. Esc returns to normal.
- [ ] Camera functions for others: switch view, and "fly to this position, then come back" (used by Youssef).
- [ ] Horror: camera shake.

### Mina: lighting, shaders, Scene 2 room
- [ ] Main vertex + fragment shader with lighting computed in the shader on textured models.
- [ ] Directional, point and spot light, each clearly visible on models in both rooms.
- [ ] J / K / L change each light's intensity or colour; at least one light also animates on its own.
- [ ] Scene 2 room: ground, walls, and boundary limits for Kirolos.
- [ ] Horror: creepy lights (dim, flicker, moving spotlight), back to normal when off.

### Youssef: interactions, scene switching, horror mode
- [ ] Interactive object: position, its own distance, its own viewing angle, its own camera position, an animation, a reset.
- [ ] E triggers only when the player is within the distance and facing the object within the angle; otherwise nothing happens.
- [ ] On trigger: camera flies to the object (object fills the screen), animation plays, then camera returns and the object resets.
- [ ] Scene switching with 1 and 2, at any time, without restarting.
- [ ] H toggles horror mode in both scenes and turns on all three parts (camera, lights, objects).
- [ ] Horror: a simple way for everyone to register "how my object moves on its own in horror mode".

## Part 2: content (same for everyone)

Each member adds **4 models**: in each room, 1 interactive + 1 decor. 4 members × 2 = 8 models per room, 4 of them interactive.
Each scene uses all four animation types, and each member does two different types.

| Member | Scene 1 interactive | Scene 1 decor | Scene 2 interactive | Scene 2 decor |
| --- | --- | --- | --- | --- |
| Ahmed | ... (rotate) | ... | ... (colour) | ... |
| Kirolos | ... (move) | ... | ... (scale) | ... |
| Mina | ... (colour) | ... | ... (rotate) | ... |
| Youssef | ... (scale) | ... | ... (move) | ... |

For each of your models:
- [ ] Textured, placed so the room looks realistic.
- [ ] Interactive ones: pick a distance, angle and camera position; make the response obvious (door opens, lamp lights up).
- [ ] Decor ones: a slow horror animation (chair rocks, painting tilts).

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
| Player |  | Kirolos |  |  |
|  |  |  |  |  |
