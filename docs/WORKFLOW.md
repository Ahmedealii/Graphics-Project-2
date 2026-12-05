# Workflow

Simple on purpose: no required reviews, no pull-request approvals. The only hard rule is **`main` must always build**.

## Repository

- Keep the GitHub repository **private** and add the four members as collaborators. A public repo lets other teams copy our code, and then both teams look like they cheated.
- `main` = the latest version that builds and runs.

## Branches

One short-lived branch per feature, named `<name>/<feature>`:

```
ahmed/model-loading      kirolos/third-person-camera
mina/spotlight           youssef/interaction-range
```

```
git checkout main
git pull
git checkout -b mina/spotlight
# ...work, commit often...
git pull origin main            # bring in the others' work (or: git rebase main)
# build and run it
git checkout main
git merge mina/spotlight
git push
```

Opening a pull request on GitHub instead of merging locally is fine too. Merge it yourself; nobody needs to approve it.

## Before merging into `main`

- [ ] It builds with no errors on your machine.
- [ ] The app starts and both scenes still load.
- [ ] You didn't change someone else's folder without telling them (see ownership in `TASKS.md`).
- [ ] New keys are listed in `CONTROLS.md`; new assets are listed in `ASSETS.md`.

## Commits

Small and frequent, written in your own words: `<area>: what changed`.

```
camera: add third-person offset over the shoulder
lighting: spotlight with soft edge
scene2: place bookshelf and desk
```

Commit history is a record of who wrote what, so commit your own work from your own account. Don't commit code for someone else.

## Avoiding conflicts

- Each folder has one owner (see `TASKS.md`). Other people's changes to it are small and announced in the group chat.
- Scene files: Ahmed owns Scene 1 layout, Mina owns Scene 2 layout. Everyone adds their own models in a clearly marked block so merges don't collide.
- Agree interfaces (function names and parameters) in the chat **before** coding against them, especially the camera API (Kirolos) and `Interactable` (Youssef).
- Don't commit build output (see `.gitignore`).

## Assets

- Commit models, textures and sounds to `assets/` so everyone can run the same scene. Keep each file under 50 MB (GitHub refuses files over 100 MB). Simplify or downscale heavy models.
- Use free models with licenses that allow use (e.g. CC0 / CC-BY) and record each one in `ASSETS.md`.

## Plan to the deadline (Sat 12 Dec, 11:59 PM)

| Day | Date | Goal |
| --- | --- | --- |
| 1 | Sat 5 Dec | Pick theme and room layouts; fill the model table in `TASKS.md`. Ahmed: build setup working for all 4. Everyone: find their 4 models. |
| 2 | Sun 6 Dec | A textured model on screen with a model matrix. Player moves with WASD + arrows. Basic directional light. Agree camera + `Interactable` interfaces. |
| 3 | Mon 7 Dec | Both scenes with all 16 models placed; boundaries; scene switching; first/third-person; point + spot lights. |
| 4 | Tue 8 Dec | Interactions working for all 8 objects; view buttons on screen; light keys/animation. |
| 5 | Wed 9 Dec | Horror mode (all three parts); camera return + object reset; sounds. |
| 6 | Thu 10 Dec | **Feature freeze.** Go through `REQUIREMENTS_CHECKLIST.md` together; fix bugs; knowledge-sharing walkthroughs. |
| 7 | Fri 11 Dec | Record and edit the video. Build from a fresh clone on a second laptop. |
| 8 | Sat 12 Dec | Submit early in the day, not at 11:50 PM. |
