---
genpdf:
  format: slides
  title: Managing Work Context with NEXT.md
  subtitle: |-
    Resuming work, recording decisions, and sharing context
  author: Kenji Sugita
  version: 1.0
  font_size: 20px
  page_numbers: true
  background:
    image: company-footer-logo-seminar-band.svg
    target: all
    size: 100%
    position: bottom center
    repeat: no-repeat
    opacity: 1.00
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.35em 0.55em"
    font_size: "0.86em"
    compact: true
    align: left
    header_align: center
    cell_align: left
---

<style>
body > table { display: table !important; table-layout: auto; width: calc(100% - 40mm) !important; }
body table td, body table th { overflow-wrap: anywhere; white-space: normal; }

body .cover .title { margin-top: 70px; font-size: 52px; }
body .cover .subtitle { font-size: 34px; margin-bottom: 18px; }
body { line-height: 1.25 !important; }
body h1 { line-height: 1.15; font-size: 1.67em; }
body h2 { font-size: 1.29em; line-height: 1.15; }
body p { margin-top: .18em; margin-bottom: .50em; }
body .slide-subtitle { font-size: 1.28em; margin-bottom: .65em; }
body { font-size: 17px !important; }
body > table td, body > table th { padding: 0.22em 0.48em !important; }
body > p { margin: .16em 20mm .44em !important; }
body > ul, body > ol { padding-bottom: .25em; }
</style>

<h1 align="center">2. Two Requests Are All You Need to Start</h1>
<p class="slide-subtitle">Read it when resuming work. Update it at a stopping point.</p>

<p style="margin-top: 0; margin-bottom: 32px; line-height: 1.6;"><strong>Record the state of the work and the decisions outside the conversation so you can resume or hand off the work.</strong></p>

<div style="margin-bottom: 32px;">
<p style="margin-top: 0; margin-bottom: 0; line-height: 1.5;"><strong>When resuming work</strong></p>
<h2 style="margin-top: 8px; margin-bottom: 0; line-height: 1.5;">“Please read NEXT.md.”</h2>
</div>

<div style="margin-bottom: 32px;">
<p style="margin-top: 0; margin-bottom: 0; line-height: 1.5;"><strong>At a stopping point or after an important decision</strong></p>
<h2 style="margin-top: 8px; margin-bottom: 0; line-height: 1.5;">“Please update NEXT.md.”</h2>
</div>

<p style="margin-top: 0; margin-bottom: 0; line-height: 1.6;">Today we’ll look at <strong>how these two requests let you continue your work, with examples of how to use them</strong>.</p>

<div class="page-break"></div>

<h1 align="center">3. How NEXT.md Came About</h1>
<p class="slide-subtitle">I wanted to keep working with AI across different hosts</p>

- **The first problem I ran into was working across different hosts.**
  I wanted to continue on another host the work I had been doing with AI on one host.
- **I recorded the state of the work in a file that could be shared across hosts.**
  This let the next AI see what was already done and what to do next.
- **The first version was a short note with four items (April 2026).**
  It started with “What to do next,” “Unfinished work,” “Files to work with,” and “Cautions.”

**The first instruction I gave the AI**

> NEXT.md is a template for saving context so you can resume the work next time. Please save the context.

**The current structure grew out of a problem I ran into in practice.**

<div class="page-break"></div>

<h1 align="center">4. Work Context</h1>
<p class="slide-subtitle">Work context and what to record so you can continue</p>

**Work context is the information you need to move work forward.**

| When you need the information | Examples |
| --- | --- |
| When asking AI to do a task | Goals, specifications, constraints, and what may be changed |
| When evaluating options or checking details during the work | The approach chosen and why, rejected alternatives, verification results, and unresolved issues |
| When continuing after an interruption or in another session | The current state, next steps, and decisions and cautions to carry forward |

Information that emerges during the work can also inform later decisions.

If the information you need fails to carry forward, you may have to repeat explanations or investigations, or you may proceed in a way that contradicts an earlier decision.

<div class="page-break"></div>

<h1 align="center">5. Introduction</h1>
<p class="slide-subtitle">Shared operating rules and three files for keeping records</p>

<p style="margin-top: 0; margin-bottom: 8px; line-height: 1.4;">Track four Markdown files in Git: shared rules at <code>~/AGENTS.next.md</code> and three records in each project.</p>

