---
genpdf:
  format: book
  title: A Practical Guide to NEXT.md
  subtitle: |-
    Starting, recording, and resuming work
    From your first task to managing multiple projects
  author: Kenji Sugita
  version: 0.1
  date: 2027-01-02
  font_size: 11pt
  page_numbers: true
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.4em 0.5em"
    font_size: "0.9em"
    compact: false
    header_align: center
    cell_align: left
---

<style>
body { line-height: 1.38 !important; }
body p { margin: 0.22em 0 0.55em !important; }
body blockquote { margin: 0.3em 0 0.55em !important; }
body h1, body h2, body h3 { line-height: 1.2 !important; padding: 0.38em 0 0.17em !important; }
body pre code { white-space: pre-wrap; overflow-wrap: anywhere; }
</style>

# Contents

<style>
.contents-table table :is(td,th) {padding: 0.16em 0.4em !important;}
</style>

<div class="contents-table">


| Section | Topic | Page |
|---|---|---:|
| Introduction | What you can do with NEXT.md | 3 |
| **Part I** | **Starting and resuming a single task** |  |
| 1 | Set up your workspace | 4 |
| 2 | Do the work and record decisions | 5 |
| 3 | Record progress at a stopping point | 6 |
| 4 | Pick up where you left off | 7 |
| 5 | Hand work to someone else or move it to another environment | 8 |
| 6 | Troubleshoot a difficult restart | 9 |
| **Part II** | **Organizing several areas of work** |  |
| 7 | Give each independent task its own NEXT.md | 10 |
| 8 | Use a parent record to find individual tasks | 11 |
| 9 | Choose workspace and repository boundaries | 12 |
| 10 | Track development and distribution separately | 13 |
| 10, worked example | Publish from Sites to GitHub and record progress on both sides | 14–15 |
| 11 | Share operating rules across workspaces | 16 |
| **Part III** | **Putting your records to work** |  |
| 12 | Check which records need updating | 17 |
| 13 | Review the records you have accumulated | 18 |
| 14 | Decide what to work on first | 19 |
| 15 | Learn from past work records | 20 |
| **Appendices** | **Reference and practice** |  |
| A | Requests for common situations | 21 |
| B | Example layouts and file trees | 22 |
| C | Sample entries for NEXT.md, DECISIONS.md, and backlog.md | 23–24 |
| D | Further reading and templates | 24 |
| E | A short record-and-resume exercise | 25 |
| F | Terms used in Part II | 26 |

</div>

For a first reading, start with Chapters 1–4. To try the method straight away, turn to Appendix E. Part II will be useful once you have several projects or publish material elsewhere. Part III covers reviews, priorities, and lessons from past work.

Read the conversations in this order: **what the user asks → what the AI reports → what the user decides next**. The examples focus on the requests and decisions that move everyday work forward.

<div class="page-break"></div>

# Introduction — What you can do with NEXT.md

## Connect a conversation to the next working session

NEXT.md gives you a place outside the conversation to record where work stands and what you decided. When resuming or handing it over, you can check your current position, next action, and standing decisions without rereading the whole conversation.

Two requests cover most daily use:

> To resume: “Read NEXT.md.”  
> At a stopping point: “Update NEXT.md.”

These short requests assume that the AI can read and write files in your workspace and access the shared rules and references. Products differ in their file operations and how you give instructions. The same responses and actions cannot be guaranteed across products.

## Follow one example

We will build a tool that produces weekly totals from an internal CSV file. It must process data locally because the company data cannot be sent outside.

| Stage | What the user wants to do |
|---|---|
| First day | Set up the files and ask for investigation and implementation |
| Decision | Reject an external service and record why |
| Pause | Record progress and outstanding checks |
| Next day | Start a new conversation and run the outstanding check |
| Handoff | Let another person, AI, or environment continue the work |

**The scenario, conversations, filenames, implementation, and test results are fictional.** They are not observations from building or running the tool. In real work, check AI reports against the files and execution results. Record an unperformed check as outstanding.

## Use three records

Use NEXT.md for the current state and next actions, DECISIONS.md for lasting decisions and their reasons, and backlog.md for work you will not take up immediately. The shared AGENTS.next.md rules govern how the AI reads, updates, and protects these records. You need not specify all three destinations each time.

<div class="page-break"></div>

# Part I — 1. Set up your workspace

## Put the files in place

Get the distributed templates. Install the shared rules at the standard location, `~/AGENTS.next.md`, and place the three record files in the workspace. The tilde (`~`) denotes the working user's home directory on that host. For English, install `AGENTS.next.en.md` and the three `.en.md` templates under the standard names shown below. Keep existing work records when installing templates.

```text
home/
  AGENTS.next.md
  work/weekly-report/
    NEXT.md
    DECISIONS.md
    backlog.md
```

