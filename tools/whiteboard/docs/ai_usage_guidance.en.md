# Guidelines for Using AI Effectively

Use AI to transform materials, assist with reviews, and compare outputs while keeping overall ownership of the work with people.

Under these guidelines, AI produces intermediate deliverables that people can review before finalizing the work.
People decide what to adopt, retain accountability, set priorities, and make business decisions.

## 1. Have AI Create the First Draft

Start by having AI organize input such as requirements, images, existing code, and notes.

Example:

```text
Draft pre-specification notes based on these requirements.
List open issues, assumptions you made, and items that need confirmation separately.
```

At this stage, ask AI for a draft that people can review before the work is finalized.

## 2. Have AI Convert Materials

AI is good at converting material from one format to another.

Examples:

- Create pre-specification notes from a requirements `.txt` file.
- Create the three-document set from the pre-specification notes.
- Create an implementation prompt from the three-document set.
- Generate pre-specification notes from source code for review.
- Create explanatory materials from the three-document set.
- Create an internal presentation from a procedure guide.

Each conversion can introduce new information or distort existing information.
Review the output after each conversion.

## 3. Have AI List Items to Review

Ask AI to flag potential problems and leave judgments about correctness to people.

Example:

```text
Review this three-document set.
List inconsistencies, open issues, specifications that AI may have inferred, and potential bugs.
List items that require human judgment separately.
```

Use AI to narrow down what people need to check and leave the decisions to them.

## 4. Have AI Compare Materials

Use AI to show how proposals differ, what changed between versions, and how the implementation maps to the specification.

Example:

```text
Which items in the three-document set does this implementation cover?
List unimplemented requirements, functionality outside the specification, and functionality that deviates from the specification separately.
```

This helps when analyzing or porting an existing application.

## 5. Have AI Adapt Explanations for the Audience

Once the technical outline is in place, use AI to tailor the explanation to its intended audience or format.

Examples:

- For developers
- For administrators
- For an internal demo
- For beginners
- For a README included in the distribution
- For a presentation script

Example prompt:

```text
Rewrite this explanation for colleagues who are seeing it for the first time, without overstating what it can do.
```

## Basic Principles

```text
Use AI to create, convert, list, compare, and rephrase material.
People decide what to adopt, retain accountability, set priorities, and make business decisions.
```

Refining prompts alone will only take you so far.
A faster way to use AI effectively is to break its output into intermediate deliverables that people can review.

## Other Applications

This approach applies to application development and to the following tasks.

- Understanding existing code
- Porting software
- Writing procedure guides
- Creating internal explanatory materials
- Supporting reviews
- Taking inventory of specifications
- Creating training materials
- Producing small tools at scale

## What to Try Next

Try these steps in order.

1. Try building 3–5 more small applications.
2. Generate the three-document set from an existing application and have people review it.
3. Have AI create a table mapping the specification to the implementation.
4. Collect examples of failures.
5. Compile a list of risky patterns where AI tends to fill in gaps on its own.

Collecting examples of failures alongside successes makes the workflow more robust.
