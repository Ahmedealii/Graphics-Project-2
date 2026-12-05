# Requirements checklist

Every requirement from the brief, in order. Tick it only after testing it in the running app.
Items marked ⚠️ are ambiguous, contradictory, or easy to get wrong. The "Our decision" note says how we handle each one. **Confirm the ⚠️ items with a TA early**, and write their answer here.

## 0. Check of the brief itself

- The PDF was checked for hidden content (white or near-white text, tiny fonts, text outside the page, invisible text mode, text under shapes). **None was found.** All text is black on white; the only coloured text is the blue "this form" link. The document's internal title is "Copy of Project 3D World Navigation.docx", which is harmless.
- **Technical Constraints say: "AI is strictly not allowed."** Ahmed reports the TA and instructors approved AI use for this team. Get that in writing. See `ACADEMIC_INTEGRITY.md` and `AGENTS.md`.

## 1. Technical constraints

- [ ] OpenGL **3.3 or later, core profile** (no `glBegin`/`glEnd`, no fixed-function lighting).
- [ ] Our **own** vertex and fragment shaders.
- [ ] Any extra libraries are allowed (GLFW, GLAD, GLM, stb_image, Assimp, an audio library).
- [ ] AI use follows `ACADEMIC_INTEGRITY.md`: approved per the TA/instructors (approval saved in writing), and every member understands the code they committed. ⚠️ Ask the TA whether AI-generated models, textures, sounds or voiceover are also fine before using any.

## 2. Scenes

- [ ] A theme, and **two different rooms/scenes** from it.
- [ ] Models are **loaded from files** (.obj, .fbx, ...), not built from hard-coded vertices.
- [ ] **Every** model is textured. Flat colours alone fail this.
- [ ] Each model has **its own model matrix** (translation, rotation, scale).
- [ ] A **ground surface** in each scene.
- [ ] **Boundaries** in each scene: the player cannot go past left, right, forward or backward.
- [ ] Each scene has **at least 8 imported models**.
- [ ] **No repeated models**, neither within a scene nor between the two scenes.
- [ ] Each scene **looks realistic**, not a random arrangement.
- ⚠️ *Does the player model, ground or walls count toward the 8? Can the same player model appear in both scenes, given "no repeated models"?* Our decision: count **8 different furniture/props per scene not including** player, ground and walls, and use the same player in both scenes (the brief requires one player that navigates "the scenes"). Ask the TA to confirm the player is an exception.

## 3. Keyboard navigation