The material to keep under Git is the shared rules and the records and deliverables you need. **There is no need to put your entire home directory under Git.** You can keep the shared rules in a separate configuration repository and copy them into your home directory. Chapters 9 and 11 discuss other layouts.

## State the purpose and constraints at the start

Open `weekly-report/` as the AI's working directory. Explain what you need, the inputs, and the constraints. Ask the AI to read the files on the first run because it may not read the shared rules automatically.

**User request**

> Read NEXT.md. We are building a tool that totals our internal CSV data by week. Process it locally and preserve the input CSV. First, work out the input format and how the totals should be calculated.

**Example AI report**

> I read the shared rules and three work records. The records still contain their template text. The CSV column names and week boundary are open questions, so I will check those first.

**User's next decision**

> The columns are date, department, and amount. Start the week on Monday. Update NEXT.md with this purpose and these constraints.

The records now describe a real task and give the next conversation its purpose. Initial setup alone does not establish that the tool has been created or tested.

<div class="page-break"></div>

# 2. Do the work and record decisions

## Ask for investigation and implementation as usual

Work on the task itself. There is no need to edit a section of NEXT.md for every action.

**User request**

> Check the input format and propose an implementation that totals each department's figures by week.

**Example AI report**

> I have outlined a local processing approach. Output will go to a separate file. How to handle rows with invalid dates is still open.

**User's next decision**

> Report the row number and reason for an invalid row. Do not silently skip it. Start by implementing valid input and we'll check error handling next.

## Record rejected alternatives and reasons

Suppose someone suggests an external service. If only the conclusion survives in the conversation, the same suggestion may come up again.

**User request**

> Reject the external service because internal data cannot leave the company. Record the local processing decision and why we rejected the service. Revisit this only if the approved execution environment or data-handling rules change.

**Example AI report**

> I recorded the local processing decision, the rejected alternative and reason, and the conditions for reconsideration in DECISIONS.md.

Keep the proposal, reason, and assumptions together. **This helps to avoid repeating the same proposal under the same assumptions, and makes it possible to reconsider it when the assumptions change.** A resumed conversation may contain the reason in its history, but the next session may not refer to it. Even a reason in a file can be overlooked by the AI.

## Set aside future work

If you also want graphs, ask, “For now, stop at the totals. Record graphing as a future task.” Putting it in backlog.md keeps the current scope clear.

<div class="page-break"></div>

# 3. Record progress at a stopping point

## Capture what has actually happened

Ask for an update when you have reached a point worth recording. In this example you are stopping after implementing and checking valid input.

**User request**

> Update NEXT.md.

**Example AI report**

> I recorded that totals for valid CSV data have been implemented and checked. Invalid dates have not been tested. The next step is to check how the tool reports an invalid row. The standing decisions are in DECISIONS.md, and graphing is in backlog.md.

You need not open every file and review the diff personally at every update. Following the shared rules, the AI checks the diffs and files, updates them, and reports what it did.

**User's next decision**

> What inputs did you use for the checks you marked complete?

If the report is vague, ask for the inputs and results. If a check with valid input has been recorded as verification of every condition, ask for a correction. Inspect the files and results yourself when necessary.

## Ask to keep a specific point

You can record a decision, precaution, or procedure at the moment it arises, independently of a general update.

> Record that this PDF must be regenerated from its source whenever it changes.

The AI might report that it put this ongoing procedure in DECISIONS.md. Information needed on the next restart belongs in NEXT.md. Lasting decisions and constraints belong in DECISIONS.md. You can specify the destination explicitly: “Record this in DECISIONS.md.”

## Saving a file and committing it to Git

Updating NEXT.md alone does not commit, push, or distribute the work.

> Update NEXT.md and commit it together with the necessary files.

The AI checks the repository root and commits the relevant deliverables and records. Ask separately for a push after checking the destination and scope. Select what belongs in the commit and leave out unrelated changes and data such as internal CSV files that must stay outside Git.

<div class="page-break"></div>

# 4. Pick up where you left off

## Recover the current state in a new conversation

At a stopping point, update the records. Next time, start a new session in the same workspace.

**User request**

> Read NEXT.md.

**Example AI report**

> Totals for valid input have been checked. The data must stay local, and reporting invalid dates is still untested. We can resume with that check. I only read the records this time.

**User's next decision**

> Use a CSV containing a row with an invalid date and check that the tool reports the row number and reason.

**Reading the records does not authorize implementation or sending data.** You decide what to do next.

## Ask for advice without recording the discussion

> Read NEXT.md. This is just a discussion. Please do not record it.

Say this up front and skip the update request. This covers the work records and AI memory. It does not change the service’s history or log settings.

