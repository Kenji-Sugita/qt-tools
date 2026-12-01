---
genpdf:
  format: book
  title: "How Much to Put in AGENTS.md"
  date: 2026-04-15
---

# How Much to Put in AGENTS.md

In real-world projects, it is common to see `AGENTS.md` files and operational documents of this length or longer.

The examples reviewed vary considerably.

- The public documentation for `agentsmd/agents.md` shows a short `AGENTS.md` with a few sections as a minimal example. Starting with a short file is a common approach.  
  Source: https://github.com/agentsmd/agents.md
- GitHub displays the actual `AGENTS.md` in `openai/codex` as `211 lines` and `16.5 KB`. It includes detailed conventions for implementation, testing, and design.  
  Source: https://github.com/openai/codex/blob/main/AGENTS.md
- In a Codex issue, one user reports that their `AGENTS.md` is `around 40kb`, an example of a substantially larger file in actual use.  
  Source: https://github.com/openai/codex/issues/7138
- GitHub's official documentation also explains how to make guidelines such as `CONTRIBUTING.md` available to contributors by placing them in the repository `root`, `docs`, or `.github` directory. Keeping rules in a file is itself a common practice.  
  Source: https://docs.github.com/en/communities/setting-up-your-project-for-healthy-contributions/setting-guidelines-for-repository-contributors

## Conclusion

- The current documentation for `qeyes` is within a reasonable length
- It is somewhat detailed for a small project, but still reasonable
- In practice, some projects start with a short set of essential rules, while others, such as `openai/codex`, write much longer and more detailed guidance

## Practical Criteria

Length alone is a poor measure. The following criteria matter more.

- Does the document contain only rules you actually expect people to follow?
- Is it free of duplication and contradictions?
- Is it short enough to keep up to date as things change?

By these criteria, the current documentation for `qeyes` is readily manageable.
