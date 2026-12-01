---
genpdf:
  format: slides
  title: |-
    Concurrent Updates to NEXT.md
  subtitle: |-
    Conflicting Decisions and Stale-State Overwrites
    A Minimal Workflow and a Small-Scale Experiment
  author: Kenji Sugita
  version: 0.1.0
  date: 2026-11-07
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
body > table { display: table !important; table-layout: fixed; width: calc(100% - 40mm) !important; }
body table td, body table th { overflow-wrap: anywhere; white-space: normal; }

body .cover .title { margin-top: 70px; font-size: 52px; }
body .cover .subtitle { font-size: 34px; margin-bottom: 18px; }
</style>

<h1 align="center">2. Shared Work Records</h1>
<p class="slide-subtitle">Keep the current state, decisions, and outstanding work in three files</p>

The NEXT.md technical seminar introduces records that let you continue work across conversations.

| File | What to record | Example in this presentation |
| --- | --- | --- |
| `NEXT.md` | Current state, next steps, and points to keep in mind when resuming | Implementation complete, verification pending |
| `DECISIONS.md` | Decisions and their rationale, along with specifications and constraints that still apply | Choice of storage method, supported operating systems |
| `backlog.md` | Tasks to tackle later, issues, and deferred items | Additional verification, workflow improvements |

`AGENTS.next.md` defines the shared rules for using these files.

**This time, we look at how to consolidate work from multiple contributors into these three files.**

<div class="page-break"></div>

<h1 align="center">3. What Happens When People Work Concurrently</h1>
<p class="slide-subtitle">Look at text conflicts and disagreements in the content</p>

Even when two contributors start from the same state, their results and decisions can diverge as they work.

| Problem | Example | What to check |
| --- | --- | --- |
| Stale-state overwrite | Accepting B’s report erased the record that A had finished the implementation | Were earlier results preserved? |
| Conflicting decisions | A wants to use SQLite, while B wants to use JSON | What takes priority, and who decides? |
| Changed assumptions | A passing verification result for the old specification was applied to the new specification as well | Which version and target were verified? |

**Git can merge without conflicts even when the meaning or assumptions in the records differ.**

The examples below use fictional tasks designed to reproduce these problems.

<div class="page-break"></div>

<h1 align="center">4. Example 1: Overwriting with a Stale Copy</h1>
<p class="slide-subtitle">A later report erases an earlier result</p>

A and B both started with the implementation and documentation marked incomplete.

| When | Action | Implementation in NEXT.md | Documentation in NEXT.md |
| --- | --- | --- | --- |
| At the start | A and B read the same state | Incomplete | Incomplete |
| After A’s work | Record the implementation as complete | **Complete** | Incomplete |
| After B’s work | Mark the documentation complete in the old copy and use that copy to replace the entire file | **Reverts to incomplete** | Complete |

B’s report does not reflect that A finished the implementation.

**The same thing can happen with a single person responsible for updates if they paste in stale copies one after another.**

<div class="page-break"></div>

<h1 align="center">5. Handling Example 1</h1>
<p class="slide-subtitle">Apply only the relevant result to the latest state</p>

B records that the documentation review is complete in a separate report file.

| What to compare | Details |
| --- | --- |
| Latest shared record | A has completed the implementation |
| B’s report | The documentation review is complete. The baseline from the start of the work is out of date |
| Decision | Completing the documentation gives no reason to undo the record of implementation completion |
| After integration | **Both the implementation and the documentation remain marked complete** |

An outdated baseline is a signal to reread the latest state and check the report against it.

**An independent result can still be incorporated when its report uses an old baseline.**

<div class="page-break"></div>

<h1 align="center">6. Example 2: Conflicting Decisions</h1>
<p class="slide-subtitle">Contributors can read the same state and give different requirements priority</p>

In the shared baseline, the data storage method is still undecided.

| Contributor | Proposal | Reason for the preference |
| --- | --- | --- |
| A | Use SQLite | Make searching easier |
| B | Use JSON | Simplify distribution |

When both contributors changed the storage method directly in `DECISIONS.md`, Git reported a text conflict.

Choosing which line to keep leaves the priority of the requirements unresolved.

**A shared baseline commit does not guarantee agreement on decisions.**

<div class="page-break"></div>

<h1 align="center">7. Handling Example 2</h1>
<p class="slide-subtitle">Record both proposals and their rationale, and put dependent work on hold</p>

With separate report files, both proposals can coexist in Git.

