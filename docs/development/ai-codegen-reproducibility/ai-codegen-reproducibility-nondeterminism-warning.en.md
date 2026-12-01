---
genpdf:
  format: slides
  title: Nondeterminism in AI Code Generation
  subtitle: Reproducibility Risks and Operational Considerations
  author: SRA, Inc.
  date: 2026-04-30
  copyright: 2026 SRA, Inc.
  font_size: 22pt
  page_numbers: true
---


<style>
body .cover .title { margin-top: 70px; font-size: 52px; }
body .cover .subtitle { font-size: 34px; margin-bottom: 18px; }
</style>

<!-- slide -->
<h1 align="center">1. AI Code Generation Is Not Always Reproducible</h1>

---

- Generative AI can be an effective aid for writing code
- The same instructions can produce different results
- Quality variation poses a risk in large-scale use, automated workflows, and production deployments
- Being able to verify the code matters more than being able to generate it

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">2. AI Code Generation Is Nondeterministic</h1>

---

Do not assume that a generative AI service will always produce identical code from identical input. The result depends on factors such as the model, settings, input, execution infrastructure, and the state of the tools.

- The same prompt can produce different implementations
- Small changes in wording can affect code quality
- Updates to the model or service can change the results
- The generated code can look plausible and still be wrong

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">3. Reducing Variability Cannot Fully Fix the Output</h1>

---

Even with settings chosen to make AI responses as consistent as possible, the generated code can differ from one run to the next.

- Some generative AI services and APIs provide settings to reduce response variability
- Even with these settings, the results can vary between runs

<!-- slide -->
<div class="page-break"></div>
!font-size{17pt}

<style>
body > table { display: table !important; table-layout: fixed; width: calc(100% - 40mm) !important; }
body table td, body table th { overflow-wrap: anywhere; white-space: normal; padding: 0.3em 0.55em; }
</style>

<h1 align="center">4. Common Misconceptions</h1>

---

| Misconception | Reality |
|---|---|
| Reducing variability gives the same result every time | Full reproducibility is not guaranteed |
| If the code works, it is safe | Boundary conditions, maintainability, and vulnerabilities still need to be checked |
| AI-generated code requires less review | It can require reviewers to check more things |
| If it works well on a small scale, it will work just as well at scale | Technical debt can accumulate more readily at scale |

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">5. Main Sources of Nondeterminism</h1>

---

- The probabilistic nature of model inference
- Small differences in prompts or input context
- Updates to models, APIs, or inference infrastructure
- Differences in libraries or execution environments
- Different exploration paths taken by agentic tools

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">6. Nondeterminism Is Not Always a Problem</h1>

---

- It is natural for a single specification to yield multiple implementations
- If the final code meets the specification and can be verified, the variation poses little concern
- Weak specifications, tests, and reviews make quality variation harder to detect
- Different implementations become a problem when you cannot evaluate the differences

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">7. The View That Passing Tests Is Enough</h1>

---

- Human developers can also produce different implementations from the same specification
- Nondeterminism in AI-generated code can be viewed as another source of implementation differences
- Use black-box tests to check externally observable behavior against the specification and white-box tests to check internal structure
- One view is that the code can be accepted if it adequately satisfies both sets of tests
- This assumes that maintainability, design consistency, and security can also be verified

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">8. Risks in Practice</h1>

---

- Identical task instructions can produce different code changes
- Implementations can pass tests and still diverge from the design guidelines
- Error handling, input validation, and checks for execution permissions can be omitted
- There can be more code to review, increasing the cost of verification
- It can be hard to explain later why the code was written that way

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">9. What to Watch for at Scale</h1>

---

AI can be handy for small tasks, but the risks grow when it is used at scale.

- Variation in generated code quality accumulates
- Design, naming, and implementation practices become inconsistent
- Problems missed in review can persist for a long time
- Security weaknesses and maintainability problems can slip in
- Automation can make it harder to see where human judgment is needed

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">10. Tasks Where AI Is Easier to Use Safely</h1>

---

- Explaining existing code
- Drafting test cases
- Helping write small functions or routine code
- Investigating error messages
- Comparing refactoring proposals
- Tasks that people can understand and verify

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">11. Situations That Require Caution</h1>

---

