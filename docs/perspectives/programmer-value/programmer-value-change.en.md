---
genpdf:
  format: slides
  title: Where Does a Programmer's Value Shift in the AI Era?
  subtitle: From working speed to the decisions programmers can be trusted to make
  author: SRA, Inc.
  date: 2026-05-03
  page_numbers: true
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    header_align: center
---


<style>
body .cover .title { margin-top: 70px; font-size: 52px; }
body .cover .subtitle { font-size: 34px; margin-bottom: 18px; }
</style>

<!-- slide -->
<h1 align="center">Where Does a Programmer's Value Shift in the AI Era?</h1>

---

<h2 align="center">From working speed to the decisions programmers can be trusted to make</h2>

1. Work is already getting faster
2. The question goes beyond “How fast can you write code?”
3. Old evaluation criteria
4. New evaluation criteria
5. The value of experienced programmers
6. Training beginners
7. Changes in how teams are organized
8. Changes in management metrics
9. A survival strategy for individuals
10. Summary

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Work Is Already Getting Faster</h1>

---

These slides present the author's reflections on how to evaluate judgment, review, and training in AI-assisted development. They do not report measured productivity gains across all development environments.

We consider the value of programmers starting from situations where AI speeds up tasks such as drafting code.

Drafting implementations, writing routine code, and proposing fixes can be done much faster than before.

<aside class="callout callout-note">
<strong>Premise</strong>
<p>These slides set aside the question of whether AI speeds up the work. They examine where programmers&#x27; value shifts once the work is already faster.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Change the Question</h1>

---

In the AI era, we need to ask more than  
“How fast can you write code?”

These questions become more important.

- What can you be trusted to handle?
- How much can you decide on your own?
- What level of quality can you take responsibility for?
- What risks can you explain?

<aside class="callout callout-success">
<strong>The Shift in Value</strong>
<p>Value shifts from working speed to the scope of the decisions you can be trusted to make.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Old Evaluation Criteria</h1>

---

Until now, readily visible measures of output and effort tended to be rewarded.

- Writing a lot of code
- Implementing things quickly
- Knowing a wide range of syntax and libraries
- Being able to keep working for long stretches
- Quickly turning instructions into working code

<aside class="callout callout-warning">
<strong>Limits</strong>
<p>These abilities will still have value. Where AI can supplement them, they will become less scarce.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">New Evaluation Criteria</h1>

---

What will matter now is the quality of the deliverables and whether decisions can be reproduced.

| What to evaluate | What to look for |
| --- | --- |
| Specification quality | Can you reduce ambiguity? |
| Review quality | Can you spot risky implementations? |
| Verification design | Can you define the tests that are needed? |
| Explainability | Can you explain the reasoning behind your decisions? |
| Reduced rework | Can you reduce confusion at later stages? |

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">The Value of Experienced Programmers</h1>

---

Experienced programmers bring more than the ability to write code quickly.

- Give structure to ambiguous requirements
- Specify requirements in enough detail to hand them to AI
- Turn issues flagged by AI into design proposals worth considering
- Compare the trade-offs among several options
- Reassess AI's answers and choose what fits the constraints of the project

<aside class="callout callout-note">
<strong>Where Experience Still Matters</strong>
<p>AI can identify problems and suggest workarounds. People still decide what to ask next and which option to adopt.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Training Beginners</h1>

---

Even beginners can use AI to draft code.  
That is precisely why the way they learn needs to change.

!columns{divider}
:::column
### Training That Matters More

- Give learners more practice reading code than writing it
- Emphasize questioning code over simply running it
- Emphasize fixing code over getting it finished
- Have learners explain their implementation choices
- Use reviews by experienced programmers to teach how decisions are made
:::
:::column
### When These Opportunities Are Scarce

- Ask AI to review the reasoning behind decisions
- Ask AI to identify gaps in what the tests cover
- Ask AI to raise questions about the diff
:::
!end-columns

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Changes in How Teams Are Organized</h1>

---

The division of responsibilities within teams will also shift away from a focus on implementation.

!columns{divider}
:::column
### Previous Focus

- Receive requirements
- Carry out the implementation
- Check the implementation in review
- Release
:::
:::column
### Focus After Adopting AI

- Clarify the specifications
- Plan how AI will generate code
- Verify the output with the expectation that it will vary
- Record acceptance criteria and the reasoning behind decisions
:::
!end-columns

<aside class="callout callout-note">
<strong>What Changes</strong>
<p>The roles remain, while the team&#x27;s focus shifts from implementation to decision-making. Verification and decisions about what to accept help manage variability in AI-generated output.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Changes in Management Metrics</h1>

---

In the AI era, code volume and hours worked alone give an incomplete picture.

Metrics to watch.

- Rework rate
- Quality of review findings and the rate at which they are resolved
- Risks identified by tests
- Clarity of specifications
- Documentation of acceptance criteria and the reasoning behind decisions
- Workflows that team members can reproduce

<aside class="callout callout-success">
<strong>What to Evaluate</strong>
<p>Look beyond individual working speed to the quality of decisions and verification, and to how consistently the team can repeat its process.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">A Survival Strategy for Individuals</h1>

---

The author expects the ability to use AI to become a prerequisite in more situations.

What will set you apart is your ability to decide what to delegate to AI and what to take on yourself.

- Put the objective and constraints into words before handing the work to AI
- Check the decision criteria before adopting the output
- Question AI's answers and ask follow-up questions
- Record why you chose to adopt the output
- Use failures to refine what you ask and how you verify the answers next time

<aside class="callout callout-note">
<strong>What to Aim For</strong>
<p>Go beyond using AI and learn to design how you work with it.</p>
</aside>

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Summary</h1>

---

AI makes the ability to write code quickly less scarce.  
Programmers still bring value.

Value shifts to these areas.

- Defining what should be built
- Designing how to delegate work to AI
- Verifying quality with the expectation that generated output will vary
- Explaining acceptance criteria and the reasoning behind decisions
- Taking responsibility for the deliverables

<aside class="callout callout-note">
<strong>Conclusion</strong>
<p>Value shifts from working speed to the scope of the decisions you can be trusted to make.</p>
</aside>
