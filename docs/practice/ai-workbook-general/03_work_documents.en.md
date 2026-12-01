# Creating and Updating Work Documents: How to Ask AI

Try applying what you practiced in “Try It First: How to Ask AI” to creating and updating work documents. You’ll practice tasks you can repeat using examples such as announcements, meeting materials, procedure guides, and activity reports.

## Start with Just One Example

Start by reading the steps below, “Distinguish the Roles of Your Documents,” the example you choose, and “Completion Criteria for This Exercise” at the end. You can read the other examples and the section on adapting them to your work when you need them.

- I want to write a short announcement → 1. Write a Short Explanation from Source Material
- I want to correct outdated dates, times, or information → 2. Update Dates or Information in an Existing Document
- I want an overview of a long explanation → 3. Summarize a Detailed Explanation
- I want to add something that has been decided → 4. Add a New Item to an Existing Document
- I want to make several records consistent → 5. Put Information from Multiple Sources into a Common Format
- I want to check a document before sharing it → 6. Check a Finished Document Against Its Sources

If you’re unsure, choose 1. and find one short source document whose contents you can verify yourself. Describe the audience and purpose in one sentence. You can start by entering “No sample” for the writing sample. If you don’t have any material to use, try the fictional announcement in 01 first.

Use the prompts and give text or files to AI in the same way as in “Try It First: How to Ask AI.”

1. Choose the sample prompt you want to use.
2. Copy the text in the prompt block into the AI input field.
3. Replace each line that begins “Delete this line” with the specified text or information.
4. Review the contents and send the prompt.

You can also provide long texts as files. In that case, see “Additional Notes: Dragging and Dropping Files” in 01 and tell the AI each file’s name and role. Follow your organization’s rules when handling confidential company information, personal information, and similar material.

## Distinguish the Roles of Your Documents

In this exercise, you’ll use documents in the following roles. Prepare the materials listed in the example you choose.

- Document to create or update: The document you’ll add to or revise.
- Writing sample: A reference for headings, length, and format. The sample may contain old dates or details from another project. Use the source material for the current facts.
- Source material: Confirmed announcements, approved procedures, activity records, and other documents you can use to verify what you write.

For your first attempt, paste the text of the source material or provide it as a file. If you give the AI only a URL, it may be unable to read the text on the linked page.

Once you have a result, use the example’s “What to Check” section to compare it with the source material, then go to the completion criteria at the end. If you stop partway through the review, record the example number, the materials you used, what still needs checking, and who to check with next.

## 1. Write a Short Explanation from Source Material

### When to Use It

Use this when you want to turn detailed material, such as information about a new internal service, into a short explanation that tells readers what they need to know. Draft the explanation first, review it, and then add it to the announcement or meeting materials.

Identify your audience and what you want to communicate, and gather the source material. If you want to match an existing writing style, provide one sample, such as a previous announcement.

### How to Ask

**Prompt**

```text
Write a short explanation based on the source material below.
Use the “Audience and Purpose” to guide a heading and a 3–5 sentence explanation.
Explain what the announcement is about, how it affects readers, and what they need to know. Stay within the information provided by the source material.
Do not add claims about benefits or assessments that the source material does not contain. Keep dates, numbers, proper names, and conditions for applicability accurate.
Use the sample only as a reference for length and writing style. Do not use its contents as current information.
If information needed for the explanation is missing, list it separately as something to verify and avoid guessing.

[Audience and Purpose: Start]

Delete this line and say who will read the explanation and what you want them to understand. For example, “I want employees who are new to the internal service to know what they can use it for and how to apply.”

[Audience and Purpose: End]

[Source Material: Start]

Delete this line and insert the full text of the announcement or document on which the explanation will be based.

[Source Material: End]

[Writing Sample: Start]

Delete this line and insert one sample. If you don’t have one, write “No sample.”

[Writing Sample: End]
```

### What to Check

Check whether readers can tell what the announcement is about and how it affects them. Compare it with the source material to make sure the meaning and conditions are intact and that no details from the sample have slipped in.

### Why Ask This Way

The source material alone gives the AI little guidance about what to emphasize. Providing the audience and purpose and distinguishing the source material from the writing sample lets you specify both what to cover and how to write it.

## 2. Update Dates or Information in an Existing Document

### When to Use It

Use this when, for example, you want to reuse a previous meeting notice with the date, time, and location of the upcoming meeting. Prepare the document to update, the latest confirmed information, and a list of the fields that may change.

### How to Ask

**Prompt**