| File | Role and contents | Similar existing practice |
| --- | --- | --- |
| `AGENTS.next.md` | Rules for reading, updating, classifying, and protecting information | Shared from the home directory and tracked in Git |
| `NEXT.md` | Current state, next steps, and cautions for resuming work | `activeContext.md` in [Cline Memory Bank](https://cline.bot/blog/memory-bank-how-to-make-cline-an-ai-agent-that-never-forgets) |
| `DECISIONS.md` | Decisions and their rationale, plus specifications and constraints that still apply | [ADR (Architecture Decision Record)](https://adr.github.io/) or a decision log |
| `backlog.md` | Tasks to tackle later, problems, and items on hold | Backlog in [GitHub Issues / Projects](https://docs.github.com/en/issues/planning-and-tracking-with-projects/learning-about-projects/quickstart-for-projects) |

<p style="margin-top: 8px; margin-bottom: 8px; line-height: 1.4; font-size: 0.85em;">The default is <code>~/AGENTS.next.md</code>. If you put the rules elsewhere, update the reference in NEXT.md as shown later.</p>

<p style="margin-top: 6px; margin-bottom: 6px; line-height: 1.3;">Cline Memory Bank tracks work in progress, ADRs preserve design decisions and reasons, and GitHub backlogs track remaining work.</p>

<p style="margin-top: 6px; margin-bottom: 6px; line-height: 1.3;">Daily use and revisions produced this arrangement. NEXT.md, DECISIONS.md, and backlog.md serve comparable roles for work, decisions, and outstanding issues.</p>

<p style="margin-top: 6px; margin-bottom: 6px; line-height: 1.3;"><strong>Markdown records are independent of the AI agent.</strong> Another AI can take over if it can read and write the records and access the rules and references.</p>

<p style="margin-top: 6px; margin-bottom: 6px; line-height: 1.3;"><strong>Resume</strong> can recover recent discussion omitted from the files. Save lasting state, decisions, and constraints in the records.</p>

<div class="page-break"></div>

<h1 align="center">6. How NEXT.md Evolved</h1>
<p class="slide-subtitle">I asked AI to investigate failures and review the file, then used the results to improve it</p>

**When a handoff failed, I asked AI to investigate the cause and consider fixes. In September, I incorporated the results of an AI review of NEXT.md.**

- **Restore the template (early May).** Removed task-specific notes that had made their way into the template and distinguished the template for distribution from the notes used for actual work.
- **Limit the record to what you need to resume (May).** Added guidance on what to record so important details would stay visible amid a long work history.
- **Separate tasks to tackle later (May).** Moved long-term remaining work, problems, and items on hold to backlog.md.
- **Protect the rules at the top of the file (May).** An update request resulted in the rules at the top being deleted, so I added an instruction to keep them.
- **Protect decision rationale and constraints (July).** Clarified where to save decisions and how to protect information. Also added sections for “Current State” and “Related Files.”
- **Reference the shared rules from a separate file (August).** Changed each NEXT.md to direct the AI to read ~/AGENTS.next.md.
- **Incorporate the review findings (September).** Asked AI to review NEXT.md and improved seven aspects of what to record.

As I addressed problems that came up in practice and incorporated improvements from the AI review, the template evolved in ways I hadn’t anticipated.

The simple setup became a tool for AI-driven development as well as for resuming everyday tasks, recording decisions, and handing off work.

**I used it for six months, from April through September, and published it once I judged it stable.**

<div class="page-break"></div>

<h1 align="center">7. September Improvements: Seven Ways to Clarify What to Record</h1>
<p class="slide-subtitle">I asked AI to review NEXT.md and incorporated its feedback</p>

**These seven improvements came from the AI review. They were separate from the fixes for handoff failures.**

- **Clarify what to record.** Keep only as much history and as many verification details as the next session needs to make decisions.
- **Narrow down the next steps.** Aim for one or two. When work spans several topics, record the next action for each.
- **Sort unfinished work.** Put tasks for later in backlog.md and decisions or constraints in DECISIONS.md.
- **Explain why each file is listed.** Say why it needs to be checked or edited.
- **Make the cautions specific.** Record constraints, ways to prevent mistakes, pending approvals, and anything easy to break.
- **Explain what each reference is for.** Say what the reader should check in the document.
- **State what the template is for.** After copying it, replace the template text with the actual information needed to resume the work.

I kept the shared rules in place and introduced the changes gradually, using them in new files and incorporating them into existing files as opportunities to update them arose.

<div class="page-break"></div>

<h1 align="center">8. Introduction</h1>
<p class="slide-subtitle">Using resume and keeping important information for the long term</p>

Even when you use resume to continue a previous conversation, you still need a way to retain information you’ll need in the long term.

| Challenge | Information to keep |
| --- | --- |
| Compaction or summarization can leave decision rationale or constraints out of the context carried forward | The conclusion you adopted, along with its rationale and constraints |
| The information selected may differ from what matters to the user in the long term | Decisions that still apply and reasons for rejecting alternatives |
| Conversations also accumulate old instructions and intermediate proposals | The current state and the decisions that are still in effect |

<p style="margin-top: 8px; margin-bottom: 8px; line-height: 1.4;"><strong>Resume alone offers no guarantee that the reasons for rejecting an option will be consulted in the next session.</strong> Recording those reasons explicitly in a file and rereading them when you resume makes it easier to avoid proposing the same option again under the same assumptions.</p>

<p style="margin-top: 8px; margin-bottom: 8px; line-height: 1.4;">Compaction shortens the context the AI is currently using. Deleting saved history is a separate operation.</p>

**Information that existed only in the conversation may be impossible to recover from the compacted context.**
Rereading NEXT.md can only recover what was recorded there. Record important information at each stopping point.

**NEXT.md makes it easier to recover the state of the work and the intent behind it accurately.**
Even if compaction drops some information, you still have a record to consult. Keep it current by updating it at stopping points, and check it against the actual state of the work when you resume.


**When “Compacting context” appears, ask “Please read NEXT.md” before continuing the work.**
Reread the current state, decisions, and constraints to reestablish the work context after compaction.

<div class="page-break"></div>

<h1 align="center">9. Introduction</h1>
<p class="slide-subtitle">When resume fails and how to hand off work across environments and team members</p>

| Situation | Challenges when relying solely on session resumption |
| --- | --- |
| Continuing on another host or with another AI | You need a way to sync or migrate the history, or to pass along the information needed to continue |
| Handing off to another team member | You need to determine whether the history can be shared and organize what the recipient should read |
| resume fails | A bug or similar issue can prevent you from opening the previous session even if the history is still available |
| The source files changed after the conversation was interrupted | Check whether the actual files match the state described in the conversation |

There have been several reports of users being unable to reopen a session with resume. **Here is one example.**

**Example report: Codex CLI 0.147.0 (August 10, 2026)**

One user reported that the history file was still there, but the `list_turns is not supported yet` error prevented them from resuming.
[Source: OpenAI public issue #37754](https://github.com/openai/codex/issues/37754) (A user report for a specific version. The frequency is unknown.)

**Recording the necessary information in NEXT.md, DECISIONS.md, and backlog.md gives you a starting point for continuing in a new session even if you cannot open the original conversation.**

Whether you use resume or NEXT.md, check the actual files and the Git diff when you pick up the work.

<div class="page-break"></div>

<h1 align="center">10. Resuming Work</h1>
<p class="slide-subtitle">Challenges when picking up work in another session</p>

**Example: You get partway through preparing the seminar materials and continue the next day in a new AI session**

| What you want to know when resuming | What the existence of the files alone cannot tell you |
| --- | --- |
| How much is finished | Whether only the outline is ready or the slide content and PDF have also been checked |
| What to do next | Whether to prioritize revisions or start the next chapter |
| What to watch for | What may be changed and what timing issues remain |
| Which materials to consult | Where to find the latest outline and the user guide it was based on |

When you ask, “Please pick up where we left off,” provide a record that shows where to pick up.

**Compaction is only one reason information can become inaccessible or fail to make it into an answer.**

- **Moving to a new conversation**: The full text of the previous conversation may not carry over as it was.
- **Incomplete reads**: Output from a long file or search results may be truncated, so the AI may only have read part of it in the first place.
- **Oversights or errors in judgment**: Even when information remains in context, the AI may overlook a condition or misjudge its importance. The information is still there, but the AI has failed to use it properly.

<div class="page-break"></div>

<h1 align="center">11. Resuming Work</h1>
<p class="slide-subtitle">Recording the current state and next action in NEXT.md</p>

**Example entries: Pausing work on the seminar materials**

| NEXT.md field | Example entry |
| --- | --- |
| Current state | Created five slides covering the introduction and work context. Verified that the PDF displays correctly |
| Next action | Create the slides for Chapter 1, “Resuming Work” |
| Unfinished work | Still adjusting the overall timing. Check whether everything fits into the one-hour slot |
| Files to edit and why | `seminar_slides.en.md`: Create Chapter 1 |
| Same as above | `seminar_slides_outline.md`: Align the headings and timing |
| Notes | Constraint: Do not assume attendance at the previous seminar. Safeguard: Keep the original materials unchanged. Pending approval: Check before changing the structure |
| Related files and their roles | `seminar_slides_outline.md`: Overall structure and timing. User guide: Official operating procedures |

**Record how to handle the files as needed.**
This includes each file’s role, the relationship between originals and generated files, the steps for updating, generating, and distributing files, and what must be kept unchanged.
For example, after editing the Markdown source, regenerate and check the PDF, then copy it to the distribution location.

Record the rationale for decisions and any ongoing operating constraints in `DECISIONS.md`. Keep tasks you will not start right away in `backlog.md`, and consult these files as needed.

<div class="page-break"></div>

<h1 align="center">12. Resuming Work</h1>
<p class="slide-subtitle">Demo: Handing off the Qt working repository to a new AI</p>

**Clone the actual Qt working repository into a new workspace.**

`git clone pc3565:/usr/local/repo/qt`

The demo uses real work on technical documentation, FAQs, email newsletters, and website updates.
The shared rules are already in place on the machine. Have the new AI read the cloned records without giving it the previous conversation.

| Situation | Prompt for the AI |
| --- | --- |
| Ask how the work is organized | “Please explain the workflow for the Qt work.” |
| Ask about checks and precautions when resuming | “When resuming work in this repository,<br>please explain what to check first and what precautions to follow when making changes.<br>Also identify the files that support your answer.” |
| Ask what the explanation was based on | “You were able to explain this because NEXT.md is there, right?” |

**Check whether the AI can distinguish originals from generated files, explain the update and publication procedures, and identify the constraints it must follow.**

Compare the answer with the NEXT.md, DECISIONS.md, and relevant README files that the AI consulted.
This example uses NEXT.md as the starting point for handing off the workflow and decisions to another AI or team member.

<div class="page-break"></div>

<h1 align="center">13. Resuming Work</h1>
<p class="slide-subtitle">Checking the records against the actual state of the work when resuming</p>

**When resuming, the AI compares the records with the actual state of the work.**

| What the AI checks | What to look for |
| --- | --- |
| Work records | The goal, what is complete, the next action, and precautions |
| Actual files and Git diff | What changed after the interruption and whether the records still match |
| Verification records | What was created and how far verification went |
| Open items | What still needs a decision and what to check |

**Example: Even if the record says “PDF checked,” check it again if the source has changed since then.**

If a person has doubts about the AI’s report, they check the relevant records or the actual files.

<div class="page-break"></div>

<h1 align="center">14. Recording Decisions and Their Rationale</h1>
<p class="slide-subtitle">What the next AI can learn from the rationale behind decisions</p>

Even without NEXT.md, you can recover some information from the original materials, working files, and Git history.

**What is hard to recover is “why we’re doing it this way” and “what we’re avoiding” when those points were communicated only in conversation.**
When information is kept only in a conversation, it can be difficult to recover the background and intent once they are lost.

The work management files, with NEXT.md as the starting point, provide a way to preserve that information. Save decisions that still apply and their rationale in DECISIONS.md.

**The recorded rationale helps guide the next round of work.**

| What the record tells you | How it helps with the next round of work |
| --- | --- |
| The purpose and assumptions behind the chosen approach | You can continue in line with the original intent |
| Rejected alternatives and why they were rejected | You can avoid proposing them again under the same assumptions |
| Conditions for reconsidering | You can revisit the decision when the assumptions change |

The next page shows specific entries to keep in DECISIONS.md.

<div class="page-break"></div>

<h1 align="center">15. Recording Decisions and Their Rationale</h1>
<p class="slide-subtitle">Decisions and rationale to record in DECISIONS.md</p>

**Example of recording an adopted decision: Materials for this seminar**

| Item | Example entry |
| --- | --- |
| Chosen approach and rationale | Use the same structure as last time. Having used the structure once makes preparation easier |
| Out of scope and why | The organizers will write the announcement, so we will leave that to them |

**Example of recording a rejected alternative: A data processing tool (fictional example for illustration)**

| Item | Example entry |
| --- | --- |
| Rejected alternative and rationale | Process the data using an external service. Rejected because confidential data cannot be sent externally |
| Conditions for reconsidering | Reconsider whether the service can be used if the restriction on external transfers changes |

**Record rejected alternatives and the reasons for rejecting them so they are not proposed again under the same assumptions.**

<div class="page-break"></div>

<h1 align="center">16. Recording Decisions and Their Rationale</h1>
<p class="slide-subtitle">Where to record decisions and tasks you will not start right away next time</p>

| Example information to record | Where to save it | Why it belongs there |
| --- | --- | --- |
| Why we are using the same structure for the materials as last time | `DECISIONS.md` | The decision still applies to future work |
| The demo topic is undecided. Compare the preparation time for each candidate before deciding | `DECISIONS.md` | The decision depends on information that still needs to be checked |
| Write instructions after the slide structure is finalized | `backlog.md` | This is remaining work that will not start right away next time |
| Create the Chapter 2 slides next time | `NEXT.md` | This information is directly needed to resume work next time |

Distinguish between **a decision that is still pending and work that has been deferred**.

When you decide to tackle a task from backlog.md in the next session, move the information needed to get started into NEXT.md or add a reference there.

<div class="page-break"></div>

<h1 align="center">17. Recording Decisions and Their Rationale</h1>
<p class="slide-subtitle">Example of using recorded decisions in the next session</p>

**Example: In the next session, you ask, “Please continue preparing the materials.”**

| Situation | How to use the recorded decision |
| --- | --- |
| The assumptions still hold | Use the previous structure for the materials, leave the announcement to the organizers, and continue creating the slides |
| The organizers requested materials in a different format | Identify how the request differs from the assumptions behind the earlier decision and check with the user whether a change is needed |
| The approach changed | Record the new decision, the reason for the change, the date, and how to treat the previous approach |

The decision record reduces repeated deliberation and helps you **revisit decisions when the assumptions change**.

<div class="page-break"></div>

<h1 align="center">18. Handing Work Off to Someone Else</h1>
<p class="slide-subtitle">Passing on the state of the work and the background to decisions</p>

**Example: Handing off preparation of these seminar materials to another team member**

| What to pass on | What the recipient can learn |
| --- | --- |
| Source, PDF, and outline | What the deliverables contain and how the materials are organized |
| NEXT.md | What has been created, what has been checked, and what to check or adjust next |
| DECISIONS.md | The intended audience, the reasons for the structure, and why we are leaving the announcement to the organizers |
| backlog.md | Remaining tasks, including checks before the seminar and instructions to write later |

The recipient can also ask the AI **“Please read NEXT.md”** to get up to speed.

<div class="page-break"></div>

<h1 align="center">19. Handing Work Over to Others</h1>
<p class="slide-subtitle">Design decisions and open issues to communicate when distributing source code</p>

**Example use: Include a record of how the work came together alongside the source code**

| Example of a record to include | What the recipient can learn |
| --- | --- |
| Process data locally without using external services so that confidential data stays local | Why this processing method was chosen and what constraints apply |
| The proposal to use an external service was rejected because of the constraint above | Which proposal need not be raised again while the same constraint applies |
| Performance on large datasets has not been evaluated. Include a reference to the evaluation conditions and procedure | What has been verified and what remains to be done |
| Document the scope of the current implementation and the next steps | Where to start when making changes or running an evaluation |

This records **the decisions and constraints that shaped the work**, which can be difficult to infer from the code alone.

<div class="page-break"></div>

<h1 align="center">20. Handing Work Over to Others</h1>
<p class="slide-subtitle">The roles of handoff records, the README, and design documents</p>

| Document | Main purpose |
| --- | --- |
| README and user guide | What the project can do and how to install, build, and use it |
| Specifications and design documents | Requirements, structure, and interfaces |
| NEXT.md | Work status for the distributed version, next steps, and notes for resuming |
| DECISIONS.md | What was accepted or rejected and why, and which constraints still apply |
| backlog.md | Remaining work, issues, and deferred items that will not be tackled immediately next time |

**Refer to the authoritative source** for detailed specifications and verification records to reduce the risk of missing updates in duplicated material.

<div class="page-break"></div>

<h1 align="center">21. Keeping Track of All Your Work</h1>
<p class="slide-subtitle">Choose a task in todo.txt and pick it up with NEXT.md</p>

**NEXT.md records an individual task. `~/todo.txt` is a simple list that gives you an overview of all your work.**

| What to record in todo.txt | How to use it |
| --- | --- |
| Task name and priority | See what is on your list and choose what to work on next |
| Status and next check | See which tasks are in progress, pending, awaiting confirmation, and so on |
| Task location | Find the NEXT.md for that task |

**Example entries (one possible format, with the highest-priority tasks first)**

```text
1. [In progress] Seminar: Do a full run-through and check the timing (location: ~/prj/ai/next.md-seminar/)
2. [Awaiting confirmation] Qt materials: Confirm what to update next (location: ~/prj/qt/)
```

1. Choose a task from the list and go to its location.
2. Ask the AI **“Please read NEXT.md”**, then check the record against the actual state and resume work.
3. At a stopping point, update NEXT.md and review the status and priority in todo.txt as needed.

See the individual task records for the detailed history and decisions. **The two files do not sync automatically.**<br>
Integration between NEXT.md and existing task and schedule management is also being designed (**the integration has not been implemented**).

<div class="page-break"></div>

<h1 align="center">22. Handing Work Over to Others</h1>
<p class="slide-subtitle">Checking that the recipient can use the records</p>

| What to check before handoff | Specific checks |
| --- | --- |
| Whether the deliverables and records match | Do they reflect the same version? Is it clear what was created and how much was verified? |
| Whether references can be opened | Are there absolute paths that work only on your PC or references to documents the recipient cannot read? |
| Whether the contents can be shared | Do they include information the recipient cannot be given, such as internal-only information or credentials? |
| Whether the shared operating rules can be used | Did you include AGENTS.next.md and explain how to place it at `~/AGENTS.next.md` on each host? |

Hand over the three work management files with the project. Review any existing shared operating rules before putting the file in place, and get permission before overwriting them.

Check whether the recipient can **understand the current state and the reasons behind the decisions without opening the original conversation**.

<div class="page-break"></div>

<h1 align="center">23. Setup and Day-to-Day Use</h1>
<p class="slide-subtitle">Where to put the shared operating rules and the three files</p>

Get the templates from the [templates and user guide](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/README.en.md) and place the files as shown below.

| Location | File | Role |
| --- | --- | --- |
| Home directory on each host | `~/AGENTS.next.md` | Shared rules for reading, updating, and protecting files across projects |
| Target project | `NEXT.md` | Current state and next step. The entry point for consulting the shared operating rules |
| Target project | `DECISIONS.md` | Decisions that still apply and the reasons behind them |
| Target project | `backlog.md` | Issues that will not be tackled immediately next time |

In the copied files, **replace the example entries with the actual work status and next step.**

Introduce the files gradually as opportunities to update arise, without overwriting existing files. There is no bulk migration.

At the top of NEXT.md, an instruction tells the AI to **read the shared operating rules first**. If the rules cannot be found, the AI **checks with the user before reorganizing or deleting anything**. The rules at the top of the file stay in place unless the user explicitly instructs the AI to change them.

<div class="page-break"></div>

<h1 align="center">24. Setup and Day-to-Day Use</h1>
<p class="slide-subtitle">Where to store information and how to reference it</p>

| Information produced during work | Where to store it |
| --- | --- |
| Status, tasks, and notes directly needed to resume work next time | NEXT.md |
| Remaining work, issues, and deferred items that will not be tackled immediately next time | backlog.md |
| Decisions, reasons, specifications, and constraints that still apply, along with open issues that require a decision | DECISIONS.md |
| History of completed work and long verification logs | CHANGELOG, dedicated verification records, identifiable Git commits, and so on |

**Reference the file where the details are stored to avoid duplicating them across multiple files.**

**As a guideline, keep dated work records for the last five actual workdays or until the current topic is complete.**
An actual workday is a day when you worked, made a decision, ran a verification, or made a commit. A count of sessions or calendar days alone does not determine the cutoff.

<div class="page-break"></div>

<h1 align="center">25. Setup and Day-to-Day Use</h1>
<p class="slide-subtitle">Example requests for updating and resuming work, and how the AI handles them</p>

**At each stopping point, ask the AI “Please update NEXT.md.”**
When you finish a phase of implementation, investigation, or verification, or after an important decision, record the current state, next steps, and reasons for decisions.

**The AI may be unable to predict exactly when context compaction will occur.**
A long conversation or a large amount of material loaded into context can be a sign, but the AI may not always know the remaining capacity or the conditions that trigger compaction. Record the information without waiting for compaction to be imminent.

| When | What to ask the AI |
| --- | --- |
| The first time, when pausing or completing work, or when the focus of the work changes | “Please update NEXT.md” |
| When resuming work or after Compacting context occurs | “Please read NEXT.md” |
| When requesting an update and a commit together | “Please update NEXT.md and commit it along with the necessary files” |

If the AI says “Recording what we did this time in NEXT.md or the related files will make it easier to resume next time,” **ask “Please update NEXT.md.” The suggestion alone does not trigger an automatic update.**
This reminder is already included in the shared rules and the distribution ZIP. Ask for an update at a stopping point even if you do not get a reminder.

- When updating, the AI checks the relevant materials and diffs, updates the three files as needed, and reports the result.
- When reading, the AI uses the shared operating rules and the three files to understand the current state. A request to read alone makes no changes.

If you have questions about the AI’s report, check the records or the actual files. **If you want a commit, request it explicitly.**

<div class="page-break"></div>

<h1 align="center">26. Setup and Day-to-Day Use</h1>
<p class="slide-subtitle">Sharing through Git and cleaning up old records</p>

| Item | How to share or organize it |
| --- | --- |
| Deliverables and the three work management files | Track changes in Git and make them available to retrieve from another host |
| Shared operating rules in AGENTS.next.md | Put the same contents in the home directory on each host |
| Lengthy records of completed work | Keep them traceable through documentation or related commits when cleaning up |
| Decisions, reasons, and constraints that still apply | Keep them in DECISIONS.md or a similar file. Age alone is no reason to remove them |

- The retention guideline applies **only to dated work records**. It does not apply to specifications or decisions that still hold, reasons for rejecting proposals, or constraints that still apply.
- Before deleting history or verification logs, check that the same information has been saved in documentation or in an identifiable commit.
- Before deleting a section, multiple items, design decisions, or reasons for rejecting proposals, or before making a major restructuring, **identify what will change, why, and where the information will be kept, and obtain approval in advance**.

Git does not automatically synchronize the shared rules in home directories or the working environments.

<div class="page-break"></div>

<h1 align="center">27. Summary</h1>
<p class="slide-subtitle">What to record so work can continue</p>

| Goal | What to record |
| --- | --- |
| Resume work | Current state, next steps, and notes for resuming |
| Keep a record of decisions and reasons | Reasons for accepting or rejecting proposals, constraints, and conditions for reconsidering |
| Hand work over to others | The work status corresponding to the deliverables and the background behind them |

**You can also improve how you work by asking the AI to investigate the causes of problems or review your work.**

Once the shared operating rules and the three files are in place, **the two requests shown at the beginning are all you need to get started.**

- When resuming work, ask **“Please read NEXT.md.”**
- At a stopping point, ask **“Please update NEXT.md.”**

<div class="page-break"></div>

<h1 align="center">28. Future Work</h1>
<p class="slide-subtitle">Merging changes and handling unresolved problems</p>

- **Standard merge.** Whether you work alone or with others, the merge is complete once the resulting contents are consistent.
- **My experience.** Working alone across multiple hosts, I have been able to have the AI merge many of my changes.
- **Proposed procedure when problems remain.** If conflicts or disagreements about decisions remain, gather the diffs and supporting evidence, and have one person responsible for integration compare them against the latest state. Leave conflicting decisions open.
- **Small-scale experiment.** We tried this additional procedure on seven fixed cases and confirmed that work was preserved and decisions could be left pending.
- **Next steps.** The effectiveness of the additional procedure in actual collaborative work, what it may miss, and how much effort it takes have yet to be evaluated. We will examine these in future work.

**Check both for Git conflicts and for consistency in the merged contents.**

[Supplementary material: Concurrent updates to NEXT.md (18 pages)](https://github.com/Kenji-Sugita/qt-tools/blob/main/docs/seminars/next-md/next-md-concurrency-slides.en.pdf)

<div class="page-break"></div>

<h1 align="center">29. Q&A and Discussion</h1>
<p class="slide-subtitle">How to use this in your own work</p>

- In your day-to-day work, when do you find yourself explaining the same things again or revisiting the same decisions?
- What would you want to leave behind when handing work over to another AI or another person?
- How could you use this alongside your current README files and design records?

[Templates and Usage Guide](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/README.en.md)

https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/README.en.md

Try it on a project you know well.
