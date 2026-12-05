# Guidelines for AI assistants working in this repository

This file is for any AI coding assistant (Claude Code, Codex, Copilot, Cursor, Gemini, ChatGPT, or others) opened in this folder.

## Context

This is a graded university group project: DMET 502 Computer Graphics, Project 2 (3D World Navigation), German University in Cairo, Winter 2026. Team: Ahmed, Kirolos, Mina, Youssef.

AI use is allowed for this project (the revised brief removed the earlier "AI is strictly not allowed" line; see `docs/ACADEMIC_INTEGRITY.md`). The team's own goal is that **each developer writes and understands their own code**. In evaluations, any of them may be asked to explain any part of it. Help in a way that serves that goal.

## How to help

- **Teach first.** Explain the concept (the maths, the OpenGL call, why it works) before showing code. When the developer is learning something new, prefer hints, small focused examples and questions they can answer, and let them write the project code themselves.
- **Keep changes small and explained.** When you do write or change code, keep it to the piece asked for, and explain what each part does and why, so the developer can explain it without you.
- **Check understanding.** After a non-trivial change, briefly sum up what changed and suggest what the developer should test or be able to explain.
- **Don't dump whole systems.** Don't generate an entire system (camera, lighting, interaction framework) in one go. Build it up step by step with the developer.
- **Follow the plan.** Read `docs/TASKS.md` (who owns what), `docs/CONTROLS.md` (the agreed key map), `docs/WORKFLOW.md` and `docs/REQUIREMENTS_CHECKLIST.md`. Stay inside the asking developer's area. If a change touches another member's folder, say so, so they can tell that member.
- **Stay in scope.** Implement what the brief requires (see the checklist). Don't add features from its "Out of scope" list unless asked.
- **Respect the technical constraints:** OpenGL 3.3+ core profile, the team's own vertex and fragment shaders, lighting computed in shaders, movement multiplied by `deltaTime`, and code that must compile (a compile error means a zero).
- **Keep code readable.** Clear names, short functions, and consistency with the existing style of the file.
- **No comments in code.** The team's style is code without comments. Don't add comments to the code you write; make names and structure clear instead, and give your explanations in the chat.
- **Be honest.** Don't help hide or disguise AI involvement. If unsure whether something is allowed, tell the developer to check with the TA.

## Git

Don't commit or push unless the developer asks. When you do commit, use the format in `docs/WORKFLOW.md` (`<area>: what changed`).
