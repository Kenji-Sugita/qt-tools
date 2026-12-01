---
genpdf:
  format: book
  font_size: 8pt
  title: "Communicating Workflow Rules"
  date: 2026-04-15
---

# Communicating Workflow Rules

Workflow rules are easier to manage when each resource serves a specific purpose. Putting everything in `AGENTS.md` makes them harder to maintain.

## Effective Approaches

- `AGENTS.md`
  - Document the working rules for AI agents and contributors
  - Cover topics such as document placement, naming, and update procedures
- `docs/README.md`
  - Explain the documentation structure for human readers
  - This works well for a `docs/` directory organized like this one
- Templates
  - `docs/releases/ReleaseNote-template.md`
  - `docs/guides/USER_GUIDE-template.md`
  - Templates eliminate guesswork when preparing a new version
  - They make it easier to keep the current directory name and project name out of filenames
- PR template
  - Create a checklist of what needs to be updated for a new version
  - Include items such as the version number, change history, user guide, release notes, and tag
- CI / lint
  - Automatically check naming conventions and the presence of required files
  - For example, fail the check if `ReleaseNote-x.y.md` exists and `USER_GUIDE-x.y.md` is missing
- Makefile / script
  - Automate template generation with a command such as `./scripts/new_release_doc.sh 1.2`
- Document the Git tagging policy
  - State in `README` or `docs/README.md` that Git tags identify the authoritative version of each release

## Practical Recommendations

1. Write concise, firm rules in `AGENTS.md`
2. Explain the documentation structure for human readers in `docs/README.md`
3. Provide templates
4. Use CI to detect deviations where possible

When `AGENTS.md` is the only mechanism, people can understand the rules by reading the file, but they may still miss or skip them. Templates and CI build those rules into the workflow.

## Suggested Priorities for This Repository

1. Write concise rules in `AGENTS.md`
2. Maintain `docs/README.md`
3. Add `docs/releases/ReleaseNote-template.md`
4. Add `docs/guides/USER_GUIDE-template.md`
