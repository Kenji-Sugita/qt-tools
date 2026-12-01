# Workflow Applications

These examples show how to use the three-document set both as a specification before implementation and as an intermediate representation for understanding, comparing, porting, and verifying applications.

## 1. Reconstructing Specifications for Existing Applications

```text
Existing application
  ↓
Examine application behavior and source code
  ↓
Draft three-document set
  ↓
Reviewed specifications
```

You can reconstruct specifications for older or undocumented applications.

## 2. Porting to Another Platform

```text
Existing application
  ↓
Three-document set
  ↓
Web version / Mobile version / CLI version / Qt version
```

Keeping the UI specification separate from the business-layer specification lets you build different UIs from the same core specification.

## 3. Generating Test Specifications

```text
Three-document set
  ↓
Normal, alternative, and exception flows
  ↓
Test cases
```

You can derive scenario tests from the use-case specification, screen tests from the UI specification, and unit tests from the business-layer specification.

## 4. Preparing Materials for Specification Review

```text
Pre-specification notes
  ↓
Three-document set
  ↓
Review criteria
```

This makes it easier to identify omissions, inconsistencies, and open issues before implementation begins.

## 5. Quality Control for AI Implementations

```text
Three-document set
  ↓
implementation_prompt.md
  ↓
AI implementation
  ↓
Check against the three-document set
```

You can detect when AI adds unrequested convenience features or introduces behavior outside the specification.

## 6. Verifying Specification Compliance Before and After Refactoring

```text
Existing code
  ↓
Three-document set
  ↓
Refactored code
  ↓
Check for deviations from the specifications
```

You can use this to verify that a refactor preserves behavior.

## 7. Generating Documentation

```text
Three-document set
  ↓
User guide
  ↓
Developer specifications
  ↓
List of areas to test
```

You can use the three-document set to create documentation for different purposes.

## 8. Comparing Multiple Implementations

```text
Implementation A
Implementation B
  ↓
Check both against the same three-document set
  ↓
Identify differences
```

You can identify specification differences between versions, such as an old and a new version or a Qt and a web version.

## 9. Building Prototypes in Stages

```text
Pre-specification notes
  ↓
Minimal three-document set
  ↓
MVP implementation
  ↓
Return to the pre-specification notes
  ↓
Expand
```

You can start small and expand the application in stages while keeping the specifications as the source of truth.

## 10. Training and Handoff

```text
Three-document set
  ↓
Understand the application's purpose, screens, and business rules
```

You can give the three-document set to new developers or AI as background before they read the code.

## Particularly Useful Applications

- Reconstructing specifications for existing applications
- Porting to another programming language or platform
- Generating test specifications
- Verifying specification compliance before and after refactoring

These 4 applications fit well with the current workflow and require only a few additional rules.