- [ ] The whole scene is reachable using **only the keyboard**.
- [ ] W/S forward/backward, A/D left/right, arrow keys turn left/right/up/down, E interacts (we use the brief's example map; see `CONTROLS.md`).
- [ ] Movement is **time-based** (`speed * deltaTime`). Test it: cap the frame rate to 30 and to 144 and check the speed is the same.

## 4. Object interactions

- [ ] **Four** interactive imported objects. ⚠️ *Four in total or four per scene?* The sentence follows "Each scene must consist of a minimum of 8 imported models", so it most likely means **per scene**. Our decision: **4 per scene (8 total)**. This is safe either way.
- [ ] The object visibly responds (door opens, lamp turns on, machine rotates, ...).
- [ ] **Multiple animation types** are used (translation, rotation, scaling, colour). Our plan uses all four in each scene.
- [ ] Each object has **its own interaction distance and viewing angle**.
- [ ] E triggers **only** when the player is inside that distance **and** angle. Pressing E outside must do **nothing**.
- ⚠️ The first bullet says the player "triggers an interaction when it comes close", which sounds automatic; a later bullet says it is triggered "by pressing a designated key". Our decision: **key press + distance + angle** (the stricter reading satisfies both). Optionally show a "Press E" hint when in range.
- [ ] On trigger, the camera **automatically moves** to that object's predefined position and angle, and the object **fills most of the view**.
- [ ] After the interaction the camera **returns to normal navigation**, and the object **resets** (position, colour, size).
- ⚠️ The brief never says how long an interaction lasts. Our decision: each interaction plays for a fixed time (e.g. 3–4 s) and then returns automatically. Don't add a second "exit interaction" key unless needed.
- [ ] A **player model** that fits the theme.
- [ ] **Scene switching by keypress**, at any time, either scene in any order, **without restarting**.

## 5. Camera

- [ ] **First-person**: the camera is the player's eyes.
- [ ] **Third-person**: behind or over the shoulder, with the **upper part of the player visible**.
- [ ] **Four on-screen buttons**: Top, Front, Side, Perspective. They are drawn on screen and pressed with keys (keys + mouse is also fine).
- [ ] Top = from directly above; Front = from the front; Side = from the side. Each **frames the whole scene**.
- [ ] Perspective button toggles first-person ↔ third-person.
- [ ] From any view the player can **return to normal navigation**.
- [ ] The player can **move normally in every view** (including Top/Front/Side).
- ⚠️ The brief's example "S" for Side clashes with S for move backward. Our decision: F1–F4 for the buttons (see `CONTROLS.md`).
- ⚠️ In Top/Front/Side, the arrow keys still turn the *player*, not the fixed camera. Our decision: keep it that way, so "move normally" holds.

## 6. Lighting

- [ ] At least **3 light sources, each a different type**: directional, point, spot.
- [ ] Lighting is **calculated in our shaders**.
- [ ] Each light's effect is **clearly visible on the textured models**. Check this in **both** scenes (point and spot lights must be placed near models).
- [ ] Lights change colour/intensity **with keys or automatically**.

## 7. Horror effect

- [ ] **One key** toggles it, in **any scene**, at **any time** (we use H).
- [ ] **All three** are present when it's on:
  - [ ] Camera movement (e.g. shake)
  - [ ] Light effects and animation (e.g. dim, flicker, moving light)
  - [ ] Objects animating **on their own** without interaction
- [ ] Toggling off returns things to normal.
- ⚠️ Check how horror mode behaves *during* an interaction and *during* a scene switch: it must not break the camera return or the object reset.

## 8. Bonus: sound

- [ ] **Five different** sound effects (e.g. movement, interaction, boundary hit, camera view, music, light keypress, scene switch, horror).
- [ ] Sound is optional: if the audio library or files are missing the project must **still compile and run**.

## 9. Video

- [ ] Length **2 to 5 minutes**.
- [ ] Voiceover explains: description of the game, aim of the game, how to play it.
- [ ] Order: university name & logo → course name and semester → project name → students' names → content → thank you.
- [ ] It "can be published online": nothing private, no copyrighted background music without a license.
- ⚠️ "Aim of the game": the brief describes a world to explore, not a game with a goal. Our decision: state a simple aim in the voiceover (e.g. explore both rooms and trigger every object), without adding new gameplay features that aren't required.

## 10. Submission

- [ ] Zip named **`[Team name]-[Name of one team member].zip`**.
- [ ] Contains the code: `.h`, `.cpp` **and the shader files** (`.vert`, `.frag`). ⚠️ The brief says "only .h, .cpp, … files". The shaders are code our program needs, so **include them**, plus the build file (CMakeLists.txt / .sln + .vcxproj). Ask the TA if unsure.
- [ ] No assets needed in the zip (models, audio, ...). ⚠️ So the code must **compile** without them; that's the graded condition ("compilation errors → zero").
- [ ] Uploaded to a **Drive link** with **access granted** to the TAs (test the link in a private window).
- [ ] Video link submitted through the same form.
- [ ] Final check: unzip into a new folder on a different laptop, build it, run it.
- [ ] Submitted before **Saturday 12 December 2026, 11:59 PM**.

## Out of scope (don't build these)

These aren't asked for and only add bugs: physics/collision with every object (only the scene boundaries are required), enemies or AI characters, menus, saving, multiplayer, more than two scenes, procedural generation. If the team wants extras, do them **after** everything above is ticked.