## If the same mistake keeps happening, start a new conversation

**NEXT.md lets you change conversations without losing your place.** While I was editing a web page, the AI repeatedly confused the reference page with the one to edit. Restarting Codex CLI and using resume brought back the same mistake. In a fresh session, the same model read NEXT.md and made the intended changes. I don’t know whether session length or context compaction caused the problem.

Check the record before switching. In the new session, ask “Read NEXT.md. Which page is the reference and which should you edit?” Check the answer before requesting changes.

## When to revisit the conversation

Use resume to recover missing details. Check them against the files and record them. If you stay in the same session, record decisions as you make them and ask the AI to reread NEXT.md after compaction.

<div class="page-break"></div>

# 5. Hand work to someone else or move it to another environment

## Resume on another host or with another AI

For host-specific work and measurements, verify the host name with `hostname` on the target device and match it when resuming. Mark older unidentified records "Target host unconfirmed". Record each backup’s location, target host, and verification date and time.

Commit the deliverables and the three work records, push them to the shared Git repository, and fetch them on the other host. Match what you share and the access permissions to the intended audience.

```text
Host A: implement and check → update the records → commit → push to the shared repository
Host B: get the latest files → install the rules and environment → read the records and resume
```

If the shared rules are installed in the home directory, install them on host B too. **Cloning the project does not necessarily supply the shared rules in the home directory.** The runtime, dependencies, permissions, and actual data may also require separate preparation.

**Request from the recipient**

> Read NEXT.md. Before resuming, explain which inputs and environment are required and which conditions have not yet been checked.

**Example AI report**

> The code and records are here, but the real internal CSV data is not included. I confirmed the local processing constraint. Once the environment and input are ready, we can check invalid dates.

Keep actual data and credentials that do not belong in Git out of the record text. Where sharing permits, document how to obtain them and whom to contact.

## Hand the work to another person

Tell the recipient where the workspace is, where to start reading, which checks are complete or outstanding, and what decision comes next.

> Get the weekly-report repository and start with NEXT.md. Valid input has been checked, but invalid dates remain to be checked. The decision to keep the data local is in DECISIONS.md.

Ensure the recipient can access the references; a private home-directory file or sender-only link is insufficient.

<div class="page-break"></div>

# 6. Troubleshoot a difficult restart

## The files disagree with the records

Suppose a record says “verified,” but the file in question is missing.

**User request**

> The files and the record disagree. First check the workspace, branch, and uncommitted changes. Report the cause and how we can resume.

**Example AI report**

> We opened another branch. I will compare the target branch and deliverables before resuming. The record alone cannot establish completion.

Find out which state is current. Preserve files and unsaved changes while investigating a discrepancy with an older record.

## The reason for a decision is missing

> The reason for rejecting this proposal is missing. Check Git history and the referenced documents. Distinguish what you can establish from what remains unknown.

If the reason cannot be found, report it as unknown and ask the user. Never record a plausible guess as the reason for a past decision. Once confirmed, save it with the conditions for reconsideration.

## Shared rules or a reference cannot be found

> If AGENTS.next.md cannot be found, check its location and the reference before organizing or deleting anything.

Check the home directory's username, paths on other hosts, and any separate repository that has not been fetched. If the reference must change, request the change explicitly as described in Chapter 11.

## “I've read it” leaves the next action unclear

> How far have we got, and what should we do next? If we're waiting for an answer, what do we need to know before we can resume?

At each update, check that the opening tells the reader where work stands and what to do next. If a version, schedule, or completion status changes, correct any outdated instructions under Next Actions and Incomplete Items. If a document tracked in Git already contains the verification details, keep the conclusion and a reference in NEXT.md. If you find instructions for another project or lengthy repetition, follow “Protecting Information” in the shared rules.

<div class="page-break"></div>

# Part II — 7. Give each independent task its own NEXT.md

## Choose the location to fit the work

Part I used a single workspace. As your work grows, keep a record at each point where you want to be able to resume independently. You need not restrict yourself to one NEXT.md at the root of a Git repository.

| Scope | What to record | Example |
|---|---|---|
| Personal work | Progress on tasks outside any particular project | `~/NEXT.md` |
| A field or team | Related work and how to reach each task | `~/prj/team/NEXT.md` |
| An individual task | Information needed to resume development, writing, or investigation | `weekly-report/NEXT.md` |
| A site or distribution | Publication, distribution, and verification status | `~/Sites/NEXT.md` |

```text
prj/team/
  NEXT.md                 Entry point for the team
  weekly-report/
    NEXT.md               Work on the reporting tool
  operations-guide/
    NEXT.md               Work on the operator's guide
```

The names and roles here generalize one user's actual home, development, writing, and site directories. Use records at the levels that need them.

