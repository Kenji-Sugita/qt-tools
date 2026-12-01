---
genpdf:
  format: slides
  title: Useful Prompts
  subtitle: Tips for getting better answers with short prompts
  author: SRA, Inc.
  date: 2026-05-03
  font_size: 20pt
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


<style>
body .cover .title { margin-top: 70px; font-size: 52px; }
body .cover .subtitle { font-size: 34px; margin-bottom: 18px; }
body { line-height: 1.35 !important; }
body h1 { line-height: 1.15; font-size: 1.67em; }
body h2 { font-size: 1.29em; line-height: 1.15; }
body p { margin-top: .18em; margin-bottom: .50em; }
body .slide-subtitle { font-size: 1.28em; margin-bottom: .65em; }
</style>

<!-- slide -->
<h1 align="center">Useful Prompts</h1>

---

Even with a short prompt, adding a little context about what you want can change the quality and safety of the answer.

<aside class="callout callout-note">
<strong>How to Use These Prompts</strong>
<p>When you paste a prompt, briefly add your goal, the files in scope, any constraints, and how to verify the result. This makes the response more reliable.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Prevent Execution</h1>

---

- State explicitly, “Show me what you propose to change and where, then wait for my reply.”
  `[Y/N]` alone leaves it unclear whether you want a proposal or want the work carried out.
  Show me only the proposed changes to this file. Wait for my reply before making any changes.
- “I'd like to do … . Show me just the approach first.”
- “Please don't change any files yet.”
- “Show me just the diff first.”

<aside class="callout callout-success">
<strong>Effect</strong>
<p>The instruction tells the assistant when to ask for confirmation. To restrict execution at the technical level, also check the read-only settings, approval settings, and permissions for external integrations. Confirm actions that Git cannot undo, such as sending a message, separately.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Narrow the Output</h1>

---

- “Give me just the conclusion first.”
- “Give me exactly three bullet points.”
- “List them in order of importance.”
- “Start with the key points, then give the reasons, and finish with the next steps.”

<aside class="callout callout-note">
<strong>When to Use It</strong>
<p>Use these at the start of research, a review, or a comparison to quickly get the information you need to make a decision.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Ask for an Evaluation</h1>

---

- “Evaluate what we created here.”
- “Review it with a critical eye.”
- “List points a beginner might misunderstand.”
- “List three weaknesses in this proposal.”

<aside class="callout callout-warning">
<strong>Caution</strong>
<p>Ask the reviewer to spell out problems, omissions, and risks alongside the strengths.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Ask for Alternatives</h1>

---

- “Give me three proposals that take completely different approaches.”
- “Give me a conservative option, a conventional option, and a bold option.”
- “Give me separate versions for beginners, practitioners, and decision-makers.”
- “Suggest options for different constraints as well.”
- “You can give me alternatives, but show me your top recommendation first.”

<aside class="callout callout-success">
<strong>Effect</strong>
<p>You get a wider range of options to compare and avoid comparing only similar proposals.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Support a Decision</h1>

---

- “Define the decision criteria first, then evaluate the proposal.”
- “List the reasons for and against adopting it.”
- “Separate what we need to decide now from what can wait.”
- “Also list what would happen if the assumptions no longer held.”

<aside class="callout callout-note">
<strong>When to Use It</strong>
<p>Use these when you want to compare options based on criteria, assumptions, and consequences rather than personal preference.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Make It Easier to Understand</h1>

---

- “Explain it at a level suited to a new hire rather than an elementary school student.”
- “Explain it without using analogies.”
- “How would you put it in a single phrase?”
- “Identify which technical terms to keep and which to replace.”

<aside class="callout callout-success">
<strong>Effect</strong>
<p>You can tailor the explanation to the reader without oversimplifying it.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Ask for a Rewrite</h1>

---

- “Make it shorter without changing the meaning.”
- “Cut this text to half its length without changing the meaning.”
- “Use fewer technical terms.”
- “Point out sentences that can be deleted.”
- “Give me 10 heading ideas and nothing else.”

<aside class="callout callout-note">
<strong>When to Use It</strong>
<p>These prompts adjust length, vocabulary, and structure. Compare the original and revised versions to verify that the meaning and conditions were preserved.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Set the Scope of Work</h1>

---

- “Work only on this file.”
- “Add headings only and leave the body text as it is.”
- “Preserve the existing notation.”
- “Don't touch unrelated files.”

<aside class="callout callout-warning">
<strong>Caution</strong>
<p>To avoid changes outside the scope of the task, specify both what is in scope and what must be left alone.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Check Before Starting</h1>

---

- “Clarify anything that's unclear before starting. Don't proceed on guesses.”
- “List what the changes will affect before making them.”
- “Distinguish verified facts from assumptions.”
- “Also explain how to roll back the changes if something goes wrong.”

<aside class="callout callout-note">
<strong>When to Use It</strong>
<p>Use these when you want to clarify missing assumptions, understand what will be affected, and know how to roll back before work starts.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Keep the Work Small</h1>

---

- “Make the smallest change that solves the problem.”
- “Follow the existing style.”
- “At the end, summarize the commands you ran and their results.”
- “Distinguish required changes from optional changes that could be made at the same time.”

<aside class="callout callout-success">
<strong>Effect</strong>
<p>This limits unnecessary changes and makes the results easier to review afterward.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Combining Prompts</h1>

---

```text
Work only on this file.
Don't change any files yet.
First, show me only the approach and a summary of the diff.
If there are no issues, ask for confirmation with [Y/N] and proceed only after I confirm.
```

<aside class="callout callout-success">
<strong>Key Point</strong>
<p>Specifying the scope, when to stop, and how to ask for confirmation makes unintended execution easier to prevent.</p>
</aside>

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">A Few Playful Prompts</h1>

---

- “Read this proposal as a reviewer who's deliberately looking for faults.”
- “Fix this explanation now so my future self won't get stuck.”
- “Rewrite this explanation so a busy manager can read it in 30 seconds.”
- “Give this proposal a name. Give me one serious option and one slightly weird option.”
- “Point out where readers might fall asleep while reading this explanation.”

<aside class="callout callout-note">
<strong>When to Use It</strong>
<p>Use these when a slight change in perspective could help you spot weaknesses, passages that are hard to read, or ideas that are hard to understand.</p>
</aside>
