# DMET 502 Computer Graphics: Project 2 (3D World Navigation)

German University in Cairo, Winter 2026.
Team: **Ahmed Essam, Kirolos, Mina, Youssef**

Theme: **GUC B Building at night.** A GUC student explores two rooms of the B Building:

- **Scene 1: B Building hallway with light grey lockers, opening into the Business Informatics computer lab** (PCs, server rack, projector, whiteboard).
- **Scene 2: Pharmacy lab** (centrifuge, beakers, microscope, medicine cabinet, anatomy skeleton).

Rooms are modelled on photos of the real GUC B Building.

**Horror mode:** the building is haunted after hours by the ghost of a student who failed their exam. Lights flicker, the camera shakes, chairs roll, screens and the projector switch on by themselves, papers and bottles move.

## The docs (only three)

| File | Read it for |
| --- | --- |
| `README.md` (this file) | What we are building, keys, folders, how we use git |
| [`docs/TASKS.md`](docs/TASKS.md) | Who builds what |
| [`docs/REQUIREMENTS.md`](docs/REQUIREMENTS.md) | Everything the brief asks the game to do, as a checklist |

`AGENTS.md` / `CLAUDE.md` are only for AI assistants.

## What we are building

A 3D world in OpenGL 3.3+ core profile with our own shaders:

- Two rooms from one theme, each with 8+ different textured, imported models, a ground and walls.
- A player moved with the keyboard (time-based), seen in first-person or third-person.
- 4 interactive objects per room: press E when close and facing one, the camera flies to it, it animates, then everything resets.
- 4 on-screen view buttons: Top, Front, Side, Perspective.
- 3 lights (directional, point, spot) computed in our shaders, with changing intensity.
- Horror mode (H): camera shake, creepy lights, objects moving on their own.
- Bonus: 5 different sound effects.

## Keys

Add a key here before you use it in code.

| Key | Action | Owner |
| --- | --- | --- |
| W / A / S / D | Move | Kirolos |
| Arrow keys | Turn (look left/right/up/down) | Kirolos |
| Mouse / left click | Look around / capture the mouse again after Esc | Kirolos |
| E | Interact (only in range and facing the object) | Youssef |
| 1 / 2 | Switch to Scene 1 / Scene 2 | Youssef |
| F1 / F2 / F3 | Top / Front / Side view button | Ahmed (button), Kirolos (camera) |
| F4 | Perspective button: first-person ↔ third-person | Ahmed (button), Kirolos (camera) |
| Esc | Back to normal view from Top/Front/Side; releases the mouse in Perspective | Kirolos |
| F5 | Show / hide the keybinds list | Ahmed |
| H | Horror mode on/off | Youssef |
| J / K / L | Change directional / point / spot light | Mina |
| M | Mute sound | Ahmed |

(S is "move back", so the Side view uses F3 instead.)

## Folders

```
src/core/         window, main loop, deltaTime, input, shaders, model loading   (Ahmed)
src/ui/           on-screen view buttons                                          (Ahmed)
src/audio/        sound effects                                                   (Ahmed)
src/player/       player model, movement, boundaries                              (Kirolos)
src/camera/       all camera views and camera shake                               (Kirolos)
src/lighting/     lights and light animation                                      (Mina)
shaders/          .vert / .frag files                                             (Mina)
src/interaction/  interactive objects                                             (Youssef)
src/scene/        scenes and scene switching                                      (Youssef)
src/horror/       horror toggle and moving objects                                (Youssef)
assets/           models, textures, sounds
external/         libraries (GLFW, GLAD, GLM, stb_image, Assimp, audio)
```

## Rules

- **The code must always compile.** A compile error means a zero.
- Movement and animation are multiplied by `deltaTime`.
- No comments in the code: use clear names and short functions instead.
- Every model must be textured and different from every other model (no repeats, not even between scenes).
- Each person must be able to explain the code they commit.

## Git

- `main` always builds. Work on a branch named `<name>/<feature>` (e.g. `mina/spotlight`).
- Before merging into `main`: pull `main`, build, run, check both scenes still load.
- Commit messages: `<area>: what changed` (e.g. `camera: third-person offset`).
- Only edit someone else's folder after telling them in the group chat.
- Agree on function names in the chat before coding against someone else's part (especially the camera and interaction APIs).

## Build

Needs **Visual Studio 2022 or 2026** with the "Desktop development with C++" workload (it includes CMake) and an internet connection the first time (CMake downloads the libraries).

**Easiest:** open the project folder in Visual Studio (File → Open → Folder), wait for CMake to finish, pick `WorldNavigation.exe` as the startup item, press F5.

**From a terminal** (Developer PowerShell for VS):

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\WorldNavigation.exe
```

The first build takes a few minutes (Assimp is big). After that it's fast.

Libraries (downloaded automatically): GLFW 3.4, GLM 1.0.1, stb_image, Assimp 5.4.3 (OBJ, FBX, glTF only). GLAD (OpenGL 3.3 core) is already in `external/glad`.
New `.cpp` files anywhere in `src/` are picked up automatically; just re-run CMake.
