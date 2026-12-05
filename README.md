# DMET 502 Computer Graphics: Project 2 (3D World Navigation)

German University in Cairo, Winter 2026.
Team: **Ahmed Essam, Kirolos, Mina, Youssef**

**Deadline: Saturday, 12 December 2026 @ 11:59 PM.** Submit through the course form.

> **AI use:** allowed. The revised brief (sent 5 Dec 2026) no longer contains the "AI is strictly not allowed" line; see [`docs/ACADEMIC_INTEGRITY.md`](docs/ACADEMIC_INTEGRITY.md).
> Every line of code in `src/` and `shaders/` must be understood by the member who commits it.
> AI assistants follow the guidelines in [`AGENTS.md`](AGENTS.md): explain and guide first, small explained changes.

## What we are building

An explorable 3D world in modern OpenGL (3.3+ core profile, our own vertex and fragment shaders) with:

- **Two scenes (rooms) from one theme**, each built from at least 8 different textured, imported models, with a ground and walls the player cannot leave.
- **A player model** moved with the keyboard (time-based), with **first-person and third-person** cameras.
- **Four interactive objects** that respond to the interact key only when the player is inside each object's own distance and viewing angle. The camera flies to a preset shot of the object, then everything resets.
- **Four on-screen view buttons**: Top, Front, Side, and Perspective (first/third-person toggle).
- **Three light types** (directional, point, spot) computed in our shaders, with intensities that change.
- **A horror mode** toggled by one key: camera shake, creepy lights, and objects moving on their own.
- **Bonus:** five different sound effects.
- **A 2 to 5 minute video** with voiceover, in the order the brief requires.

Theme: **TBD**. Pick it on day 1 and write it here. (A theme with two natural rooms works best: for example a haunted house with a living room and a basement, or a museum with two galleries.)

## Documents

| File | What it is for |
| --- | --- |
| [`docs/TASKS.md`](docs/TASKS.md) | Who does what. Every member works on every part of the project. |
| [`docs/WORKFLOW.md`](docs/WORKFLOW.md) | Branches, commits, merging, daily plan up to the deadline. |
| [`docs/REQUIREMENTS_CHECKLIST.md`](docs/REQUIREMENTS_CHECKLIST.md) | Every requirement from the brief, with ambiguities and traps flagged. Tick it before submitting. |
| [`docs/CONTROLS.md`](docs/CONTROLS.md) | The one agreed key map, so features don't fight over keys. |
| [`docs/ASSETS.md`](docs/ASSETS.md) | Where every model, texture and sound came from, and its license. |
| [`docs/ACADEMIC_INTEGRITY.md`](docs/ACADEMIC_INTEGRITY.md) | AI use approval and how we stay clear of plagiarism problems. |
| [`AGENTS.md`](AGENTS.md) | Guidelines for any AI assistant opened in this repo. |

## Folder layout

```
src/
  core/         window, input, shader loading, model and texture loading, main loop
  scene/        scene description (models + model matrices), scene manager and switching
  player/       player model, movement, boundaries
  camera/       first-person, third-person, top/front/side views, camera transitions
  lighting/     light structs, uploading lights to shaders, light animations
  interaction/  interactable objects, range/angle checks, interaction animations and reset
  ui/           on-screen view buttons
  horror/       horror toggle, camera shake, light and object horror animations
  audio/        bonus sound effects
shaders/        .vert / .frag files (these ARE code and must be submitted)
assets/         models, textures, audio (not submitted, but needed to run)
external/       third-party libraries (GLFW, GLAD, GLM, stb_image, Assimp, ...)
docs/           planning documents
```

Each folder is owned by one person (see `docs/TASKS.md`), but everyone writes code in several folders.

## Code style

- **No comments in the code** (team style choice). Make the code explain itself with clear names for variables, functions and files, and short functions.
- Explanations belong in commit messages, in the group chat, and in the walkthroughs (see `docs/TASKS.md`).
- Keep the existing style of a file when you edit it.

## Build

To be filled in by Ahmed on day 1 (see the core task in `docs/TASKS.md`): the build system (CMake or a Visual Studio solution), the library versions, and the exact steps to build and run on a clean machine. Every member must be able to build `main` on their own laptop by the end of day 1.

## Submission (summary; full list in the checklist)

- Zip named `[Team name]-[Name of one team member].zip`, containing source code (`.h`, `.cpp`, **and the shader files**) and the build files, uploaded to a Drive link with access granted to the TAs.
- Assets are not required in the zip.
- **The code must compile.** A compilation error means a zero.
- Video link submitted through the same form.
