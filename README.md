# cartoon-shorts-render (private)

Renders [Cartoon Shorts](../cartoon-shorts) films on GitHub Actions: the film is
split into up to 20 frame-aligned chunks rendered in parallel, then joined
losslessly with `ffmpeg -c copy`.

## Run

- Push to `main`, or run the **render-film** workflow manually (Actions tab or
  `gh workflow run render-film.yml`).
- Inputs (workflow_dispatch): `scene` (default `films/test_film.cpp`), `half`
  (540x960 preview), `chunks` (1–20, default 20), `voice` (optional audio file
  path inside the repo).
- The finished video is the `final-film` artifact of the run
  (`out/<scene>.mp4` or `out/<scene>_preview.mp4`).

```bash
gh workflow run render-film.yml -f scene=films/test_film.cpp -f half=false -f chunks=20
gh run watch
gh run download <run-id> -n final-film -D out
```

## Layout

| Path | What |
|---|---|
| `cartoon-shorts/` | the skill (engine, scripts, fonts, references) |
| `films/` | scene `.cpp` files and their `_timing.txt` |
| `scripts/plan.py` | reads shot times from the built engine and prints chunk plan |

The repository is private; the skill licence does not allow publishing it.
