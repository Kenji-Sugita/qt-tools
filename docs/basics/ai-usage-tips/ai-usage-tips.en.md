---
genpdf:
  format: book
  title: Precautions and Tips for Using AI
  date: 2026-11-13
  font_size: 11pt
  page_numbers: true
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.45em 0.65em"
    font_size: "0.95em"
    compact: false
    align: left
    header_align: center
    cell_align: left
---

# Precautions and Tips for Using AI

## Basic Principles and Limitations

- Treat AI output as something that requires human judgment and verification before you rely on it.
- Make changes incrementally, keeping each step small enough that you can assess the result.
- In an unfamiliar field, you can use AI to organize introductory materials and identify what to check, though it may be hard to judge accuracy on your own. Verify important conclusions against primary sources, by examining the actual material, or by consulting experts.
- Verify API and product specifications against the official documentation for the version you are using and in the actual environment. Even when the AI can search or consult references, check whether it has mixed in outdated information or details from another version.
- Be cautious about using AI for development with new tools or frameworks.
- AI can understand and reason to some extent from the materials and code you provide. Check that it has understood them correctly.

## Instructions and Prompts

- Vague instructions tend to lead to more omissions.
- When the result differs from what you intended, show the gap between the expected and actual results. Ask the AI to distinguish confirmed causes from hypotheses and explain what to check next. Verify the AI’s account of the cause against evidence such as logs or diffs.
- Be as specific as possible when pointing out bugs or describing fixes.
- If you leave the target vague, the AI may also change things outside the intended scope.
- When the target or completion criteria are unclear, or when the work may have a major impact, ask the AI to show what it plans to do first. Routine work with a clear target, clear constraints, and prior approval can proceed without waiting for confirmation each time.
- To reduce mistakes, ask the AI to explain what it plans to do, review the explanation, and then instruct it to implement the changes.
- When you only want to ask a question, say explicitly, “Hold off on executing it. What would happen?”
- Ask to see a preview first, then refine it with corrections and additions.

## Quality and Review

- Even when a response agrees with your own thinking, look for independent evidence of its accuracy. Check the reasoning whether the AI agrees or disagrees, and distinguish how convincing the response feels from what verification shows.

- AI can generate unnecessary code, so checking its output is essential.
- AI can introduce bugs, so regression testing is necessary.
- When the AI generates or modifies a lot of code, it is easy to accept the changes without reviewing them.
- Reviews and checks help find errors, and some errors may still slip through. Record what you checked and how thoroughly.
- Testing effort may decrease for simple tasks, but it tends to increase for new implementations and broad changes.
- Provide the specifications and sample inputs that establish the expected results, and ask the AI to review where the implementation differs and what still needs verification. Tests whose expected values come solely from the generated code cannot establish conformance to the specification.
- After implementation, review and test in proportion to the impact of the changes. Refactor when warranted after assessing the need and impact.

## Design and UI

- Use images to communicate design requirements.
- Use images to point out rendering problems.
- AI can make more extensive design changes than intended.
- Ask the AI to present any unrequested feature additions or design changes as proposals before implementing them. Even for a good idea, make the decision to adopt it separately from implementation.

## Documentation

- Generated documentation still needs adjustments to its structure and the order in which it explains things.
- When asking the AI to revise documentation, have it show you in advance where it plans to make changes and what those changes will be.

## AGENTS.md and Workflow

- Separate shared rules from project-specific rules, and check where your AI tool actually loads them from and what scope they apply to. For example, Codex’s standard location for shared rules is `~/.codex/AGENTS.md`, inside the `.codex` directory under your home directory.
- Look up and read examples of how to write and use `AGENTS.md`.
- Use files that suit the work instead of putting everything in `AGENTS.md`.
  For example, keep standing rules in `AGENTS.md`, current status and next steps in `NEXT.md`, reasons for decisions in `DECISIONS.md`, and longer-term outstanding work in `backlog.md`. The last three files are part of a custom workflow, and their names alone do not guarantee that the tool will load them automatically.

## Strengths and Characteristics

- Asking the AI to follow an existing example can produce consistent results that match your intent.
- AI can identify potential edits and inconsistencies across many files. Compare the list of target files with the diff to check for missed edits and changes outside the intended scope.
- AI can also help split classes or extract libraries. Treat this work with care because it changes dependencies, ownership, public APIs, and build configuration.
- Class splits that involve design judgment, as well as public API design, require human review.

## Implementation Approach and Debugging

- Review the implementation approach before proceeding with implementation.
- If the approach seems unsuitable, ask the AI to consider another one or propose one yourself.
- If implementation keeps running into problems, ask the AI to present the approaches it has taken so far so you can review them.
- If implementation keeps running into problems, ask the AI to investigate the advantages and disadvantages of the proposed approaches.
- If implementation keeps running into problems, propose an approach yourself.
- Stay involved in implementation and contribute your own suggestions.
- It is efficient to write implementation considerations in a file and use it for the back-and-forth.
  Write the findings to a file -> add review comments -> reconsider...

## Restoring Context

- At a stopping point, record the verified state, next steps, and unverified items in `NEXT.md`, the reasons for decisions in `DECISIONS.md`, and longer-term outstanding work in `backlog.md`.
- When resuming, identify the file explicitly, for example, “Please read NEXT.md.” Ask the AI to report what it was actually able to read, which materials it could not access, and what to do next. The method for loading files varies by product and environment, so avoid prescribing a particular command as a universal procedure.
- Written records may only partially restore the conversation. Cross-check them against the current files, Git diffs, and execution results. If you have kept older versions of the workflow to preserve their correspondence with the history, keep them in place rather than treating them as missed updates.

## Reference for Product-Specific Information

- [Official OpenAI documentation on where AGENTS.md goes and how it is loaded](https://learn.chatgpt.com/docs/agent-configuration/agents-md)

The product-specific information was checked on November 13, 2026. The effectiveness of the general practices has not been verified across all models and tasks.