```text
Update the existing document below using the latest confirmed information.
You may change the meeting name, date and time, location, and instructions for joining.
Flag any field whose current information cannot be verified as “Unconfirmed.” Avoid guessing or carrying over old information as if it still applied.
Keep the rest of the text as written. Flag any conflicts with the latest information for review.
Show the updated document first, then the fields you changed with their before and after values, and finally anything that still needs to be verified.

[Existing Document: Start]

Delete this line and insert the full text of the meeting notice you want to update.

[Existing Document: End]

[Latest Confirmed Information: Start]

Delete this line and insert the confirmed meeting name, full date and time, location, and instructions for joining.

[Latest Confirmed Information: End]
```

### What to Check

Check the date, time, location, and instructions for joining one by one against the latest information. Look for outdated details and unintended changes to text outside the requested update. For an online meeting link, compare the URL text and open the link to verify it.

### Why Ask This Way

“Update this for the upcoming meeting” leaves the scope of the changes and the status of the information unclear. Identifying the source of the updates, the document to update, and the fields that may change reduces unintended edits and the reuse of outdated information.

To use this prompt with another document, replace “meeting name, date and time, location, and instructions for joining” with the fields you want to update in that document.

## 3. Summarize a Detailed Explanation

### When to Use It

Use this when you want to add an overview at the beginning of a procedure guide or shorten a long explanation for meeting materials. In this example, you’ll write an overview that gives readers a sense of the whole process before they read the detailed procedure.

### How to Ask

**Prompt**

```text
Write an overview for the beginning of the procedure guide below in no more than five bullet points.
The audience is people performing this task for the first time. Summarize the purpose, intended users, main stages of the work, prerequisites, and important precautions using only what the original guide says.
Make clear that readers must consult the body of the guide for the actual steps. Avoid giving the impression that the overview alone is enough to complete the task.
Keep conditions for applicability or exceptions if leaving them out would change the meaning. If the overview cannot fit within the specified number of bullet points, explain why.
Do not add steps or conditions that are absent from the original guide.

[Procedure Guide: Start]

Delete this line and insert the full text of the procedure guide you want to add an overview to.

[Procedure Guide: End]
```

### What to Check

Compare the overview with the body of the guide. Check that it conveys the purpose and sequence of the work and includes the necessary conditions and precautions. Check whether someone reading the overview might start the work in the wrong order or under the wrong conditions.

### Why Ask This Way

What you keep in a summary depends on why you’re writing it. Distinguishing an overview from operating instructions lets you keep it short while preserving the necessary conditions.

## 4. Add a New Item to an Existing Document

### When to Use It

Use this when you want to add a new decision to meeting materials or an activity report. In this example, you’ll add one newly agreed task to the “Upcoming Plans” section of an activity report.

### How to Ask

**Prompt**

```text
Use the separate Additional Information field to add one item at the end of the “Upcoming Plans” section in the activity report below.
Briefly state what the work involves, who is responsible, and the deadline, using only the additional information provided.
If the assignee or deadline is still undecided, write “To be determined” and leave the decision open.
Follow the existing headings and writing style. Adjust the table of contents or numbering as needed to accommodate the addition.
If the same task is already listed or you cannot find “Upcoming Plans,” tell me and leave the report as it is.
Limit changes to the existing text to adjustments needed for consistency, such as numbering.
Show the full revised text first, then the changes, and finally anything that needs to be verified.

[Activity Report: Start]

Delete this line and insert the full text of the activity report draft.

[Activity Report: End]

[Additional Information: Start]

Delete this line and insert the details of the newly agreed task, who is responsible, and the deadline. Indicate which items are still undecided.

[Additional Information: End]
```

### What to Check

Check that the addition matches what was decided and that the assignee and deadline were drawn from the information you provided. Look for duplicate content, inconsistencies in the table of contents or numbering, and unintended changes to existing explanations.

### Why Ask This Way

Adding an item can affect the numbering and the overall structure. Specifying where to add it and which changes are allowed helps preserve the existing content.

## 5. Put Information from Multiple Sources into a Common Format

### When to Use It

Use this when, for example, you want to put progress notes from several people into a consistent format for review at a meeting. Gather the notes you want to consolidate and group them by person or task.

### How to Ask

**Prompt**

```text
Put the progress notes below into a common format for review at a meeting.
For each task, use this order: “Task Name / Assignee / Status as of / Current Status / Issues / Next Action / Deadline.”
For anything missing, write “Not specified.” Do not infer assignees or deadlines.
Preserve task names, dates, numbers, and proper names as written in the original notes.
Keep notes separate even if they appear to describe the same task. Flag any overlap or discrepancies for review.
Add the name of the original note at the end of each entry.

[Progress Notes: Start]

Delete this line and insert the notes you want to consolidate, separating them so that each note’s name and author are clear.

[Progress Notes: End]
```

### What to Check

Compare the entries with the original notes one by one. Check for omitted tasks and details mixed in from another person’s report. Make sure differences in reporting dates or times are preserved and that the meaning of each status is intact. For example, “Under consideration” should not become “Decided.”