## Split the records when tasks become independent

The reporting tool and its operator's guide might have different owners, next actions, or acceptance checks. Then it makes sense to give each its own NEXT.md. Keep them together while they can still be treated as one task.

**User request**

> I am moving the operator's guide to its own workspace. Prepare the records needed to resume there, and put a reference in the overall record.

A separate workspace need not have a separate Git repository. Chapter 9 gives the criteria for that decision.

<div class="page-break"></div>

# 8. Use a parent record to find individual tasks

## Keep an overview and leave details with each task

Copying all the individual logs into the team's NEXT.md duplicates information. Give each task a name, brief status, and reference in the overview. Keep the details needed to resume in the task's own record.

Example entries in a parent record:

```text
## Next actions
- Reporting tool: check how invalid dates are reported.
  See weekly-report/NEXT.md for details.
- Operator's guide: review the first-launch instructions.
  See operations-guide/NEXT.md for details.
```

“Parent” describes the layout and references. Neither the AI nor Git automatically consolidates these records.

## Switch to a particular task

**User request**

> Read the overall NEXT.md. Today I want to work on the operator's guide.

**Example AI report**

> The overview points to the operator's guide record. I will read that task's NEXT.md, decisions, and open issues, then report its current state.

**User's next decision**

> Start with the description of the first launch. Leave the reporting tool implementation alone.

Alongside the filename, say what the reference is for, such as “design proposal,” “distribution status,” or “start here to resume.”

## Bring the parent up to date when needed

When an individual task finishes, ask as needed: “Update the task's NEXT.md and mark it complete in the overall list.” Update the place where someone will look to decide what to do next. Updating the individual record does not automatically update todo.txt or an existing task tracker.

<div class="page-break"></div>

# 9. Choose workspace and repository boundaries

## Keep several work records in one repository

This layout groups related work:

```text
team/                     Git repository
  NEXT.md
  weekly-report/NEXT.md
  operations-guide/NEXT.md
```

Here `team` is the Git root. Select files for a commit carefully so that uncommitted changes in a neighboring task stay out. This arrangement suits tasks that share a history and destination.

## Use independent repositories

Choose separate repositories when the work products need different histories, destinations, or audiences.

```text
work/
  weekly-report/          Development Git repository
    NEXT.md
  distribution-site/      Distribution Git repository
    NEXT.md
```

Committing in the development repository only records the development side. Even with nested independent repositories, check each root and the files to be saved there.

## Choose where to maintain the rules

Manage the shared rules in a configuration repository and copy them to `~/AGENTS.next.md`, or refer directly to that repository's file. Both approaches let you keep your home directory outside Git.

Copies need to be updated when you revise the rules. With a symbolic link, check that its target exists on each host.

**User request**

> Identify the Git root for this workspace and commit only the files this task needs. Leave out changes for the other tasks.

Choose separately what unit of work you want to resume and what unit of work needs a shared Git history.

<div class="page-break"></div>

# 10. Track development and distribution separately

## Record the version at each location

Suppose you have revised the reporting tool, but the distribution page still carries the older version. Record the version built and tested in the development NEXT.md and the version published and retrieved in the distribution NEXT.md.

| Location | Example status |
|---|---|
| Development source | Invalid-date reporting implemented and verified with the relevant input |
| Distribution site | Previous version still available. Replacement pending |

**User request**

> Publish the new version to the distribution site and check that the downloaded file matches the original. Update the distribution NEXT.md too.

**Example AI report**

> I saved a copy of the previous file and replaced it. The file retrieved from the distribution URL matched the original. I also updated the distribution record.

This is an example conversation. No distribution or HTTP check was performed in writing this guide.

## Connect the source, generated file, and distributed copy

For a PDF manual, revise its source, regenerate the PDF, check the rendering, and copy it to the distribution location. An edit made only in the PDF disappears when you regenerate it.

Distinguish the authoritative source, the locally staged distribution file, and the copy on the external server. Replacing the local file leaves the external URL unchanged until deployment. If an old version still appears after publication, check the retrieved file separately from the browser cache.

## Track saving, delivery, and notification independently

A Git commit, push, transfer to a distribution server, notification to an organizer or recipient, and confirmation of receipt are separate milestones. Report which were requested and which were actually verified. Send individual notifications when expressly requested.

<div class="page-break"></div>

## Chapter 10 example — Publishing from Sites to GitHub

This example uses actual directory names to explain the procedure. It does not report a publication carried out for this guide.

| Workspace | What to check in NEXT.md |
|---|---|
| `~/Sites` (authoritative copy) | Target materials, version prepared and checked, changes to deliver |
| `~/prj/zenn/qt-tools` (GitHub distribution) | Public layout and policy, version incorporated, publication progress |