| Where to record it | What to keep |
| --- | --- |
| A’s and B’s individual reports | Proposal, rationale, baseline, and evidence |
| `DECISIONS.md` | The storage method is undecided. Record both proposals and their rationale, who will decide, and which requirements need to be checked for priority |
| `NEXT.md` | Confirm which requirements take priority. Put implementation work that depends on the storage method on hold |

The **integrator** edits the shared records. The **decision owner** sets the priority of the requirements.

**Keeping a record of conflicting decisions lets independent work continue while the decision is pending.**

<div class="page-break"></div>

<h1 align="center">8. Example 3: Assumptions Diverge in a Conflict-Free Merge</h1>
<p class="slide-subtitle">A new specification is paired with verification results for the old one</p>

At the start, the implementation, documentation, and Linux verification for specification v1 are complete.

| Contributor | File updated | Change |
| --- | --- | --- |
| A | `NEXT.md` | Records “ready for release” based on v1 passing verification |
| B | `DECISIONS.md` | Changes the specification to v2 and makes Windows support mandatory |

Since the changes are in different files, Git **merges them without conflicts**.

The shared records now say both “v2 is the current specification” and “ready for release based on v1 verification.”

**Verification of v2, which adds Windows support, is still incomplete.**

<div class="page-break"></div>

<h1 align="center">9. Handling Example 3</h1>
<p class="slide-subtitle">Keep past results and make clear what remains incomplete for the current specification</p>

Check which specification, version, and target each “complete” status applies to.

| Item | Record after integration |
| --- | --- |
| v1 implementation and documentation | Keep both marked complete |
| v1 / Linux verification | Keep the passing result as a historical record |
| Current specification | v2 / Linux + Windows |
| v2 verification | **Incomplete. Verify the additional requirement** |
| Release decision | **On hold** |

The v1 results can stay in the record. Scoping them to v1 prevents readers from assuming v2 also passed.

**When updating the status, keep each result together with the assumptions under which it applies.**

<div class="page-break"></div>

<h1 align="center">10. Four Basic Rules</h1>
<p class="slide-subtitle">Define how to report work, who updates the records, what to check, and how to handle open decisions</p>

| Rule | What to do |
| --- | --- |
| **1. Keep individual reports** | Record the baseline, scope and assumptions, results and evidence, and proposed changes |
| **2. Assign one person to make updates** | The integrator updates the three shared files |
| **3. Check against the latest state** | Apply only the relevant changes and avoid replacing whole files with stale copies |
| **4. Leave conflicts open** | Keep both proposals and their rationale, and put dependent work on hold |

Even a single integrator can overwrite current information with a stale copy if they skip the comparison.

**Use all four rules together to preserve results and the rationale for decisions.**

<div class="page-break"></div>

<h1 align="center">11. What Contributors Put in Their Reports</h1>
<p class="slide-subtitle">Briefly state what you want to change and the evidence for it</p>

For example, record the documentation work in `reports/B-20261107-01.md`.

| Field | Example entry |
| --- | --- |
| Contributor | B |
| Baseline commit | Commit ID at the start of the work |
| Scope and assumptions | v1 documentation |
| Observations and evidence | Checked the documentation against actual behavior. Include where the verification record is stored |
| Proposed change | Mark the documentation complete in NEXT.md |
| Impact on decisions | The implementation status and storage method are unaffected |

**Record “the work was completed” separately from “here is the proposed change to the shared records.”**

<div class="page-break"></div>

<h1 align="center">12. How the Integrator Applies Updates</h1>
<p class="slide-subtitle">Draft changes from the latest state and recheck it before finalizing</p>

1. **Read the latest state in the shared destination.** If there are uncommitted edits, pause integration and check the state.
2. **Check the report against that state.** Look at changes since the baseline, what the results apply to, and any impact on other decisions.
3. **Prepare the proposed changes in a separate draft.** Preserve results and leave conflicting decisions open.
4. **Recheck the baseline immediately before applying the changes.** If it has changed, reread the latest state and check the report against it again.
5. **Review all three files together and finalize the update.** Put the changes in one commit and use a regular push.

If the push is rejected, check the latest state and try again.

**Distinguish the integrator’s work in progress from the finalized state in the shared destination.**

<div class="page-break"></div>

<h1 align="center">13. Small-Scale Experiment Method</h1>
<p class="slide-subtitle">Reproduce the problems and exercise the proposed workflow using seven fixed cases</p>

