---
genpdf:
  format: book
  title: Rules for Safe Personal Use of Generative AI
  subtitle: The Basics of Limiting Permissions and Reviewing Diffs
  author: SRA, Inc.
  date: 2026-11-13
  page_numbers: true
---

# Rules for Safe Personal Use of Generative AI

Generative AI is a powerful tool that makes it easier to accomplish what you set out to do. It can also make incorrect changes or carry out unintended actions quickly and on a large scale. Alongside convenience, it is important to limit permissions, narrow the scope of the work, prepare to undo changes, and review the changes yourself. The basic approach is to delegate work within a defined scope and review it as it progresses.

The following ten rules cover safe personal use of generative AI.

1. Start with read-only access or limited editing.
   Begin with tasks that have a limited impact before granting broader permissions.

2. Use a dedicated directory or branch for the work.
   Keep the work separate from unrelated files. A separate directory or branch alone does not restrict read access to other files. Check the sandbox, OS permissions, and connected service permissions to determine what the AI can actually access.

3. Create Git checkpoints before and after the work.
   Check for existing uncommitted changes and untracked files, and back up anything you need separately. Git alone cannot undo external transmissions or publication, or recover deleted external data. Take care to keep secrets out of checkpoints.

4. State the scope and constraints explicitly.
   Specify which files are in scope, what may be changed, what must be left alone, and what counts as done.

5. Ask for a plan before implementation on large tasks.
   Reviewing the proposed approach before implementation helps prevent major errors caused by mistaken assumptions.

6. Always review the diff before accepting changes.
   Review what changed and how as well as the execution results. Run the necessary tests and visual checks, and distinguish what you verified from what remains unverified. An explanation that agrees with your own thinking or an AI response saying “verified” is insufficient on its own.

7. Limit external communication to the necessary destinations and content.
   Distinguish searches and information retrieval from actions such as sending files or posting content. Inputs sent to the model, network access from the shell, browser access, and MCP operations may be governed by different settings. Check what the settings control in your environment.

8. Before granting broad permissions, check why they are needed and what the controls cover.
   Even a trusted repository can contain unsafe dependencies or content fetched from external sources. Check sandbox restrictions and approval mechanisms separately. A setting that skips approvals does not by itself determine what can be accessed.

9. Review project-specific settings, `.codex`, and skills before use.
   Find out in advance what assumptions and automated actions are built into the project.

10. Keep review steps for external integrations such as MCP based on what they connect to, what permissions they have, and what their operations can affect.
    Distinguish read-only lookups, updates, sending, and deletion, and grant only the tools and permissions needed. Treat routine lookups and consequential external actions differently when deciding what needs confirmation. Do not assume shell restrictions also apply to MCP operations.

When delegating work to generative AI, define the scope and completion criteria, then check the permissions, the changes actually made, and any external effects. Written instructions set rules for the work and cannot replace technical access controls.

## Reference for Product-Specific Details

- [Official OpenAI documentation on agent approvals and security](https://learn.chatgpt.com/docs/agent-approvals-security)

This document provides basic guidelines for personal use. The product-specific information was checked on November 13, 2026. Verify the specific settings for the product and OS you use and the policies of your organization.
