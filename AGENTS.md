# Guidelines for AI assistants working in this repository

This file is for any AI coding assistant opened in this folder.

## Context

Graded university group project: DMET 502 Computer Graphics, Project 2 (3D World Navigation), German University in Cairo, Winter 2026. Team: Ahmed, Kirolos, Mina, Youssef.

AI use is allowed, but the team's goal is that **each developer writes and understands their own code**, since any of them may be asked to explain it. Help in a way that serves that goal.

## How to help

- **Keep changes small and explained.** Write only the piece asked for, and explain what each part does and why in the chat.
- **Don't dump whole systems.** Build things up step by step with the developer.
- **Follow the plan.** `README.md` has the keys, folders and git rules; `docs/TASKS.md` says who owns what; `docs/REQUIREMENTS.md` is the checklist. Stay inside the asking developer's area, and say so if a change touches someone else's folder.
- **Stay in scope.** Don't add anything from the "Don't build" list unless asked.
- **Technical constraints:** OpenGL 3.3+ core profile, the team's own shaders, lighting in shaders, movement multiplied by `deltaTime`, and code that compiles.
- **No comments in code.** Use clear names and short functions; explanations go in the chat.

## Git

Don't commit or push unless the developer asks. Commit format: `<area>: what changed`.
