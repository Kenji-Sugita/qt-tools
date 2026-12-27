---
genpdf:
  format: book
  title: Work Context Management and NEXT.md
  subtitle: Slide Guide
  author: Kenji Sugita
  version: 1.1
  date: 2026-12-27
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

<style>
body { line-height: 1.4 !important; }
body p { margin: 0.2em 0 0.55em !important; }
body h1, body h2, body h3 { padding: 0.38em 0 0.18em; line-height: 1.2; }
body > table { display: table; width: 100%; table-layout: auto; }
body table td, body table th { overflow-wrap: anywhere; }
</style>

# About This Guide

This guide is a companion for revisiting the slides from the seminar “Work Context Management and NEXT.md.” It provides background omitted from the slides, explains how to read the tables, and shows how the slides relate to one another. You can use it without having attended the previous seminar.

“PDF Page N” refers to the page number in the main slide deck, [main slide deck (PDF)](https://github.com/Kenji-Sugita/qt-tools/blob/main/docs/seminars/next-md/seminar_slides.en.pdf). This guide covers all 29 pages of Version 1.1 of that deck. The guide’s own PDF uses a separate set of page numbers. Some examples show what a record might look like while the materials are still being prepared, and others are fictional. Neither kind should be taken as a report of current preparations or actual implementation results.

This guide serves as a companion to the slides. For the official procedures for setup, updates, and organizing records, see the README included in the distribution, `AGENTS.next.md`, and the [Work Context Management User Guide](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/USER_GUIDE.en.md). The notes for PDF page 25 cover a notice encouraging updates and precautions for use.

## Overview

The workflow centers on two requests: “Please read NEXT.md” and “Please update NEXT.md.” The slide deck begins with these requests, then explains how the workflow works and shows examples of how to use it.

The workflow grew out of a practical need to continue working with AI across different hosts. The presenter used short notes to keep track of work and asked AI to investigate problems and review the workflow. Those investigations and reviews helped refine where information is stored and how it is updated.

After explaining how the workflow originated and evolved, the deck shows how to use it to:

- Record where work stands and what to do next so it can resume in a new session.
- Record which options were accepted or rejected and why, then use those records to inform later decisions.
- Hand over deliverables and records so another AI or person can understand the background and constraints.

The deck closes by explaining where to put the files, what to ask the AI to do in everyday use, and how to organize records. It also introduces an open issue for collaborative work: simultaneous updates.

<div class="page-break"></div>

# Slide-by-Slide Guide

## PDF Page 1: Title Slide

The subtitle, “Resuming Work, Preserving Decisions, and Sharing Context,” states the goals of the slide deck. Here, work context means the information needed to carry the work forward. It includes the objective and specifications, the current state, the reasons for decisions, constraints, and open issues.

The workflow captures relevant information from conversations in project files so it can be reread when work resumes. It offers no guarantee that an AI conversation can be reproduced in full or that the AI will always make the right decisions.

## PDF Page 2: Two Requests Are All You Need to Get Started

In everyday use, ask the AI to “Please read NEXT.md” when resuming work and to “Please update NEXT.md” at a stopping point or after an important decision. Start with an update request the first time, too. The later slides explain how these two requests help you keep working and show ways to use them.

The workflow requires an AI environment that can read and write the relevant files, with the shared rules and work management files in place. Later slides explain when to read or update the records, how to check them against the actual state of the work, and how to use todo.txt to choose a task.

## PDF Page 3: How NEXT.md Came About

The presenter wanted to continue on one host the work he had been doing with AI on another. He began saving the state of the work in a file so the next AI could see where things stood. The first version, from April 2026, had four sections: “What to Do Next,” “Unfinished Work,” “Files to Touch,” and “Precautions.”

Early requests spelled out what the template was for and how to save the context. The short requests used today, “Please update NEXT.md” and “Please read NEXT.md,” became possible after the rules to read and the locations for saving information were documented. The structure took shape over time as the presenter addressed problems that came up in practice.

## PDF Page 4: Work Context and What to Record to Keep Work Going

The table groups the information needed when starting work, evaluating options, and resuming work. The initial objective, specifications, and scope for changes all inform later decisions, as do approaches chosen along the way, rejected options, and verification results.

A finished deliverable may reveal little about the intent behind it. Recording what is complete, what still needs verification, and which decisions should carry forward gives the next AI or person a starting point. People can also use the records to review their own work.

<div class="page-break"></div>

## PDF Page 5: Shared Workflow Rules and Three Files for Storing Information

NEXT.md is a Markdown record that works independently of any particular AI agent. You can hand work over to a different kind of AI as long as it can read and write the work records and access the shared rules and their references. How you get the AI to read the files and configure its operations varies by environment. Identical responses and actions are not guaranteed.

<p style="font-size: 0.95em; line-height: 1.5; margin-top: 8px; margin-bottom: 8px;">All four files are managed with Git. By default, projects share the rules by referencing <code>~/AGENTS.next.md</code>, which defines how to read, update, route, and protect information. Later slides explain how to place the shared rules elsewhere and change the references in NEXT.md. Each project contains <code>NEXT.md</code> (current state), <code>DECISIONS.md</code> (decisions and their rationale), and <code>backlog.md</code> (tasks for later).</p>

The column with existing examples shows similarities in purpose. Cline Memory Bank tracks work state, ADRs capture decisions and their rationale, and GitHub backlogs track remaining work. These parallels imply neither that the workflow was modeled on those examples nor that a comparative study demonstrated its effectiveness.

Start a new session and ask the AI to read NEXT.md. If a crash left a decision unrecorded, use resume to check the earlier discussion. Verify the details against the files and record them before starting fresh.

## PDF Page 6: How NEXT.md Evolved into Its Current Form

The list shows the seven stages after the first version. May brought the restoration of the template, a narrower scope for what to record, a separate place for future tasks, and protection for the rules at the top of the file. July added protection for decisions, August introduced an external reference to the shared rules, and September incorporated review feedback. The dates indicate when the template changed. The rules in the home directory may have been created on a different date.

Protection for the rules at the top of the file came from the presenter’s experience of having those rules deleted in response to an update request. The seven September changes came from feedback in an AI review. The changes therefore had several origins, only some of which involved handoff failures.

The presenter used the workflow for six months, from April through September, and published it after successive improvements led him to judge it stable. That judgment reflects his own experience using the workflow. Success rates for other users or environments were not measured.

## PDF Page 7: September Improvements That Clarified Seven Parts of the Template

The seven items on this slide are counted separately from the seven stages on the previous slide. In response to the September 2026 AI review, the presenter clarified what to record, what to do next, how to classify unfinished work, why each file would be touched, what precautions to note, what each reference is for, and what to replace after copying the template.

“Files to Touch and Why” identifies files to check or edit in the next session. “References and Their Roles” points to documents that inform decisions. Long-term tasks and decisions that should carry forward each have their own place, so NEXT.md only needs the unfinished work relevant to resuming.

The shared rules stayed in place. The changes were rolled out gradually to new files and to existing files as opportunities to update them arose.

<div class="page-break"></div>

## PDF Page 8: Resume and Long-Term Storage of Important Information

This slide distinguishes the context the AI is currently using from the original conversation history that was saved. When compaction or summarization shortens the context passed to the next step, reasons and constraints that existed only in the conversation may be impossible to recover from the compacted context. The original saved history may still exist, and other sources may still allow recovery.

Saving information in NEXT.md or similar files gives the AI a source it can reread after compaction. Rereading can only recover information that was recorded. Update the records at stopping points and check them against the actual state of the work when you resume.

Asking “Please read NEXT.md” after “Compacting context” prompts the AI to check the current state, decisions, and constraints again using the shared rules and the three work management files. If the same mistake recurs, check the records and start a new session.

## PDF Page 9: Resume Failures and Handoffs Across Environments or People

The table covers environment changes, sharing with another person, resume failures, and changes to source files after an interruption. Resuming on another host or sharing a conversation may be possible, depending on the tool. Each tool has its own requirements for syncing, migration, and organizing the information.

The slide cites a public report about Codex CLI 0.147.0. Resume can fail with `list_turns is not supported yet` even when the history is still available. The source is [Issue #37754](https://github.com/openai/codex/issues/37754). This is a user report about a specific version. It establishes neither how often the issue occurs, whether it reproduces in every environment, nor the status of the current version.

The records help pass essential information to a new session even when the original conversation cannot be opened. Their role is to support the handoff. Repairing resume or fully restoring the conversation is outside that scope. Check the actual files and Git diffs as well to catch changes made after the records were saved.

## PDF Page 10: Problems When Resuming Work in Another Session

This example shows what happens when work on the seminar materials continues the following day. The filenames alone cannot tell you whether the work stopped at drafting headings or progressed to checking the rendered PDF, or whether the next step is to make revisions or create another chapter. The example shows why it helps to record where things stand and what needs to be decided next.

Several other problems can arise alongside compaction. A new conversation may receive only part of the previous conversation. Long files or search results may be truncated as they are read. The AI may overlook a condition that is present in its context. In the last case, the information is still available, but the AI fails to use it. Saving information in a file is only one step. The AI still needs to read the relevant passage and apply it correctly.

<div class="page-break"></div>

## PDF Page 11: Recording the Current State and the Next Step in NEXT.md

The table shows an example from midway through preparation and reflects the state of the materials at that point. The completed deck has 29 slides. In the current-state section, record what you created and what you checked, then specify the next task. For files to touch, explain why. Under precautions, include constraints, steps to prevent mistakes, and approvals you are waiting for. For related documents, include why you would consult each one.

You can also record how files should be handled, including which files are authoritative sources and which are generated, the order for updating, generating, and distributing them, and what must remain untouched. You can specify what to record on the spot, for example, “Please record that this PDF should be regenerated from the source manuscript without editing the PDF directly.” Put procedures needed immediately next time in NEXT.md. Put ongoing rules for handling files and the reasons behind them in DECISIONS.md.

People can also read the records to check open issues, areas still to be verified, and changes to assumptions. Leave references that lead to the authoritative source so there is no need to duplicate the detailed history.

## PDF Page 12: Demo: Handing a Qt Work Repository Over to a New AI

The demo checks out a real Qt work repository in a new location and asks an AI that has no access to the previous conversation to explain the workflow. The shared rules are already installed on the machine. A Git clone alone does not bring over the rules in the home directory or set up the external environment. The hostname and checkout destination on the slide are examples from the presenter’s setup.

The demo asks three questions. How does the workflow operate? What should be checked when resuming, what precautions apply when making changes, and which files support those answers? Was the AI able to explain the workflow using NEXT.md? Pick one point from the answer, such as the distinction between source files and generated files or the update procedure, and verify it against the document the AI actually consulted. A plausible answer alone is insufficient evidence of success. If the AI read only the README, credit the README for the answer.

The demo checks whether the workflow can be explained from the deliverables and records. Its scope excludes carrying out tasks such as operating the CMS or sending email, as well as demonstrating a complete handoff to another person. If the demo switches to a previously checked-out copy or a saved answer, say so explicitly.

## PDF Page 13: Checking the Records Against the Actual State When Resuming

Just as the previous slide checked the workflow explanation against its source documents, check the records against the current state whenever you resume. The AI checks where work stands, the actual files and Git diffs, what has been verified, and which points require a decision.

A record that says “PDF checked” applies only to the state at the time of the check. If the source manuscript has since changed, the earlier record does not establish that the current PDF was checked. Distinguish what was created from what was verified, and consider when the entry was made. If a person has questions about the AI’s report, they can look at the relevant portions of the diff.

<div class="page-break"></div>

## PDF Page 14: What the Next AI Can Learn from Recorded Decision Rationale

Some information remains available in the original materials, work files, and Git history even without NEXT.md. What is harder to recover is the background or the reasoning behind scope exclusions when those were conveyed only in conversation.

Keeping decisions that still apply and their rationale in DECISIONS.md makes it possible to use the goals behind the chosen approach, the reasons for rejecting alternatives, and the conditions for reconsidering them in later work. If the assumptions still hold, the record can save you from repeating the same deliberation. If they change, the record helps you decide what to revisit.

## PDF Page 15: Recording Decisions and Their Rationale in DECISIONS.md

The upper table gives real examples from this seminar. It explains why the materials follow an existing structure and why the announcement written by the organizer is out of scope. Record what you decided to do, what you decided to leave out, and why.

The lower table describes a fictional data processing tool. It rules out an external service because of restrictions on sending confidential data outside the organization and specifies when to reconsider if those restrictions change. Recording a rejection helps prevent the same option from being proposed again under the same conditions. When conditions change, the record lets you revisit the decision and explain why.

## PDF Page 16: Distinguishing Decisions from Tasks You Will Start Later

Ask whether a point still needs a decision, whether the work is already defined but deferred, or whether it needs to start as soon as work resumes. Keep decisions, their rationale, and supporting information in DECISIONS.md. Keep tasks you will not start right away in backlog.md. Keep information directly needed to resume work in NEXT.md.

“The demo topic is undecided” and “Draft Chapter 2 next time” are examples of how to classify entries. They do not imply that the actual demo is undecided or the materials are unfinished. Once you decide to start a backlog item, move the information you need into NEXT.md or link to it there. If detailed research notes are still needed, keep them in their original location to avoid duplication.

<div class="page-break"></div>

## PDF Page 17: Using a Recorded Decision in Later Work

When using a recorded decision, check whether the original assumptions still hold. If the assumptions behind the structure of the materials are the same, proceed with that approach. If the organizer requests a different format, identify what has changed and determine whether the approach needs to change.

If the approach changes, record the new decision, why it changed, the date or relevant commit, and how to treat the previous decision. Keep a traceable record of what changed and why so the next AI or person can tell which decision applies in each situation.

## PDF Page 18: Handing Over the Current State of the Work and the Reasons Behind Decisions

This example shows how to hand over preparation of the seminar materials to another person. The deliverables and draft headings provide an overview. NEXT.md shows what has been created and checked, along with what to check next. DECISIONS.md explains the choice of audience and approach. backlog.md lists items such as checks to perform before the seminar.

The table shows how responsibilities are divided at the current stage of preparation. The speaker script is complete. Timing the full presentation and performing the checks before the seminar are separate tasks. The status of materials to be created later, such as the guide to the slides, will change as the records are updated.

The recipient can also read the documents directly. With an AI that can work with files and access to the shared rules, the recipient can ask, “Please read NEXT.md,” to get up to speed. Use the records as handover materials to supplement verbal explanations and questions.

## PDF Page 19: Sharing Design Decisions and Open Issues with Source Code

This page introduces an extension of the basic workflow in which source code is delivered together with records explaining how it came to be. The table is a fictional example and does not report results from an implemented product.

The code may show how processing works, but it can be harder to tell why that approach was chosen, which alternatives were considered and rejected, and what remains unverified. Recording why local processing was chosen and which constraints ruled out an external service makes that context available when the code is revised. If performance on large datasets has yet to be evaluated, record that fact and point to the evaluation conditions and procedure.

Provide the status corresponding to the distributed version and the information needed for future decisions. There is no need for a record that reproduces every conversation or every step of the work. Before distributing the materials, confirm what has and has not been verified and what information can be disclosed to the recipient.

<div class="page-break"></div>

## PDF Page 20: The Roles of Distribution Records, the README, and Design Documents

The README and user guides explain how to install, build, and use the product. Specifications and design documents describe the required behavior and structure. The work management files describe where that version stands, why decisions were made, and what work remains. They are not intended to replace all existing documentation.

Choose an authoritative location for formal specifications and detailed verification results, and link to it from the work management files. Keeping the details in one place reduces inconsistencies caused by updating only one copy. The recipient must also be able to open the authoritative record.

<div class="page-break"></div>

## PDF Page 21: Keeping Track of All Your Work with todo.txt and NEXT.md

NEXT.md is primarily a record for managing an individual piece of work. The presenter also uses `~/todo.txt` to keep track of all work. Use todo.txt to choose what to work on, then start with the corresponding NEXT.md to see where things stand and how to resume.

### What to Put in the List

Briefly record the task name, priority, status, what to check next, and where to do the work. For example, you can list tasks in descending priority and use statuses such as “In progress,” “Not started,” and “Awaiting review.” The following example illustrates the format and is not an excerpt from the actual todo.txt. Choose a format and status labels that suit your needs.

```text
1. [In progress] Seminar: rehearse the full presentation and check the timing
   Location: ~/prj/ai/next.md-seminar/
2. [Awaiting review] Qt materials: review what to include in the next update
   Location: ~/prj/qt/
```

### Choosing, Resuming, and Updating Work

1. Review the list and choose a task based on its priority and whether it is waiting on anything.
2. Go to the listed work location and ask the AI, “Please read NEXT.md.” Read the shared rules and related documents, then check them against the actual files to determine where to resume.
3. At a stopping point, ask, “Please update NEXT.md.” If you have finished the work or priorities have changed, review the status or order in todo.txt as needed.

### Avoiding Duplicate Records

Keep todo.txt brief so you can see all your work at a glance. Use each task’s NEXT.md for the details needed to resume it. Refer to the appropriate existing records, such as DECISIONS.md for decisions that still apply and their rationale, and backlog.md for tasks to tackle later. There is no need to duplicate the detailed history in todo.txt.

This example does not show a mechanism for automatically synchronizing the two files. When the status changes, update whichever file needs it. When resuming work, check the records against the actual state. If you share the overall task list with someone else, check what you can disclose and whether that person can access the work locations.

todo.txt is one example of a simple way to manage work. The presenter is also designing an extension that links existing task management and scheduling tools with the NEXT.md for each task. The task manager tracks what to prioritize, the calendar tracks when to work on it, and NEXT.md provides a starting point for reviewing the current state and past decisions before resuming. This integration has not been implemented.

<div class="page-break"></div>

## PDF Page 22: Checking That the Recipient Can Use the Records

The table covers four checks. Confirm that the deliverables and records correspond to the same version, that the recipient can access referenced materials, that the contents can be disclosed, and that the shared rules are in place. Absolute paths that exist only on your computer and references to documents the recipient cannot read can hinder a handover. Use repository-relative paths wherever possible and include the necessary materials.

Hand over the three work management files with the project. If an AI will read them, also explain how to place AGENTS.next.md in the home directory on each host. Check the existing rules and obtain permission before overwriting them. This is part of preparing a handover. It is separate from having a person review every diff during routine updates.

## PDF Page 23: Installing the Shared Rules and the Three Work Management Files

From the distribution ZIP, place AGENTS.next.md at `~/AGENTS.next.md` on each host and put NEXT.md, DECISIONS.md, and backlog.md in the target project. Then replace the illustrative template entries with the project’s current status and next steps.

There is no need to overwrite files already in use with the templates. Introduce the templates gradually for new files and for existing files when an opportunity to update them arises. The opening of NEXT.md instructs the AI to read the shared rules first and specifies safeguards if those rules are missing. If the AI cannot find them, it must check with the user before reorganizing or deleting anything. It must leave the opening rules intact unless explicitly instructed to change them.

<div class="page-break"></div>

## PDF Page 24: Where to Record Information and How to Reference It

As the records grow, group the information by purpose. Identify what will be needed next time, what work can wait, which decisions still apply, and what belongs in the completion history or verification logs. Keep NEXT.md as an entry point to the authoritative records and store the history in the appropriate locations.

“Within the last five active work days, or until the current topic is complete” is a guideline for dated work records. An active work day is a day when you actually worked, made decisions, ran checks, or committed changes in that repository. It differs from a five-calendar-day period or a count of conversation sessions.

The time guideline does not call for deleting specifications that still apply, decisions, reasons for rejecting alternatives, or constraints. Check that the information you need is stored somewhere it can be traced. Keeping the record short is only one consideration.

## PDF Page 25: Example Requests for Updating and Resuming Work and How the AI Handles Them

At a stopping point or after an important decision, ask, “Please update NEXT.md.” When resuming work or after context compaction, ask, “Please read NEXT.md.” Reading alone does not change any files. When asked to update, the AI reviews the materials and diffs, updates the three files as needed, and reports what it did. If you also want a commit, ask for one explicitly.

A long conversation or a large amount of material read can indicate that compaction is approaching, but the AI cannot always predict exactly when it will occur. Record the state at natural stopping points so you do not have to time the update just before compaction.

The presenter added this reminder to the shared rules: “Recording this session’s work in NEXT.md and related files will make it easier to resume next time.” The reminder was also included in the distribution ZIP on November 12, 2026. The rule calls for a reminder at stopping points when there are unrecorded changes to the current state, next steps, or important decisions. The AI skips the reminder if the records are already up to date or there are no changes to carry forward. The reminder itself does not trigger an automatic update, and users can request an update even without a reminder. If the distribution is revised, check the rules included with that version.

## PDF Page 26: Sharing Through Git and Organizing Older Records

Git tracks changes to the deliverables and the three work management files and lets you retrieve them from another host. The shared rules in the home directory and other environmental details, such as tools and external connections, require separate setup. If there are uncommitted changes, record that they exist and how to handle them, and make sure the necessary changes themselves can be transferred.

Before reorganizing history or lengthy verification logs, make sure the same information can be traced to a document or an identifiable commit. Keep decisions and constraints that still apply regardless of their age. The rules require prior approval for deleting whole sections, multiple independent entries, design decisions, or reasons for rejecting alternatives, as well as for major restructuring. Identify what will change, why, and where the information will be kept.

<div class="page-break"></div>

## PDF Page 27: What to Record So Work Can Continue

The seminar closes by returning to the basic steps. When resuming, ask, “Please read NEXT.md.” At a stopping point, ask, “Please update NEXT.md.”

The summary table revisits the goals of recording where you left off so you can resume, using the reasons for past decisions to inform future ones, and handing over the deliverables together with their background. Short requests make the workflow easy to use. Choosing what information to keep and keeping the records current are central to the practice.

The presenter has also used AI to investigate the causes of problems and conduct reviews, improving the way the records are kept. The lesson is to revisit the way you work as well as the individual deliverables. You can start by setting up the files in a project you already work on, updating them at a stopping point, and reading them again the next time you resume.

## PDF Page 28: Merging Changes and Dealing with Remaining Problems

Whether one person or several people are involved, the merge is complete when changes from separate work locations have been brought together and the results, decisions, and assumptions are consistent. In the presenter’s own workflow as a solo user working across multiple hosts, the AI has been able to merge changes in many cases. This reflects the presenter’s experience and does not represent a measured success rate across users.

The presenter tried an additional procedure for cases where the normal merge cannot resolve conflicts or where decisions or assumptions still disagree. Keep each set of changes, bring the diffs and supporting evidence together, and have one person responsible for integration compare them with the latest state. If decisions conflict, keep both options and their reasons on record as unresolved. Individual reports and a designated integrator are only needed when the situation calls for them. Check that the content is consistent even when Git reports no textual conflicts.

The seven fixed cases confirmed that work could be preserved and decisions kept open. The results of comparing the meaning of the changes were supplied as inputs for each case. The exercise did not measure general-purpose contradiction detection. The effectiveness, potential oversights, and workload of this additional procedure remain unverified in actual collaborative work. Formal adoption into the shared rules and safeguards for unrestricted concurrent writes to the same work location are separate matters.

For concrete examples and experimental results, see the [18-page supplementary material “Concurrent Updates to NEXT.md”](https://github.com/Kenji-Sugita/qt-tools/blob/main/docs/seminars/next-md/next-md-concurrency-slides.en.pdf). The main presentation gives more detail on when to use a normal merge and when to use the additional procedure.

## PDF Page 29: Questions and Discussion

Use this page to consider what you find yourself explaining repeatedly in your own work, what information you want to pass on to another AI or person, and how the records could work with your existing README and design records. Identifying the situations that cause problems and the records you are missing makes it easier to decide what to adopt without creating every document from scratch.

The templates and official user guide are available on the [distribution page](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/README.en.md). This guide and the main presentation help explain the approach and show how to use it. When putting it into practice, check the shared rules for the version you received and the constraints of your project.

<div class="page-break"></div>

# Questions to Consider After Reading

- Where does your work stand, and what next step will you need to know when you resume?
- Are there reasons for decisions, or for leaving something out of scope, that exist only in a conversation?
- What will you use NEXT.md, DECISIONS.md, backlog.md, and your existing README and design documents for?
- What evidence will you use to check that the records, the actual files, and the version you verified correspond?
- Can you access the shared rules and referenced documents from another host, and can another person access them?
- If concurrent updates are necessary, what falls outside your current workflow, and which conditions remain unverified?

# References

- Main presentation — [main slide deck (PDF)](https://github.com/Kenji-Sugita/qt-tools/blob/main/docs/seminars/next-md/seminar_slides.en.pdf) (Version 1.1, 29 pages)
- [Templates and official user guide](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/README.en.md)
- [Supplementary material on concurrent updates in collaborative work](https://github.com/Kenji-Sugita/qt-tools/blob/main/docs/seminars/next-md/next-md-concurrency-slides.en.pdf)
- Related examples on page 5 — [Cline Memory Bank](https://cline.bot/blog/memory-bank-how-to-make-cline-an-ai-agent-that-never-forgets), [ADR](https://adr.github.io/), [GitHub Projects](https://docs.github.com/en/issues/planning-and-tracking-with-projects/learning-about-projects/quickstart-for-projects)
- User report on page 9 — [OpenAI Codex Issue #37754](https://github.com/openai/codex/issues/37754)