- Code that handles authentication, authorization, billing, or personal information
- Critical logic involving cryptography, validation methods, SQL statements, or external communications
- Batch edits across many files, where changes can be missed or applied incorrectly
- Implementation requests based on ambiguous specifications (results can vary widely)
- Deploying generated output directly to production (high risk)
- Workflows that leave the rationale for generated output or code changes undocumented

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">12. Recommended Operating Practices</h1>

---

- Hold AI-generated code to the same quality standards as other code
- Record the prompt, model, settings, and output for each generation
- Apply changes in small units (this makes thorough review easier)
- Require tests, static analysis, and security checks
- Require human review in critical areas
- Record why candidates were accepted or rejected (for later review)

<!-- slide -->
<div class="page-break"></div>
!font-size{20pt}
<h1 align="center">13. Recommended Use of AI for Generating Candidates Only</h1>

---

Keep responsibility for design and quality separate from the variability of AI output.

- Allow AI to produce different versions of the code
- Accept only code that has passed human review, testing, and design assessment
- Use AI to draft candidate implementations during initial development
- Once accepted, maintain the code like any other code
- Avoid fully automated generation from specifications to production code (the risk is too high)

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">14. Adoption Checklist</h1>

---

- Have you defined which work AI may be used for?
- Do you have a rule against entering confidential or customer information?
- Is it clear who is responsible for reviewing generated code?
- Are tests and static analysis integrated into CI?
- Can you trace how the code was generated and why it was accepted?
- Is there an approval process before deployment to production?

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">15. Conclusion</h1>

---

Generative AI can improve development efficiency, depending on how it is used.
Its output can vary from run to run.
The following principles matter when using it.

- Use AI as a tool for proposing candidate implementations
- Ensure quality through verification
- Keep records, conduct reviews, and carry out audits when using AI at scale

<!-- slide -->
<div class="page-break"></div>
!font-size{11pt}
<h1 align="center">16. Related Research</h1>

---

- Ouyang, Zhang, Harman, Wang, "An Empirical Study of the Non-Determinism of ChatGPT in Code Generation", ACM TOSEM, 2025
  The study examined variation in output semantics, syntax, and structure for the models, tasks, and conditions included in the research. It does not establish the quality of all current models across all tasks.
  It shows that even settings that reduce variability do not guarantee full determinism.
  https://research-information.bris.ac.uk/en/publications/an-empirical-study-of-the-non-determinism-of-chatgpt-in-code-gene

- Mastropaolo et al., "On the Robustness of Code Generation Techniques: An Empirical Study on GitHub Copilot", 2023
  The study investigated how rephrasing natural-language prompts can change generated code even when the prompts mean the same thing.
  It discusses how variations in prompt wording affect code correctness and quality.
  https://arxiv.org/abs/2302.00438

- Liu et al., "Debt Behind the AI Boom: A Large-Scale Empirical Study of AI-Generated Code in the Wild", arXiv, 2026
  The study analyzed AI-generated code on GitHub at scale and tracked code smells and correctness issues.
  It discusses how AI-generated code can persist as technical debt.
  https://arxiv.org/abs/2603.28592

- Fu et al., "Security Weaknesses of Copilot-Generated Code in GitHub Projects: An Empirical Study", 2023
  The study analyzed security weaknesses in AI-generated code snippets found in real projects.
  It identifies the risk of introducing vulnerabilities in areas such as input validation, code execution, and the use of random numbers.
  https://arxiv.org/abs/2310.02059

- Pearce et al., "Asleep at the Keyboard? Assessing the Security of GitHub Copilot's Code Contributions", 2021
  The researchers had Copilot generate code for high-risk security scenarios and evaluated it for vulnerabilities.
  The study shows why generated output needs security review before it can be trusted.
  https://arxiv.org/abs/2108.09293

<!-- slide -->
<div class="page-break"></div>
!font-size{13pt}
<h1 align="center">17. Settings That Control Output Variability</h1>

---

- The availability of settings for adjusting output variability depends on the service, the model, and the API you use. Check the relevant official specifications for supported parameters and constraints.
  Even if you specify a low value, the service's specifications may not guarantee full reproducibility.

  References<br>
  https://developers.openai.com/api/reference/resources/responses/methods/create<br>
  https://learn.microsoft.com/en-us/azure/foundry/openai/reference<br>
  https://docs.anthropic.com/en/api/messages<br>
  https://docs.cloud.google.com/vertex-ai/generative-ai/docs/multimodal/content-generation-parameters