### 1. Read both records and determine the scope

> Read the NEXT.md files in Sites and qt-tools. I want to copy the NEXT.md seminar material from Sites into the GitHub distribution. First identify the material and any outstanding work.

The AI reads the rules, decisions, and open tasks in both locations. It checks PUBLICATION_MAP.md: `technical-document/tech-seminar/next-md/` in Sites corresponds to `docs/seminars/next-md/` in qt-tools. Keep Sites authoritative and identify adjustments specific to the public copy.

### 2. Carry out the requested steps

> Copy the material and check its location and links. Update both NEXT.md files. Leave the push for later.

Select the intended publications. Internal working records do not belong in a bulk copy. Track committing, pushing, and checking the public URL separately, according to the request.

### 3. Leave a record on each side

Suppose local copying and checks finished, but work stopped before committing or pushing.

- **Sites:** Identify exactly what you delivered, such as the version or source commit, and the scope of verification. The copy is in qt-tools locally. Publication is pending. Refer the next session to the qt-tools NEXT.md.
- **qt-tools:** Identify the authoritative source and version, destination, and checks performed. Commit, push, and public-URL verification are outstanding. Next, review the diff and carry out the requested publication work.

### 4. Resume on the publication side

> Read the qt-tools NEXT.md and tell me what remains for publication.

The AI compares the record to the diff. If the source has changed, confirm which version to publish. On publication, record the result in qt-tools and the publication status and destination in Sites. Each side needs enough information to resume its own work.

<div class="page-break"></div>

## Chapter 10 example — What to write in both NEXT.md files

These excerpts refer to the same pause, after local copying and before committing. The version and hash entries illustrate the record format. They are not verification results.

### Sites — What was delivered and where to continue

```text
## Current state
- NEXT.md seminar PDF Version 1.0 copied to qt-tools locally.
- Source: technical-document/tech-seminar/next-md/
- SHA-256 of the delivered PDF: <value from the actual file>
- PDF rendering checked. See qt-tools for the public link check.
- GitHub push and retrieval from the public URL are pending.

## Next actions
- Continue publication from ~/prj/zenn/qt-tools/NEXT.md.
- Once published, record completion and the destination here.
```

### qt-tools — What was copied and what remains

```text
## Current state
- Source: ~/Sites/technical-document/tech-seminar/next-md/
- Destination: docs/seminars/next-md/
- Version 1.0 PDF copied. Source and local copy have identical SHA-256.
- The local files and targets of the changed relative links were checked.
- Commit, push, and retrieval from the public URL are pending.

## Next actions
1. Check the working diff and source changes to confirm the intended version.
2. As requested, commit, push, and retrieve the file from the public URL.
3. Record completion here and update Sites with the result and destination.
```

When a version alone does not identify the contents, include the source commit or file hash. A commit alone cannot identify delivered files that include uncommitted changes. Replace the angle-bracketed placeholder with the actual value.

This example uses home-relative paths because both locations are on one host. For a different host or recipient, give an accessible repository and relative path as in Chapter 5.

<div class="page-break"></div>

# 11. Share operating rules across workspaces

## Choose a standard or custom location

The standard NEXT.md refers to `~/AGENTS.next.md`. Moving the file does not update that reference. Change the reference and the missing-file instruction together in each affected NEXT.md.

The following example uses a custom path, `~/.config/work-context/AGENTS.next.md`.

**User request**

> I will keep the shared rules at ~/.config/work-context/AGENTS.next.md. Update the reference and the missing-file instruction at the beginning of this task's NEXT.md to use that path. I explicitly authorize this reference change. Keep the protection rules.

The opening might then read:

```text
Before reading or updating this file, read
~/.config/work-context/AGENTS.next.md and follow its instructions.
If that file is missing, ask the user before organizing or deleting anything.
Change this rule only on explicit instructions from the user.
```

**Example AI report**

> I confirmed that the specified shared rules exist and changed the reference in this task's NEXT.md. Other tasks' references and the shared rules themselves are unchanged.

Choose a location accessible on the other hosts you use. Changing one task's reference does not imply a bulk change to other NEXT.md files.

## Distinguish a rule change from a routine update

A routine update concerns the work records. When the shared rules need revision, identify the work they affect and request a separate change. A single task's needs do not authorize an unsolicited rule change.

## Use the template for its intended task

Replace the distributed NEXT.md template's working sections with the purpose and current state at its destination. Keep the template's own development history out of the distributed form. The entries in Appendix C are illustrative too.

<div class="page-break"></div>

# Part III — 12. Check which records need updating

## Agree on the scope before editing

Return to the weekly report in Chapter 8. You have verified that the tool shows the row number and the reason for an invalid date. The operator's guide does not yet explain that message. What will the person writing the guide need tomorrow?

