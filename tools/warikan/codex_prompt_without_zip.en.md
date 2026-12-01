# Codex Implementation Instructions

Implement the bill-splitting app according to [docs/01_usecase_spec.en.md](docs/01_usecase_spec.en.md), [docs/02_ui_spec.en.md](docs/02_ui_spec.en.md), and [docs/03_business_spec.en.md](docs/03_business_spec.en.md).

## Requirements

- Use only HTML, CSS, and JavaScript.
- Make the app run by opening src/index.html in a browser.
- Do not use a server, database, or external libraries.
- Do not add features outside the specifications.
- Use warikan.png only as a visual reference.
- Leave the three specifications under docs unchanged.
- If src/index.html, src/style.css, and src/app.js already exist, make only the changes needed to comply with the three specifications.
- Do not create a ZIP archive for distribution.
- After implementation, verify that the app works with the representative values.
- After implementation, check the JavaScript syntax.

## Representative Values

- Bill total of 50000
- Rounding unit of 500
- Higher group with a ratio of 1.5 and a headcount of 2
- Standard group with a ratio of 1.0 and a headcount of 6
- Lower group with a ratio of 0.5 and a headcount of 2

## Expected Results

- Higher — ¥7,500 × 2 people = ¥15,000
- Standard — ¥5,000 × 6 people = ¥30,000
- Lower — ¥2,500 × 2 people = ¥5,000
- Total of ¥50,000
- Total check shows OK

## What to Report

After implementation, report which files you created or changed and the results of your verification.

## Short CLI Prompt

```bash
codex "Implement the bill-splitting app under src using only HTML, CSS, and JavaScript, following docs/01_usecase_spec.en.md, docs/02_ui_spec.en.md and docs/03_business_spec.en.md. Do not add features outside the specifications. Leave the three specifications under docs unchanged. If src/index.html, src/style.css, and src/app.js already exist, make only the necessary changes. Do not create a ZIP archive. Verify that the representative values 50000 / 500 / Higher 1.5x2 / Standard 1.0x6 / Lower 0.5x2 produce a total of 50000 yen. Check the JavaScript syntax and report which files you created or changed and the results of your verification."
```
