# How to Write a Book with AI

This guide explains how to work with AI to plan a book, draft and check the manuscript, and deliver it to readers. It draws on experience co-producing a technical book and presents an approach that also applies to practical guides, explanatory books, educational materials, and fiction. The practices below grew out of that experience.

The author decides what the book should communicate, what to include, and when it is ready for readers. AI can raise questions, suggest alternatives, organize source materials, draft the manuscript and accompanying materials, and look for inconsistencies and gaps. The exchanges can also deepen the author’s own thinking, an important outcome of the collaboration.

Work in small pieces, review concrete results, and carry those decisions into the next round. This works better than generating the whole manuscript in one pass and calling it finished. Alongside the quality of the writing, check the accuracy of the content, the order in which readers encounter it, its consistency with figures and accompanying materials, and its readability in the formats readers will receive.

## The Roles of the Author and AI

The author’s most important responsibility is to stay involved in the book’s purpose and content throughout the project. When AI drafts a passage, the author checks what it means and what supports it, then decides whether they can stand behind it as written. If a passage is hard to understand or verify, revisit the research, consult someone with relevant expertise, or narrow the scope.

Ask AI to suggest approaches to planning and decisions as well. It can raise points the author has missed, look for omissions in existing materials, and compare structures. These contributions go beyond drafting prose. Keep track of which claims AI has presented plausibly and which have been checked against sources or the actual material.

| Task | Author’s responsibilities | What AI can handle |
| --- | --- | --- |
| Planning | Decide on the audience, purpose, perspective, and scope | Identify likely reader questions, propose structures, and flag gaps or excess in the scope |
| Content | Supply experience, claims, and points to explain, and decide what to include | Compare sources and prepare drafts, alternatives, and counterexamples |
| Editing | Decide on the depth, order, and style of explanations and which wording to retain | Look for repetition, inconsistent terminology, missing prerequisites, and incorrect references |
| Verification | Set verification criteria and assess the results and remaining limitations | Cross-check and test where feasible, and keep records |
| Production and publication | Decide whether the book is ready for readers and what to make public | Help produce e-books, figures, accompanying materials, and announcements |

The sources, files, execution environments, and external services available to AI vary by task. When AI reports that it looked something up, ran something, or checked how it was displayed, ask what it used and how much it checked.

## Set the Direction for the Book First

Before writing, describe the intended audience and what readers should gain in a few sentences. Calling a book “for beginners” leaves open what readers already know and what they will be able to do after reading. Be specific enough to explain the difference between where readers start and where they should end up.

Include the following in the writing brief.

- The intended audience and the knowledge or experience readers need before they start.
- What readers should understand or be able to do after reading the book.
- The topics the book covers and what falls outside its scope.
- How readers will use the book, such as reading it straight through, studying on their own, consulting it as a reference, or enjoying the story.
- Approximate length, chapter format, writing style, and distribution formats.
- Supporting sources, the date or version covered, and the environments to use for verification.
- Decisions that require the author’s review and tasks AI can proceed with on its own.

Treat the initial chapter count and length as estimates. If the book needs more explanation, revisit those estimates in light of the intended outcome and the demands on readers. For each addition, decide whether to incorporate it into an existing chapter, give it a chapter of its own, or broaden the book’s scope.

Save the agreed decisions in a writing brief so they are available outside the conversation. The brief can double as instructions for AI, provided a person can also read it and understand the current direction. If old and new requirements appear together, make clear which ones apply now.

## Build the Book’s Structure from Existing Materials

An author’s presentation slides, lecture notes, articles, records of past work, and personal notes show what they have considered important. When asking AI to organize them, have it cross-check the explanations and concrete examples as well as the headings in the source materials.

A table mapping sources to chapters helps reveal what is already explained, what is covered only briefly, and what is missing. Where slides relied on spoken explanation, add what readers need to understand the book on its own. If hidden slides or supplementary materials are included, state what was checked.

Use table of contents entries that tell readers what they can learn or look up in each chapter. If the growing volume of material makes the book harder to navigate, group chapters by topic or use. Choose among difficulty, use, and chronology according to how readers will use the book.

The best learning sequence may differ from the grouping that makes topics easy to find. In that case, keep the grouping and point readers to the chapters they should read first. Distinguishing “essential prerequisites” from “helpful related reading” lets readers decide when they need to consult another chapter.

## Write One Chapter Before Expanding to the Whole Book

Start with a representative chapter so the author can assess the depth and style of the explanations. For a technical book, include the purpose, required files, a working example, steps to run it, the expected result, the reasoning, and any caveats. For a practical guide, describe the situations readers will face, the specific steps, the reasons for decisions, and the conditions under which the guidance does not apply.

A successful chapter alone cannot establish that the approach will work across the book. Next, try it on several chapters of different kinds. Forcing chapters on basic concepts, procedures, and comparisons into the same format can lead to awkward repetition or inadequate explanations. Decide what every chapter needs and what can vary by chapter.

Then write in units whose content can be assessed, such as chapters or categories. Even when AI can produce a large manuscript, keeping the work in units readers and the author can review makes it possible to correct departures from the brief along the way.