**User**

> Which NEXT.md files need updating after today's work? List their locations and what you would put in each. Leave the files unchanged for now.

**Example AI report**

| Record | What to include |
|---|---|
| weekly-report/NEXT.md | The message you verified and the test conditions |
| operations-guide/NEXT.md | A task to explain how to read the row number and reason |
| Parent NEXT.md | The check is complete. The guide still needs an update. Link to the task. |

**User's next decision**

> Update those three records. Leave the actual edits to the operator's guide for next time.

## Read the result as the next person would

“Which NEXT.md files did you update?” gives you a list. Now compare what each file says with the plan. An omitted detail can be hard to spot from the list alone.

> Read the three records again. Can you follow the link from the parent record to the task for the guide? Does the tool's record still tell someone to repeat the check we just finished?

If the writer can follow the link and see exactly what to explain, they can start writing without repeating the investigation.

<div class="page-break"></div>

# 13. Review the records you have accumulated

## Are the next steps still current?

You return to a project and find that the next step is to distribute a version you have already released. Other records may be out of date, too. Start by defining the scope of the review.

**User**

> List the NEXT.md files in active use under the team folder. List templates for distribution separately. Flag instructions that may be outdated and links that may be broken. Explain the evidence for each finding. Leave the files unchanged for now.

**Example AI report**

| Instruction | Evidence and suggested action |
|---|---|
| Distribute the new version | The release record and download check cover this version. Mark it complete. |
| Open the guide in its old folder | I found the same guide in its new location. Update the link. |
| Publish after approval | I found no record of approval. Keep the condition and ask the person responsible. |

**User's next decision**

> Correct the first two items. Open the updated link and check whether any completed work still appears on the list of unfinished tasks.

A file missing on this computer may exist on another one or in a repository you have yet to download. Ask for a list of what could not be checked and why.

## A review from my own work

On December 21, 2026, I reviewed **203 records and updated 56** across several workspaces. I checked for instructions to repeat completed work, links to old locations, and conditions for resuming edits. For a first review, try a folder you recently moved or a project you just released.

<div class="page-break"></div>

# 14. Decide what to work on first

## Where should you start this morning?

In my home directory, NEXT.md names the lists to read and explains how to choose tasks. When I ask the AI to read NEXT.md there, it can look across projects and suggest work for the day.

**Example instructions for your home NEXT.md**

> When resuming work, compare open tasks in todo.txt with the publication schedule. Regardless of priority, list everything overdue and every preparation target, deadline, or publication date through my next working day, inclusive. For items awaiting a reply, say what would let work resume. From all open tasks, suggest up to three I can start now. Rank them by priority, breaking ties by the earlier deadline.

Give paths such as `todo.txt` and `prj/team/post-schedule.txt` relative to your home directory. An item on the schedule but missing from the task list may have slipped through. If the AI lacks your holiday or leave dates, add “Today is Friday. My next working day is Tuesday.”

## Separate upcoming deadlines from work you can start

Suppose you have Monday off. Testing the reporting tool is your top priority. You also have an article scheduled for Wednesday.

**Example AI report**

| Due soon or overdue | Status |
|---|---|
| Announcement due Thursday | Overdue. Publish once the reviewer approves it. |
| Article scheduled for Wednesday | Aim to have the draft ready by Tuesday. Proofreading can start today. |

> I suggest testing the reporting tool first and proofreading the article second. The announcement is waiting for approval.

**User's next decision**

> Proofreading takes a full day, so I'll start there. Check whether postponing the tests until Tuesday would delay anything else.

<div class="page-break"></div>

# 15. Learn from past work records

## Where does work keep getting held up?

The weekly report takes longer than you expect. Before optimizing the calculation, find out where work has stalled. NEXT.md changes over time, so you need records from the periods you want to compare.

**User**

> For the last four weekly reports, use the Git history of NEXT.md and the verification notes to identify what held up the work. Cite the evidence for each week and tell me what the records leave unclear.

**Example AI report**

| Run | Evidence | What we can tell |
|---|---|---|
| 1 | Work log says “waiting for input” | The reason for the wait is unclear. |
| 2 | Check found a blank date | The team asked the data provider to clarify. |
| 3 | Only the totals are available | We cannot tell whether work stopped. |
| 4 | Log mentions a query about a blank date | The same question came up as in run 2. |

Blank dates prompted at least two requests for clarification. Without timings for each run, we cannot tell whether this caused the longest delays.

**User's next decision**

> Next time, I'll check for blank dates as soon as the file arrives. Record whether we had to ask for clarification and how long we waited. Let's review this after four more runs.

## Look at how your own work has changed

