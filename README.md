# ALQAI

Explore. Learn. Build. Interactive AI and electronics material for students, in Arabic and English.

Live site: https://dyia-alqaisi.github.io/ALQAI/

## Structure

| Folder | What it is | Link |
|---|---|---|
| `/` | Home page linking to each section | [/ALQAI/](https://dyia-alqaisi.github.io/ALQAI/) |
| `schools/` | School workshops proposal: four-workshop path, first two free | [/ALQAI/schools/](https://dyia-alqaisi.github.io/ALQAI/schools/) |
| `workshop/` | One-hour AI workshop presentation (Teachable Machine) | [/ALQAI/workshop/](https://dyia-alqaisi.github.io/ALQAI/workshop/) |
| `explorer/` | AI Explorer booth website | [/ALQAI/explorer/](https://dyia-alqaisi.github.io/ALQAI/explorer/) |
| `ai-esp32s3-workshop/` | AI ESP32-S3 workshop: 6-day Edge AI course (slides, trainer guides, code) | [folder](ai-esp32s3-workshop/) |

## Run locally

No build step. Serve the repository root with any static server, for example `python -m http.server`, and open `http://localhost:8000/`.

`schools/index.html` is self-contained (fonts and images embedded), so it also works opened directly from disk without internet. Its links to the workshop and Teachable Machine need a connection.

## Publish

Settings → Pages → Deploy from a branch → `main` / root.

## Credits

Explorer photographs are credited inside the Explorer site (Sources & image credits). School-workshop photos are from ALQAI's own workshops.
