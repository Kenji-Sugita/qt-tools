---
genpdf:
  format: book
  font_size: 8pt
  title: "Formalizing the Development Process"
  date: 2026-04-15
---

# Formalizing the Development Process

Formalizing the development process as we have done here is reasonable.

That assessment depends on keeping the process lightweight enough for a project of this size.

The workflow consists of the following.

- Request document
- Requirements definition
- High-level design
- Detailed design
- Development foundation design

This is a scaled-down version of a traditional development process, tailored to a small project.

## Why It Makes Sense

- It preserves the reasons the project was built so they can be understood later
- It makes it easier to trace requirements to the implementation
- It makes it easier to decide when to add a document or revise a version
- It gives AI and other contributors enough guidance to get oriented
- It helps identify the relevant layer even for small changes

## Points to Watch

- Too many documents increase maintenance costs
- The process becomes counterproductive if updating documentation takes more effort than implementing changes
- Updating every stage for even a small change creates unnecessary overhead

Judge the process primarily by whether its overhead is appropriate. Having every possible element in place is secondary.

## What Works for `qeyes`

- The documents are relatively short
- Each layer has a distinct role
- The documents leave room for details that do not need to be specified
- The update rules are documented explicitly

The current approach is a reasonable way to formalize a small project's development process while keeping it lightweight.

## Practical Assessment

- It is lightweight for a formal process on a large project
- It provides enough structure for solo development or a small tool
- It is especially effective when the work is done in collaboration with AI

## Conclusion

- This level of formalization is appropriate
- Continue to update the documents only when needed
- Revisit the process if it starts to become overly rigid
