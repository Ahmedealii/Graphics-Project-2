# Task breakdown

The work is split two ways at once, so that **every member writes code in every part of the project**:

1. **One engine system each** (the code other people call).
2. **The same share of content for everyone**: in *each* scene, every member sources, textures, places and animates 2 models (1 interactive + 1 decor), adds their horror behaviour, adds a sound, and records a part of the video.

That gives 4 members × 2 models = **8 different models per scene**, of which **4 are interactive**, which is exactly the minimum the brief asks for. Ground, walls and the player model come on top of that.

> If anyone is asked in an evaluation "how does X work?", they should be able to answer for *any* part, not only their own. See "Knowledge sharing" at the bottom.

---

## Part A: engine systems (one per member)

### Ahmed: Core engine, build and asset loading
Folder: `src/core/`, plus the build files and `external/`.

- [ ] Set up the build (CMake or VS solution) with GLFW, GLAD, GLM, stb_image and Assimp. Write the exact build steps in the README. **Day 1 blocker: everyone else depends on it.**
- [ ] Window + OpenGL 3.3 **core profile** context; main loop; `deltaTime` computed once per frame and handed to everyone.
- [ ] Shader class: load `.vert`/`.frag` from `shaders/`, compile, link, print errors, set uniforms.
- [ ] Model loading from `.obj`/`.fbx` (Assimp) with diffuse textures. A model without a texture must be treated as a bug (the brief says flat colours don't count).
- [ ] A per-object **model matrix** (translation, rotation, scale) that others can change every frame.
- [ ] Input helper: "is key down" and "was key pressed this frame" (needed so E, H, 1, 2, F1–F4 toggle once instead of every frame).
- [ ] If an asset file is missing at runtime, print a clear message instead of crashing (TAs may build without our assets).
- [ ] **Scene 1 layout**: ground, walls, and the boundary values (min/max X and Z) handed to Kirolos.
- [ ] **Bonus audio system** (`src/audio/`): pick a library (e.g. miniaudio or irrKlang), `playSound(name)` and looping background music, M to mute.
- [ ] Owns the final submission zip and checks it compiles from a fresh clone.

### Kirolos: Player, movement and cameras
Folders: `src/player/`, `src/camera/`.

- [ ] Player model (textured, imported) that matches the theme (e.g. a human for a house or museum).
- [ ] W/A/S/D movement relative to the facing direction, **multiplied by `deltaTime`** (same speed at any frame rate).
- [ ] Arrow keys turn left/right (yaw) and up/down (pitch, clamped so the view can't flip).
- [ ] **Boundaries**: the player can't leave the scene left, right, forward or backward. Use the limits each scene owner provides.
- [ ] **First-person** camera at the player's eyes (player body hidden or not blocking the view).
- [ ] **Third-person** camera behind/over the shoulder, with the **upper body of the player visible**.
- [ ] **Top, Front, Side** cameras that each frame the **whole** scene, while the player can still be moved normally in that view.
- [ ] A camera API others can call: `setMode(...)`, `getView()`, `getProjection()`, and "move smoothly to pose X then come back" (Youssef uses it for interactions).
- [ ] **Horror part: camera shake** while horror mode is on.

### Mina: Lighting, shaders and on-screen buttons
Folders: `src/lighting/`, `src/ui/`, `shaders/`.

- [ ] Main vertex + fragment shader with lighting computed **in the shader** (e.g. Phong / Blinn-Phong) on textured models.
- [ ] Three lights, **each a different type**: directional, point (with attenuation), spot (with cut-off and soft edge). Each must be **clearly visible** on the textured models; check this in both scenes.
- [ ] Light intensity/colour changes: J/K/L keys and/or automatic animation (e.g. a flickering point light).
- [ ] **On-screen buttons** for Top, Front, Side and Perspective: drawn as a 2D overlay (separate small shader), highlighted when active, triggered by F1–F4 (and optionally mouse click). They call Kirolos's camera API.
- [ ] **Horror part: creepy lights** (dim, flicker, the spotlight drifting) while horror mode is on.
- [ ] **Scene 2 layout**: ground, walls, and the boundary values handed to Kirolos.

### Youssef: Interactions, scene switching and horror mode
Folders: `src/interaction/`, `src/scene/`, `src/horror/`.

- [ ] `Interactable` structure: position, **its own trigger distance**, **its own viewing angle**, **its own camera pose** (position + target), an animation, and a reset.
- [ ] On E: trigger **only** if the player is within that object's distance **and** looking at it within its angle (dot product of the facing direction and the direction to the object). Outside the range, E must do nothing.
- [ ] On trigger: camera moves to the object's pose so the object fills most of the screen, the animation plays, then the camera returns to normal navigation and the object **resets** (position, colour, size).
- [ ] Scene manager: Scene 1 and Scene 2 each own their list of models, lights and interactables. Keys 1 and 2 switch **at any time**, in any order, without restarting.
- [ ] **Horror mode** toggle (H) that works in both scenes at any time, and calls the three horror parts: camera (Kirolos), lights (Mina), objects (everyone's decor models, below).
- [ ] Object horror framework: a way for each member to register "what my decor model does in horror mode".

---

## Part B: content (same share for every member)

### Models per member (2 per scene, all different, all textured)

Fill in the model names once the theme is chosen. **No model may repeat anywhere**, including between scenes.

| Member | Scene 1 interactive | Scene 1 decor | Scene 2 interactive | Scene 2 decor |
| --- | --- | --- | --- | --- |
| Ahmed | ... (rotation) | ... | ... (colour change) | ... |
| Kirolos | ... (translation) | ... | ... (scaling) | ... |
| Mina | ... (colour change) | ... | ... (rotation) | ... |
| Youssef | ... (scaling) | ... | ... (translation) | ... |

The animation types are assigned so that **each scene uses all four types** (rotation, translation, scaling, colour) and each member implements two different types. This covers "using multiple types of animation is mandatory".

For each of your interactive objects:
- [ ] Choose a sensible trigger distance and angle, and a camera pose where the object fills most of the screen.
- [ ] Implement its animation and its reset using Youssef's `Interactable`.
- [ ] Make sure the response is obvious (a door opens, a lamp lights up, a machine spins), not a tiny change.

For each of your decor models:
- [ ] Place it with its own model matrix so the room looks **realistic** (things on the floor, against walls, at believable sizes).
- [ ] Give it a slow **horror animation** (e.g. a chair rocking, a painting tilting) registered with Youssef's horror framework.

Record every model's source and license in `docs/ASSETS.md`.

### Sounds (bonus: at least 5 *different* sound effects)

| Member | Sound |
| --- | --- |
| Ahmed | Background music + interaction sound |
| Kirolos | Footsteps while moving + bump when hitting a boundary |
| Mina | Click when changing camera view + sound on light keypress |
| Youssef | Scene-switch sound + horror sound on toggle |

### Video (2–5 minutes, voiceover)

Order required by the brief: university name & logo → course name and semester → project name → students' names → content → thank you.

| Member | Part |
| --- | --- |
| Ahmed | Title cards (logo, course, project, names), final editing, thank-you card |
| Kirolos | Narrate: description of the game and movement/cameras |
| Mina | Narrate: aim of the game, lights and view buttons |
| Youssef | Narrate: how to play, interactions, scene switching and horror mode |

Use your own voices. Do not use AI voice generation (the brief bans AI).

---

## Knowledge sharing

- After each merge into `main`, the author posts two lines in the group chat: what it does and which file to look at.
- On day 6, each member walks the others through their system for 10 minutes. Everyone should be able to explain: the main loop, how a model is drawn with its model matrix, how the three lights are computed in the shader, how an interaction is triggered, and how scene switching works.