### Why Ask This Way

A consistent format makes comparison easier. If the AI fills in missing fields, though, the report can misrepresent the actual situation. Leaving missing information visible and keeping a reference to the original notes lets you verify what you need to.

## 6. Check a Finished Document Against Its Sources

### When to Use It

Use this when you’ve finished an announcement, meeting materials, a procedure guide, or an activity report and want to check for omissions or discrepancies before sharing it. Prepare the final draft, the sources you used to create it, and the items you intended to include.

### How to Ask

**Prompt**

```text
Check the final draft below against the items to include and the source material.

- Are any required items missing or duplicated?
- Has any outdated or out-of-scope information slipped in?
- Do dates, numbers, proper names, assignees, deadlines, and URLs match the source material?
- Have summaries or rewording changed the meaning, the conditions, or which items are decided or still open?
- Are there any inconsistencies in the headings, table of contents, or numbering?
- Are there any blanks or notes to the author left in the draft?

Organize the results as “Item Checked / Finding (Matches, Does Not Match, Cannot Verify) / Evidence from the Source Material / Suggested Correction.”
If the documents do not provide enough information, mark the item “Cannot Verify” and avoid guessing.
Check whether the URL text matches separately from whether the link actually opens. Mark links you haven’t opened as “Access Not Verified.”
Show only the review results first. Leave the final draft as written.

[Final Draft: Start]

Delete this line and insert the full text of the document you plan to share.

[Final Draft: End]

[Items to Include: Start]

Delete this line and insert the items that must be included, the period covered, and the scope of the work.

[Items to Include: End]

[Source Material: Start]

Delete this line and insert the announcements, approved procedures, activity records, and other materials used to create the draft. Separate them by document name.

[Source Material: End]
```

### What to Check

Check the evidence the AI cites against the sources yourself. Verify items marked “Matches” too, and follow up on “Cannot Verify” items with the person responsible or by consulting official documents. Open the URLs to check them as well.

This review checks whether the draft agrees with the materials you provided and is internally consistent. Separately, verify that the source material itself is current and that the procedures or explanations reflect how the work is actually done. After revising the text, check line breaks, text size, links, and similar details in the actual email, PDF, slides, or other format you’ll share.

### Why Ask This Way

The finished draft alone cannot show what you meant to include but left out. Giving the AI the intended items and the source material, then reviewing its findings first, makes it easier for you to decide what to revise.

## What to Reflect on After Trying an Example

Think about these questions for the example you tried.

- What did you ask the AI to create, update, or check?
- Did you identify the document to create or update, the writing sample, and the sources for the content when you provided them?
- Did you specify which parts to keep as written?
- When you compared the result with the source material, what did you correct or verify?

You can finish the work over several requests. Review each result, follow up with requests such as “Keep this condition” or “Revise only this part,” and incorporate the content you’ve verified into the document.

## Adapting the Examples to Your Own Work

First, decide whether the task you’re having trouble with is closest to explaining, updating, summarizing, adding an item, standardizing a format, or checking against sources. In the example you choose, adapt the document names, input fields, fields to update, and conditions to keep together.

- Short explanation: Replace the internal service announcement with a service introduction or a work request. Specify who will read it and what you want them to understand or do.
- Information update: Replace the meeting notice with a duty roster or work schedule. Specify which fields may change, such as the dates, assignees, or locations.
- Summary: Replace the procedure guide with a research report or meeting notes. Adjust what you retain to suit the reader’s purpose. For meeting notes, for example, keep “Decisions, Open Items, and Next Actions.”
- New item: Replace the activity report with a handover document or explanatory materials. Specify where to add the item and which parts of the existing document may be changed.
- Common format: Replace the progress notes with inquiry records. Adapt the fields to include, for example, “Inquiry Details, Date Received, Assignee, Status, and Next Response,” and keep the original record names.
- Check against sources: For any type of document, provide the final draft, the source material, and the items you intended to include.

## Completion Criteria for This Exercise

The exercise is complete when you’ve tried one example with your own materials and can explain the three points below. If anything remains unverified in your actual work, hold off on sharing the document as final and decide what to check and whom to ask.

- Which document you set out to create or update, and which materials you used as sources or writing samples.
- What you kept or revised after comparing the AI’s result with the source material, and why.
- What remains to be verified and whom you’ll check with. If everything is resolved, explain what you checked before deciding the work was complete.

For example, if you updated a meeting notice, an explanation like this is enough to complete the exercise: “The date, time, and location now match the confirmed information, and I kept the agenda as written because it was outside the scope of the update. The instructions for joining are still unconfirmed, so I’ll check with the organizer before sharing the notice.”
