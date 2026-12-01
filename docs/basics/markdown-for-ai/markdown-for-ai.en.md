---
genpdf:
  format: book
  title: Writing Markdown That Generative AI Can Understand
  subtitle: How to Write Markdown Instructions That Convey Your Intent
  author: SRA, Inc.
  date: 2026-11-13
  page_numbers: true
---

# Writing Markdown That Generative AI Can Understand

You can use Markdown to structure instructions for generative AI and reduce misunderstandings. In particular, it's important to use headings, bulleted lists, numbered steps, and code blocks clearly.

This document offers tips for writing requests and instructions in Markdown for human readers. Markdown helps you organize your intent, but it cannot guarantee that instructions will be followed or that the output will be accurate. If you need machine-readable structured output, a structured output mechanism such as JSON Schema may be a better fit.

## 1. Divide Topics with Headings

Use `#` and `##` to separate different kinds of instructions.

```md
# Request
## Goal
## Files in Scope
## Changes
## Points to Watch
```

Headings make it easier for generative AI to distinguish what you want done, where to make changes, and what to watch out for.

## 2. List Requirements with Bullets

Use `-` to list the conditions that must be met.

```md
- Edit `docs/README.md`
- Do not create any new files
- Keep each bullet to one line
- Omit full paths unless they are needed
```

Listing each requirement separately makes it easier for both people and AI to check the conditions. Verify separately that each listed requirement has actually been met.

## 3. Show Order with Numbered Lists

Use `1.`, `2.`, and `3.` to specify steps or priorities.

```md
1. Review the `.md` files under `docs`
2. Create `README.md`
3. Describe each file in one line
4. Remove repetitive wording
```

When order matters, a numbered list is clearer than a bulleted list.

<div class="page-break"></div>

## 4. Use Code Blocks to Show Sample Output or the Desired Result

Enclose multiline examples and sample output in code blocks.

````md
```md
## File List

- `release-plan.md`: Notes on the release strategy
- `target-audience.md`: Overview of the target audience
```
````

Use the surrounding text or a heading to specify whether a code block contains source material, commands to run, or sample output. A code block alone does not establish its role. Code blocks are also useful for showing wording you want the AI to use verbatim.

## 5. Separate Instructions from Context

Write instructions separately from reference material and input text.

````md
```md
## Instructions

- Summarize the following text in 3 lines
- Do not use bullet points

## Input

"""
Put the text to summarize here
"""
```
````

Headings and delimiters help distinguish instructions from input material. They do not serve as a security boundary that makes the AI ignore instructions embedded in the input. When handling external material, take into account the permission settings and verification procedures of the environment you use.

## 6. Identify Files, Commands, and Identifiers with Backticks

Enclose filenames, commands, and identifiers in backticks.

```md
- `README.md`
- `docs/`
- `release-plan.md`
```

This makes it easier to distinguish the items you are referring to from the surrounding prose.

<div class="page-break"></div>

## 7. Avoid Vague Wording

The following instructions are vague.

```md
- Make it look good
- Summarize it however you see fit
- Change it if needed
```

Spell out the conditions instead.

```md
- Describe each `.md` file in one line
- Enclose filenames in backticks
- If you need a link, write the URL as plain text
- Use no more than 4 sections
```

## 8. State Prohibitions Explicitly

State clearly what you want the AI to avoid.

```md
- Do not create new directories
- Do not rewrite the existing body text
- Do not use Markdown links
```

Prohibitions are easier to understand when you list them separately from requirements.

Generative AI can follow a prohibition more easily if you also say what to do instead.

```md
- Do not use Markdown links
- If you need a link, write the URL as plain text
```

## 9. Show the Desired Format Up Front

Showing the output format up front makes it easier for generative AI to match it.

````md
```md
## File List

- `a.md`: Description
- `b.md`: Description
- `c.md`: Description
```
````

Specifying how you want the output formatted helps keep it aligned with your intent.

<div class="page-break"></div>

## 10. Specify the Role and What to Check

Tell generative AI up front what role to take so its tone and perspective stay consistent.

```md
- Review this as an editor
- Explain this as an instructor teaching beginners
- Act as a strict reviewer and list only the problems
```

Assigning a role does not guarantee expertise or that the response is backed by research or verification. Include the goal, the material in scope, the requirements, the prohibitions, and the output format to convey your intent more precisely.

## 11. Put the Essentials Together to Keep the AI on Track

To keep generative AI from going off track, put the following points together.

```md
- State the goal
- Identify the material in scope
- Define the scope of the work
- Specify the output format
- State the prohibitions
- Say what to do instead
```

When you specify what to do, how far to go, how to present the result, and what to avoid, generative AI is less likely to stray from your intent.

<div class="page-break"></div>

## 12. An Example of Clear Instructions

This example request specifies the files in scope, the constraints, and what to verify at completion.

````md
# Request

Create `docs/README.md`.

## Goal

Provide an at-a-glance guide to what each document under `docs` is for.

## Files in Scope and Requirements

- Include only `.md` files directly under `docs/`. Exclude the existing `README.md` itself from the list
- Read each file and describe its purpose in one list item
- Enclose filenames in backticks and write the descriptions in Japanese
- List each filename only once and group the files into sections based on their actual contents
- When finished, report which files you checked, which you did not check, and what you changed

## Constraints

- If `docs/README.md` already exists, review its contents and any uncommitted changes, then update only the parts that need updating
- Do not modify any other files
- Do not guess the purpose of any document you could not read
- Do not commit the changes or publish them externally

## Sample Output

The names and categories below are fictional examples of the format. Replace them with the actual files.

```md
## Planning Documents

- `release-plan.md`: A document outlining the release strategy
- `target-audience.md`: A document describing the intended users
```
````

A human should also compare the files named in the report with the actual files and review the diff. A reply such as “I checked” is insufficient on its own to establish that the task is complete.

<div class="page-break"></div>

## 13. Additional Symbols for Structuring Instructions to Generative AI

The following symbols can also make the structure of instructions clearer to generative AI.

A `:` pairs a label with its content, making it easy to express a related piece of information concisely.

```md
Goal: Summarize the key points in 3 lines
```

Use `"` or `"""` to enclose input or quoted text and show where it begins and ends.

```md
"""Summarize this text"""
```

Use `<...>` to create tag-like sections and distinguish instructions from input.

```md
<instructions>Summarize in 3 lines</instructions>
```

A `>` sets a quotation or supplementary note apart from the main text so readers can spot the reference material.

```md
> This paragraph is reference material
```

The `---` delimiters in YAML front matter group settings at the top of the document and separate metadata from the body.

```md
---
title: Sample Document
---
```

Use `[]()` to make a link explicit and specify its destination.

```md
[OpenAI](https://openai.com/)
```

Use `![]()` to embed an image so you can share it as a reference.

```md
![Overview diagram](images/overview.png)
```

Use `|` to create a table so items are easy to compare across rows and columns.

```md
| Item | Description |
| --- | --- |
| Goal | Summarize |
```

Use `*`, `_`, and `**` for emphasis to draw attention to specific words.

```md
**Important**
```

Too many symbols can make instructions harder to read, so use only those that serve your purpose.