## Repeat the Review and Revision Process

Specify what to review and what criteria to use. A question such as “Is this a good book?” makes it hard to tell what the assessment was based on or how much was checked.

| Criterion | What to check |
| --- | --- |
| Scope | Does the book cover everything readers need to reach the intended outcome? Do similar chapters duplicate one another? |
| Order | Does the book assume knowledge it has yet to explain? Are there circular dependencies between prerequisite chapters? |
| Depth | Beyond introducing terms, does the book explain why things work, when to choose each option, and how to handle failures? |
| Consistency | Do the text, figures, procedures, samples, and chapter references agree? |
| Reliability | Does the book distinguish facts, measured results, the author’s views, conjecture, and unverified points? |
| Prose | Do the explanations readers need flow naturally? Do stock phrases or repetition get in the way? |
| Reader experience | Can readers use the book and accompanying materials as intended and carry out the tasks they describe? |

Ask AI to give the location of each issue, explain why it matters, propose a fix, and provide supporting evidence. The author can accept the proposal, accept it with changes, defer it, or reject it. If an AI suggestion would expand the book’s scope, check how it serves the original purpose.

Distinguish “review” from “revision” in requests. Agree that a review-only request leaves the manuscript untouched and that an authorized revision comes with a report of what was changed and the results. This helps keep the manuscript in step with the author’s decisions. Recurring revisions can be delegated as a batch once the scope and criteria are agreed.

If the plan is to continue “until there are no more issues,” define what counts as done. For example, a round may end once the accepted issues are fixed, the agreed checks pass, and unverified items are recorded. AI can keep making new suggestions even after known defects have been fixed. Avoid making implementation of every suggestion a condition of completion.

## Develop the Text and Accompanying Materials Together

Even if a technical book’s prose is correct, readers cannot work through it if the printed code is incomplete or differs from the accompanying files. Treat worksheets for a practical guide, data for educational materials, and maps or character lists for fiction as separate deliverables that correspond to the text.

The more places you enter the same information by hand, the more likely it is to drift during revisions. Keep it consistent by pulling published code from the files that actually run, maintaining a table that maps chapters to accompanying materials, or generating the table of contents and chapter numbers together. Even with automation, make clear which source is authoritative.

Prepare examples so readers can set them up and run them. When explaining a change by comparing before and after, show exactly what changes and what result it produces. If a chapter is intended to be tried on its own, make it runnable without requiring readers to gather files from other chapters.

Collect shared setup instructions and target environments at the start of the book or in the guide to the accompanying materials. In each chapter, explain any conditions specific to that chapter. Mechanically repeating the same caveats can obscure the explanations readers need.

## Check Content and Presentation Separately

What verification establishes depends on what you check. Confirming that a file exists, that a program starts, that the documented procedure works, and that readers get the same result in their own environments are distinct checks.

| Verification stage | What to check | Examples of what to record |
| --- | --- | --- |
| Content cross-check | Quotations, numerical values, terminology, and included materials agree with their sources or underlying data | Source and location, version checked, and comparison results |
| Structure check | Required items, chapter numbers, reference targets, and the table of contents are in place | Number of items checked and any omissions or duplicates found |
| Execution or reproduction | Procedures, calculations, and code produce the expected results | Environment, inputs, how the check was run, and results |
| Output format check | Text and figures are readable and page breaks work in the e-book or printed version | Format, reading app, locations checked, and screenshots |
| Check from the reader’s perspective | The instructions and accompanying materials alone are enough to reach the intended goal | Where the reader got stuck, what explanation was needed, and the result after revision |

Code can be present in the manuscript file and still appear blank in an e-book because of text color or pagination settings. A successful content cross-check still needs to be followed by a display check in the distribution format. Choose conditions likely to cause problems for the book, such as light and dark themes, different screen widths, long code blocks or tables, and how images appear.

Capture figures and screenshots from the actual materials or interfaces they illustrate. If you edit them for readability, keep the originals and check that the edits preserve the information the explanation depends on. Present conceptual diagrams or imagined views in a way that readers can distinguish from actual screens.

For environments you have not checked, distinguish expected behavior from behavior you have verified. Likewise, when only prose or whitespace changes, record a check that the underlying content still matches separately from a test you actually reran.

## Edit the Prose in the Author’s Voice

To make the writing sound natural, first establish what the book should convey. Be specific about the author’s experiences and judgments, and cut vague praise, repeated openings, and conclusions that recur after every explanation. Add the reasoning or example readers need next in place of material they already understand.

When AI tightens prose, it can drop conditions, exceptions, or nuances that matter to the author. After editing, check both readability and meaning. Even when asking AI to “make it sound natural,” specify that it should preserve the facts, conclusions, and degree of certainty.

Do not add first-person accounts of things the author never did or invent remarks attributed to people without verifying them. Draw on the author’s own experience for personal accounts, and present invented examples as fictional.

## Keep Records That Sustain a Long Project

Managing a book entirely in a long conversation makes it easy to lose track of agreed requirements and decisions made along the way. To resume work, you need records that show the current direction, the manuscript, why decisions were made, and what the checks found.