I used records from several workspaces to review what I had delegated to AI and how I had checked the results. Try asking, “Compare one earlier task with one recent task. What did I decide myself, and what did I leave to the AI?” Limit the comparison to work covered by the records.

<div class="page-break"></div>

# Appendix A. Requests for common situations

| Situation | Example request |
|---|---|
| First session | Read NEXT.md. Here are the purpose and constraints of this work. |
| Important decision | Record this decision and reason, the rejected alternative and reason, and the conditions for reconsideration. |
| Procedure to preserve | Record that this PDF must be regenerated from its source when revised. |
| Stopping point | Update NEXT.md. |
| Save to Git | Update NEXT.md and commit it together with the necessary files. |
| Next day or new AI | Read NEXT.md. |
| Consultation without recording | Read NEXT.md. This is only a consultation. Please do not record its contents. |
| After context compaction | Before continuing, read NEXT.md. |
| Unclear verification scope | Explain what you created, what you checked, and under which conditions. |
| Inconsistent state | Check the files and Git diff and report any differences from the record. |
| Individual task completed | Mark the task complete in its own record and in the overall list. |
| Update a distribution | Update the distribution, verify that you can retrieve it, and update its NEXT.md as well. |

## Requests for Part III

- **Scope** — Before editing, tell me what belongs in each NEXT.md.
- **Review** — Are any completed tasks still listed as next steps?
- **Priorities** — List all deadlines coming up and up to three tasks I can start now.
- **Reflection** — Did the same problem arise last time? Show me the evidence.

## What to learn from the AI's report

Check what is finished, untested, or undecided, and what can happen next. If something is unclear or concerns you, look at the corresponding record, file, or execution result. A person does not have to inspect every diff every time.

## When the AI suggests an update

An update suggestion leaves the timing up to you. It does not trigger an automatic update. If you want to continue discussing or working, defer it:

> Please update NEXT.md in one go later. Continue with the work now.

At the next stopping point, ask again: “Update NEXT.md.” Deferring a record is different from asking for no record. A deferred item has yet to be saved, so ask for the update while the relevant material is still accessible, for example before ending the conversation. You can request an update yourself even if the AI does not suggest one.

<div class="page-break"></div>

# Appendix B. Example layouts and file trees

## Start with a single task

```text
~/AGENTS.next.md           Shared rules
~/work/weekly-report/
  NEXT.md                 Current state and next work
  DECISIONS.md            Standing decisions and reasons
  backlog.md              Items for later
  process_reports.py      Aggregation code (illustrative filename)
  tests/test_reports.py   Checks (illustrative filename)
```

## Add an overview and individual records as work grows

```text
home/
  AGENTS.next.md           Shared rules
  NEXT.md                 Current personal work
  todo.txt                Overall task list (optional)
  src/                    Development projects
    weekly-report/NEXT.md
    another-tool/NEXT.md
  prj/                    Documents, investigations, and related work
    team/NEXT.md          Entry point for this area
    team/operations-guide/NEXT.md
  Sites/NEXT.md           Distribution, publication, and verification status
```

This diagram shows file placement. Check separately whether directories belong to one Git repository or several. The layout does not require a NEXT.md directly under src or prj.

You can put a specific NEXT.md at a particular site page, for example. Give development and distribution records distinct roles and references so that maintaining them does not require duplicating the same detail indefinitely.

<div class="page-break"></div>

# Appendix C. Sample work records

These illustrative excerpts show the stopping point on the first day. They are not results from an actual AI implementation or test. When setting up the templates, keep the opening rules about references and information protection. Enter real work below them.

## NEXT.md — Where are we and what comes next?

```text
## Current state
- Produce departmental weekly totals from internal CSVs, starting weeks on Monday.
- The aggregation for valid input is implemented. The following checks were made
  (illustrative example).
- 100 yen and 200 yen in the same week and department add up to 300 yen.
- Other departments are separate, as are Sunday and the following Monday.
- Reporting the row number and reason for an invalid date has not been tested.

## Next actions
1. Supply an invalid date and check that the row number and reason are reported.

## Files to work on
- process_reports.py: check handling of invalid dates.
- tests/test_reports.py: add the input conditions to exercise.

## Notes
- Keep data local. Preserve the input CSV.
- See DECISIONS.md for decisions and backlog.md for graphing.
```

## DECISIONS.md — What did we decide, and why?

```text
## Adopted decisions
- Process locally because internal CSV files may not be sent outside.
- Preserve the input CSV and write results to a separate file.
- Weeks start on Monday. Total amounts by department.
- Report the row number and reason for invalid rows. Never silently skip them.

## Rejected alternative and reason
- The external service was rejected because internal data may not leave the company.
- Reconsider if the approved environment or data-handling rules change.
```

<div class="page-break"></div>

# Appendix C. Sample work records (continued)