| Experiment component | What we did |
| --- | --- |
| Environment | Created separate Git repositories in a temporary area |
| Operations | Wrote files, committed changes, created branches, merged, cloned locally, and pushed |
| Comparisons and checks | Compared with direct updates and checked for stale baselines, edits in progress, and competing pushes |
| Assertions | Checked that results were preserved, open decisions stayed open, state was unchanged on rejection, and Git returned the expected exit codes |
| Evidence | Saved shared records, individual reports, diffs, history, and JSON results |

**We determined the outcomes of the semantic comparisons from each case’s assumptions and supplied them to the script.**

Results such as implementation completion and operating system verification were fictional. We did not test real work by multiple people or multiple AI agents.

<div class="page-break"></div>

<h1 align="center">14. Experiment Results: Preserving Work and Decisions</h1>
<p class="slide-subtitle">Behavior observed in cases 01–04</p>

| Case | Problem or condition | Result observed with the proposed workflow |
| --- | --- | --- |
| 01 Stale full copy | The record of A’s implementation completion disappears | Preserved both A’s and B’s results |
| 02 Conflicting decisions | SQLite and JSON produce a text conflict | Kept both proposals, left the decision open, and kept dependent work on hold |
| 03 Changed assumptions | The v2 specification and the v1 passing result coexist after a conflict-free merge | Preserved the v1 result and left v2 awaiting verification |
| 04 Late report | A report of v1 completion arrives after a change to v2 | Stopped the update based on the stale baseline, identified what the report applied to, and checked it again |

**We were able to keep old reports and check what they meant in the current state.**

These results used the comparison judgments specified for each case.

<div class="page-break"></div>

<h1 align="center">15. Experiment Results: Detecting Changes and Publishing</h1>
<p class="slide-subtitle">Behavior observed in cases 05–07</p>

| Case | Condition | Observed result |
| --- | --- | --- |
| 05 Uncommitted edits | HEAD is unchanged, but someone is editing the shared records | Stopped the update and preserved the existing edits |
| 06 Update after comparison | Another commit lands before the update is applied | Detected the baseline change, checked again, and preserved both results |
| 07 Competing pushes | A push from another clone uses stale history | Git rejected the regular push and preserved the earlier update in the shared destination |

**All seven cases produced the defined expected results.**

Seven is the number of cases checked. It does not measure the success rate on unseen cases or the ability to detect contradictions automatically.

<div class="page-break"></div>

<h1 align="center">16. Conditions for Use and Remaining Limitations</h1>
<p class="slide-subtitle">Define what the proposed workflow can handle</p>

| Condition for use | Remaining limitation |
| --- | --- |
| Give contributors and the integrator separate workspaces | Unrestricted concurrent writes to the same workspace are unprotected |
| Assign one person to update the shared records | The workflow relies on an agreement. No lock enforces it |
| Compare against a committed baseline | An interruption can still occur between the check and the write |
| Read the finalized commit at the shared destination | Recovery after an interrupted write or a handoff between integrators remains untested |
| Read the evidence and assumptions before making a judgment | People or AI agents can still miss differences in meaning |

**These results inform the next trial of the minimal workflow.**

<div class="page-break"></div>

<h1 align="center">17. Next, Try It with Actual Contributors</h1>
<p class="slide-subtitle">Assess the effort involved and what gets missed without supplying predetermined answers</p>

We are considering a trial in which two independent contributors and an integrator carry out a short task.

| What to observe | What to check |
| --- | --- |
| Effort to write reports | Can contributors record the baseline, scope, and evidence without undue effort? |
| Integration time | Do comparisons or holds slow the work down? |
| Missed assumptions | Can readers tell which specification and version a result applies to? |
| Unnecessary holds | Can independent results still be incorporated? |
| Preservation of existing information | Are unrelated status details and decision rationales preserved? |

**Assess effectiveness and effort before deciding where to use the workflow and whether to adopt it formally.**

<div class="page-break"></div>

<h1 align="center">18. Summary and Q&A</h1>
<p class="slide-subtitle">Preserve results and decision rationale so the work can continue</p>

- **Assign a single integrator and check reports against the latest state.**
  Apply each independent result to the relevant part of the record and avoid replacing whole files with stale copies.
- **Look for differences in decisions and assumptions as well as Git conflicts.**
  Check which version and target a “complete” status applies to.
- **Keep both proposals when decisions conflict, and identify who will decide and what needs checking next.**
  Put dependent tasks on hold so independent work can continue.

We checked the procedure in seven cases. The next step is to assess how well it works and how much effort it takes with actual contributors.

**Reference materials** — `DESIGN.md`, `REPORT_TEMPLATE.md`, `results/run-02/RESULTS.md`