| Record | What to keep |
| --- | --- |
| Writing brief | Audience, intended outcome, scope, style, common chapter elements, and production constraints |
| Structure and mappings | Chapter purposes, prerequisites, related chapters, and links to sources and accompanying materials |
| Decision log | Choices made, reasons, and items that must stay as agreed |
| Next steps | Current state, what to do next, and points to keep in mind when resuming |
| Outstanding issues | Unverified points, material to address later, and items to revise after publication |
| Verification log | Version checked, environment, method, results, and what was left unchecked |

Choose filenames that fit the project. For example, you could keep the writing brief in `prompt.md`, information for resuming work in `NEXT.md`, decisions in `DECISIONS.md`, and outstanding issues in `backlog.md`. For a small book, a single project document may be enough to start.

Keep the manuscript and accompanying materials under version control so you can compare them before and after major changes. When delegating revisions to AI, specify which files are outside the scope and which wording the author has finalized. If you move a chapter, check the effects on references, accompanying materials, figures, and the table of contents as well as the main text.

## Prepare the Edition for Publication

Before publication, check that the manuscript, e-book, accompanying materials, and description all refer to the same edition. Make sure the cover, author and publisher names, edition designation, target audience, and verified environments also agree. Keep internal working records separate from the materials readers receive.

For a preview edition, explain what readers can use and what still needs checking or revision. State specifically what readers can do with this edition. Avoid both implying that unchecked material has been verified and saying only that the edition is unfinished.

Asking AI to prepare a manuscript or distribution files and publishing them externally are separate tasks. Handle uploads, sign-up pages, and website listings according to the service and the scope of the request. There is no need to ask repeatedly for permission to do work already delegated. A request to prepare a manuscript alone does not authorize publication.

Document sources for quotations, terms of use for images and data, how the author and publisher are credited, and disclosures about AI use as appropriate for the materials and distribution channels. Have AI compile a list of sources and items to check so the author can compare it with the materials actually used.

## Example of an Initial Request

Fill in the square brackets below to communicate the planning and production criteria. For anything you have yet to decide, ask AI to suggest options and explain the reasons for choosing among them.

> Let’s create a book about [topic] for [intended audience]. By the end of the book, readers should achieve [intended outcome].
>
> The source materials are [materials]. Distinguish passages that draw on my experience or opinions from factual claims to verify against the sources. If you add information beyond what the materials cover, state the evidence or assumptions behind it.
>
> First, propose a table of contents and give the purpose, prerequisites, and scope of each chapter. Point out overlaps and gaps. Once we agree on the structure, draft one representative chapter. I’ll check the depth of the explanations and the writing style before we expand to the rest of the book.
>
> As you write, prepare [required examples or accompanying materials] and keep them consistent with the text. When reviewing, identify the passage, explain why it presents a problem, and suggest a fix. When adding content or changing direction, respect [decisions reserved for the author].
>
> Run checks using [environment and method], and record what you verified and what remains to be checked. Before publication, we’ll read the book in [distribution format] and check the figures, code, tables, and reference targets as well. Save the work in [location].

When requesting a revision, you can narrow the scope as follows.

> For this revision, work on [chapters or items in scope]. Improve [points to change] and preserve [content to retain]. Keep the affected text, figures, and accompanying materials consistent, and report what you changed, which checks you performed, and which checks remain.

## Adapt Verification Criteria to the Kind of Book

For technical books, working examples, corresponding screenshots, and the environments in which examples were verified are important evidence. For practical guides, check the conditions under which the procedures work, any exceptions, and where readers might struggle to make a decision. For research-based or explanatory books, check how claims relate to the source material, what time period the book covers, and whether it includes opposing views.

In fiction, more decisions depend on considerations beyond factual accuracy. The author decides characters’ motivations, point of view, the passage of time, the narrative voice, and what to leave unexplained. AI can find inconsistencies in the story and places where readers may get confused. Give it criteria specific to the work so it leaves intentional gaps where they serve the story.

For any kind of book, use actual production work to assess how much time AI collaboration saves and how much it improves quality. Look at the time spent on reviews, checks, and rework as well as the first draft. That will help you decide what to delegate next.

## Lessons from Co-Producing a Book and Considerations for Applying Them

In producing the technical book that gave rise to this approach, we repeatedly revised the list of chapter topics and filled gaps by comparing it with existing seminar materials. As the content grew, we organized it into categories and identified prerequisite and related chapters. We prepared standalone samples and examples showing changes, and worked to keep the text, figures, accompanying materials, and e-book in sync.

The growing number of topics also made the book harder to navigate, repeated explanations became tedious, and code could be hard to see in the e-book even when the manuscript data was correct. These issues showed why the author needs to inspect the actual output after generation, flag problems, investigate their causes, and revise the work.

Records of execution tests and cross-checks do not establish that the author reviewed every chapter or that checks covered every reading environment and operating system. What carries over from this project is the practice of recording the scope and limits of verification. It offers a starting point for setting criteria suited to each book’s readers and content, with no guarantee of the same results in other fields or books.
