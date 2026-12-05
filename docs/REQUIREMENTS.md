# Requirements checklist

What the brief asks the game to do. Tick an item only after testing it in the running app.

## Technical
- [ ] OpenGL 3.3+ core profile (no `glBegin`/`glEnd`).
- [ ] Our own vertex and fragment shaders.
- [ ] The code compiles.

## Scenes
- [ ] Two different rooms from one theme.
- [ ] At least 8 imported models per room (not counting player, ground, walls).
- [ ] Every model loaded from a file and textured.
- [ ] No model repeated, within or between rooms (the player is the one exception).
- [ ] Each model has its own model matrix.
- [ ] A ground, and boundaries the player can't walk past.
- [ ] The rooms look realistic.

## Movement
- [ ] Whole room reachable with the keyboard only.
- [ ] Movement uses `deltaTime` (same speed at 30 and 144 FPS).

## Interactions
- [ ] 4 interactive objects per room.
- [ ] Each has its own distance and viewing angle; E does nothing outside them.
- [ ] Camera flies to the object, which fills most of the screen.
- [ ] Several animation types are used (move, rotate, scale, colour).
- [ ] Afterwards the camera returns to normal and the object resets.
- [ ] A player model that fits the theme.
- [ ] Switch scenes with a key at any time, without restarting.

## Cameras
- [ ] First-person view.
- [ ] Third-person view with the upper body visible.
- [ ] On-screen Top, Front, Side, Perspective buttons, pressed with keys.
- [ ] Top/Front/Side each show the whole room; the player can still move.
- [ ] Perspective toggles first ↔ third person.
- [ ] Can always return to normal navigation.

## Lighting
- [ ] Directional, point and spot light, computed in our shaders.
- [ ] Each one clearly visible on textured models, in both rooms.
- [ ] Intensity/colour changes with keys or automatically.

## Horror mode
- [ ] One key toggles it, in any room, at any time.
- [ ] Camera shake.
- [ ] Creepy light effects.
- [ ] Objects moving on their own.
- [ ] Turning it off returns everything to normal (also mid-interaction and after a scene switch).

## Bonus
- [ ] 5 different sound effects.

## Don't build
Physics, enemies, menus, saving, more than two rooms. Only after everything above is ticked.