## backlog.md — What can wait?

```text
## Future work
- Graph the totals. Finish aggregation and error reporting first.
- Try another operating system. Decide the target environment before testing it.
```

Base actual records on files and execution results. Distinguish “implemented” from “verified.” A check with valid input is not verification for every input.

When you decide to implement graphing, move or reference the relevant details in NEXT.md.

# Appendix D. Further reading and templates

## Get the templates

- [Public work context templates and installation instructions](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/README.en.md)
- [Work Context Management User Guide](https://github.com/Kenji-Sugita/qt-tools/blob/main/workflows/work-templates/USER_GUIDE.en.md)
- The original distribution supplies `work-templates.zip` and the user guide as `USER_GUIDE.md` and `USER_GUIDE.pdf` on the internal distribution site. For the public English edition, use the GitHub files above. Copy the English templates to their standard installed names. Check the version of the rules and the contents of the distribution you use.

## Choose the right reference

| Material | Why read it |
|---|---|
| This guide | Follow the method through everyday work |
| Work Context Management User Guide | Check the official placement, classification, updating, and organization procedures |
| [Work Context Management with NEXT.md seminar](https://github.com/Kenji-Sugita/qt-tools/tree/main/docs/seminars/next-md) | Understand how the method arose and how it works |
| Design and experiment materials on concurrent NEXT.md updates | Explore ordinary merges and additional steps for resolving problems |

In collaboration, merge changes from independent workspaces with Git. If the content is consistent, the merge completes the task. If decisions or assumptions conflict, compare the differences and their supporting evidence. This guide provides no mechanism for protecting a shared workspace from unlimited concurrent writes.

The layouts generalize the user's environment as of November 13, 2026. The conversations and behavior in the examples have not been tested in a real exercise.

<div class="page-break"></div>

# Appendix E. A short record-and-resume exercise

Try this with a small writing task that needs no implementation. Allow about 10–15 minutes once set up. These are instructions for a trial, rather than a report of a completed run.

## 1. Prepare a practice workspace

Get the templates from Appendix D and install them in a practice folder as described in Chapter 1. If shared rules already exist, keep and refer to those. Open the folder with an AI that can read and write its files. The exercise requires no Git operations.

## 2. Record a small task and a decision

> Read NEXT.md. As an exercise, create a checklist for an internal study session in checklist.md. Write two bullet points each for preparing the room and the materials. Leave the invitation email for later and record it as a future task.

Then give the reason for your decision and the next task:

> We rejected a table because we want people to read the checklist easily on smartphones. Record that reason. Next, I want to add checks for the day of the session. Update NEXT.md.

See whether the AI's report distinguishes the document it created, the next task, the reason for rejecting an alternative, and the deferred work. Check the records or deliverable if anything is unclear.

## 3. Resume in a new conversation

Open a new conversation in the same folder. Do not resume the previous conversation.

> Read NEXT.md. Explain the current state, the decision to retain and its reason, the next action, and the deferred work. Leave the documents unchanged for now.

If you hear that the checklist exists, why it uses bullets, that checks for the day come next, and that the invitation is for later, you have resumed from the record. Continue with “Add two checks for the day of the session.”

## 4. Record points of confusion from the trial

Use Chapter 6 if a reference cannot be read or the records lack information. Record the AI used, date, results actually obtained, and any requests or pages that were confusing. Leave an unperformed check open. When asking someone else to try the exercise, collect the same information and use it to improve the material.

<div class="page-break"></div>

# Appendix F. Terms used in Part II

Refer here if Git or distribution management is unfamiliar. The exercise in Appendix E works without Git.

| Term | Meaning and example in this guide |
|---|---|
| Workspace | The folder in which the AI works with the files. First identify which task's NEXT.md to read. |
| Authoritative source | The file used as the basis for changes. Regenerate a PDF from its source when the published version needs a correction. |
| Repository | A unit of history managed by Git. One repository may contain several workspaces and NEXT.md files. |
| Commit | Save selected changes in the history of that repository. |
| Push | Send commits to the shared Git destination. This is separate from saving local files. |
| Clone | Obtain a repository from a shared location and create a local workspace. |
| Relative path | A location expressed from a reference folder, such as `weekly-report/NEXT.md` in an overall record. |
| Hash | A value used to identify and compare file contents. Here, SHA-256 checks whether a copy matches its source. |

## Check how far a publication has progressed

“The PDF was created and committed” leaves open whether someone pushed it to GitHub or updated the public page. Specify the stages you want to verify:

> How far did this update get? Describe local file saving, the commit, the push, and retrieval from the public URL separately.

Chapter 9 explains the relationship between Git and workspaces. Chapter 10 follows the path from source to distribution. Return to the terms as you need them.
