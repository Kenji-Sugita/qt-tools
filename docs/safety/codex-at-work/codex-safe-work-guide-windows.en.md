---
genpdf:
  Format: book
  Title: Supplement on Using Codex Safely on Windows
  Subtitle: Guide to Using AI Agents
  Author:
  Date: ''
  Page_Numbers: true
---

<!-- page -->
!toc

<div class="page-break"></div>

<!-- page -->
# Introduction

This supplement outlines precautions for applying the `Guide to Using Codex Safely at Work` in a Windows environment.

On Windows, credentials, history, cached data, internal company information, and customer information can remain in user profiles, application data, sync folders, Credential Manager, WSL, and other locations.

The basic principles in the main guide also apply on Windows.

- Minimize the information exposed to the AI agent
- Limit read and write access
- Allow command execution and network access only when needed
- Keep credentials, personal information, customer information, and production information out of the agent's reach
- Review diffs, outputs, and logs before and after work

This supplement identifies specific locations that pose risks on Windows and explains what to check.

<div class="page-break"></div>

<!-- page -->
# Basic Guidelines

Follow these guidelines when using Codex or another AI agent on Windows.

## 1. Avoid working at the root of the user profile

`C:\Users\<user>` is equivalent to the home directory on Linux or macOS. It often contains SSH keys, cloud credentials, downloads, the desktop, documents, application settings, history, and sync folders. Keep it out of use as a working directory.

## 2. Use a dedicated directory for each project

Use separate working directories for each project, customer, and purpose.

Examples

- `C:\work\customer-a\project-x`
- `C:\dev\project-name`
- `D:\work\project-name`

If a parent directory contains other projects or sensitive information, restrict the AI agent's read access to that parent directory.

## 3. Check permissions before starting

Before starting, check what the AI agent can read and modify, which operations it can perform, whether it can access the network, and whether any external integrations are enabled.

## 4. Account for Windows-specific storage locations

On Windows, information can remain in application data, Credential Manager, PowerShell history, OneDrive sync folders, WSL, and other locations. Assess safety by checking what the agent can access beyond the visible working directory.

<div class="page-break"></div>

<!-- page -->
# Where to Avoid Starting Codex

Keep these locations out of use as working directories and avoid granting the AI agent broad read access to them.

| Location | Information it may contain |
| --- | --- |
| `C:\Users\<user>` | User settings, SSH keys, cloud credentials, history, and information from other projects |
| `C:\Users\<user>\Desktop` | Customer materials, contracts, quotes, and temporary work files |
| `C:\Users\<user>\Downloads` | Email attachments, customer materials, installers, and compressed archives |
| `C:\Users\<user>\Documents` | Internal documents, customer materials, design documents, and personal information |
| `%USERPROFILE%` | The entire user profile |
| `%APPDATA%` | Application settings, tokens, history, and caches |
| `%LOCALAPPDATA%` | Local data from browsers, chat apps, and development tools |
| `C:\ProgramData` | Settings for all users, service settings, and tool settings |
| `C:\Windows` | OS settings and system files |
| `C:\Windows\System32` | System commands, settings, and administrative functions |
| `C:\Windows\System32\config` | Registry-related files and system settings |
| `C:\Windows\Temp`, `C:\Temp` | Temporary files, logs, dumps, and output from other processes |

If you need to start an AI agent in one of these locations, explicitly restrict read and write access and keep confidential information and information from other projects out of view.

<div class="page-break"></div>

<!-- page -->
# Where Credentials Are Commonly Stored

On Windows, various credentials and connection details are stored under the user profile.

| Location | Main risks |
| --- | --- |
| `%USERPROFILE%\.ssh` | SSH private keys, connection endpoints, and known_hosts |
| `%USERPROFILE%\.aws` | AWS credentials, profiles, and connection endpoints |
| `%USERPROFILE%\.azure` | Azure CLI credentials and cached data |
| `%USERPROFILE%\.kube` | Kubernetes cluster connection details |
| `%USERPROFILE%\.docker` | Docker registry credentials and Docker settings |
| `%USERPROFILE%\.gitconfig` | Git settings, user information, and credential helper settings |
| `%USERPROFILE%\.npmrc` | npm registry authentication tokens |
| `%USERPROFILE%\.pypirc` | Credentials for publishing Python packages |
| `%APPDATA%\GitHub CLI` | GitHub CLI settings and credentials |
| `%APPDATA%\Code\User` | VS Code settings, extension settings, and history |

If these locations are within the scope of the work, the AI agent may read credentials or connection endpoints.

Precautions

- Keep locations that contain credentials out of use as working directories
- Use dummy configurations or test accounts when needed
- Do not use the agent in environments that hold production cloud credentials, customer cloud credentials, or credentials with administrator privileges
- Rotate tokens and keys if they may have been exposed

<div class="page-break"></div>

<!-- page -->
# Environment Variables and Credential Manager

On Windows, secrets can remain in user environment variables, system environment variables, PowerShell session variables, and Credential Manager.

## Environment Variables

Environment variables can contain information such as the following.

- API keys
- Database connection strings
- Proxy credentials
- Cloud credentials
- Internal service endpoints
- Temporary tokens

Operations that require caution include the following.

- `set`
- `Get-ChildItem Env:`
- `gci env:`
- `echo %VARIABLE_NAME%`
- `$env:VARIABLE_NAME`

If the AI agent can execute commands, it may be able to display environment variables.

## Credential Manager

Windows Credential Manager can store credentials for Git, browsers, cloud services, and internal services.

Precautions

- Keep the contents of Credential Manager out of the AI agent's reach
- Do not list saved credentials with `cmdkey` or similar tools
- Check where the Git credential helper stores credentials
- Follow the customer's management policies on customer devices

<div class="page-break"></div>

<!-- page -->
# Shell History and Development Tools

On Windows, command history and connection details can remain in PowerShell, cmd, Git Bash, Windows Terminal, and development tools.

## History and Related Data to Check

| Source | Examples |
| --- | --- |
| PowerShell history | `ConsoleHost_history.txt` |
| Windows Terminal | Profiles, startup commands, and history |
| cmd | Batch files, manually entered commands, and environment variables |
| Git Bash | `.bash_history`, `.profile`, `.bashrc` |
| VS Code | Recently opened folders, extension settings, and terminal history |

History may contain connection endpoints, tokens, URLs that include passwords, customer environment names, and work logs.

## Precautions

- Keep history files outside the scope of the work
- Keep secrets out of command-line arguments
- Keep commands containing tokens or passwords out of the AI agent's view
- Review terminal history before sharing it
- Use temporary tokens for testing

<div class="page-break"></div>

<!-- page -->
# Application, Browser, and Chat Tool Caches

Application data on Windows can retain sessions, cookies, cached data, attachments, browsing history, and chat history.

Applications that require caution include the following.

- Microsoft Edge
- Google Chrome
- Firefox
- Outlook
- Teams
- Slack
- Zoom
- OneDrive
- GitHub Desktop
- VS Code

Example storage locations

- `%LOCALAPPDATA%\Microsoft`
- `%LOCALAPPDATA%\Google`
- `%APPDATA%\Mozilla`
- `%APPDATA%\Slack`
- `%APPDATA%\Microsoft\Teams`
- `%APPDATA%\Code`

If these directories are within the scope of the work, the AI agent may read session information, attachments, history, internal company information, and customer information.

Precautions

- Keep directories under application data out of use as working directories
- Keep cached data and attachments out of the AI agent's reach
- Mask sensitive information in logs and exported files before sharing them
- Do not take application data off customer devices or analyze it on those devices

<div class="page-break"></div>

<!-- page -->
# OneDrive and SharePoint Sync Folders

On company devices, OneDrive or SharePoint may be configured to sync `Desktop`, `Documents`, `Pictures`, or project folders.

## Main Risks

- Outputs and temporary files may sync to the cloud unintentionally
- Customer information and internal-only information may remain in sync folders
- Files from different projects may be mixed together in the same synced location
- PDFs, logs, screenshots, and work history may be saved automatically
- Files you thought you had deleted may remain in the cloud

## What to Check

- Whether the working directory is under OneDrive or SharePoint
- Whether Desktop, Documents, or Downloads are synced
- Whether the contract permits storing customer information in sync folders
- Whether the output location is approved
- How sync history, version history, and deleted files are handled

As a rule, keep sync folders out of use as working directories when handling customer data or confidential information.

<div class="page-break"></div>

<!-- page -->
# Precautions When Using WSL

When using Windows Subsystem for Linux, pay attention to the boundary between Windows and Linux.

## Risks of Reading Windows Files from WSL

Depending on the configuration, WSL can access files on the Windows side.

Examples

- `/mnt/c/Users/<user>`
- `/mnt/c/Users/<user>/Desktop`
- `/mnt/c/Users/<user>/Downloads`
- `/mnt/c/Users/<user>/.ssh`
- `/mnt/c/Users/<user>/.aws`

Even when you run the AI agent inside WSL, it may be able to see the Windows home directory and credentials through `/mnt/c`.

## Risks of Reading WSL Files from Windows

Windows can also access the WSL file system in some configurations.

Examples

- `\\wsl$`
- `\\wsl.localhost`

If you store customer information or secrets in a WSL working directory, consider whether Windows applications or sync tools can see them.

## Precautions

- Restrict broad read access to `/mnt/c/Users/<user>` from WSL
- Keep the Windows home directory and its contents outside the scope of work in WSL
- Keep `.env` files, private keys, production logs, and customer data out of WSL as well
- Check read access on both the Windows and WSL sides

<div class="page-break"></div>

<!-- page -->
# Precautions on Company and Customer Devices

On company devices, loaned PCs, customer devices, and VDI environments, obtain authorization before installing an AI agent or allowing external communications.

## What to Check

- Whether the company or customer permits the use of AI agents
- Whether the permitted AI tools, plans, and accounts are clearly specified
- Whether sending data to cloud AI services is permitted
- Whether tools may be installed on customer devices
- Whether connections to external APIs are permitted over the internal or customer VPN
- Whether the intended use complies with EDR, MDM, proxy, and audit logging policies
- Whether the storage locations for work logs, prompt history, and outputs are approved

## Prohibited Actions

- Using an AI agent without the customer's permission
- Installing AI tools on a loaned PC without authorization
- Conducting unauthorized external communications over an internal or customer VPN
- Letting AI read customer credentials or private keys
- Bringing outputs or work history back into your company's environment without authorization

On company and customer devices, apply the stricter of your company's rules and the customer's rules.

<div class="page-break"></div>

<!-- page -->
# Examples of Safe Working Directories

A safe working directory is isolated for a single project and contains no unnecessary secrets or information from other projects.

## Relatively Safe Examples

- `C:\work\customer-a\project-x`
- `C:\work\internal\tooling-docs`
- `C:\dev\project-name`
- `D:\work\project-name`

## Examples That Require Caution

- `C:\work`
- `C:\dev`
- `D:\projects`

These parent directories often contain information from multiple projects or customers, so restrict the AI agent's read access to them.

## Examples to Avoid

- `C:\Users\<user>`
- `C:\Users\<user>\Desktop`
- `C:\Users\<user>\Downloads`
- `C:\Users\<user>\Documents`
- OneDrive or SharePoint sync folders
- `%APPDATA%`
- `%LOCALAPPDATA%`
- `C:\Windows`
- `C:\ProgramData`

Even in a safe location, check for `.env` files, private keys, production logs, customer data, and personal information before starting. Make sure none are present.

<div class="page-break"></div>

<!-- page -->
# Pre-Work Checklist

Before using an AI agent on Windows, check each of the following items.

- [ ] The agent is launched outside the root of `C:\Users\<user>`
- [ ] Desktop, Downloads, and Documents are excluded as working directories
- [ ] OneDrive and SharePoint sync folders are excluded as working locations
- [ ] `%APPDATA%`, `%LOCALAPPDATA%`, and `C:\ProgramData` are outside the scope of the work
- [ ] `%USERPROFILE%\.ssh`, `.aws`, `.azure`, `.kube`, and `.docker` are outside the scope of the work
- [ ] The environment is free of `.env` files, private keys, API keys, and database connection details
- [ ] PowerShell, cmd, Git Bash, and Windows Terminal histories are free of secrets
- [ ] Environment variables are free of secrets and production connection details
- [ ] The contents of Credential Manager are out of the AI agent's reach
- [ ] Broad read access to the Windows home directory from WSL is restricted
- [ ] Secrets in WSL are hidden from the Windows side
- [ ] For customer work, the customer's permission to use AI has been confirmed
- [ ] The need for command execution, network access, and external integrations has been checked

<div class="page-break"></div>

<!-- page -->
# Summary

On Windows, pay particular attention to user profiles, application data, sync folders, Credential Manager, and the boundary between Windows and WSL.

Follow these rules for safe use.

1. Keep the root of `C:\Users\<user>` out of use as an AI agent's working directory
2. Keep Desktop, Downloads, Documents, and sync folders out of use as working locations
3. Keep `%APPDATA%`, `%LOCALAPPDATA%`, and credential directories out of the agent's read scope
4. Check environment variables, Credential Manager, and shell history
5. When using WSL, check read access on both the Windows and Linux sides
6. Work in a dedicated directory for each project
7. On customer and company devices, apply the stricter of your company's rules and the customer's rules

The same fundamentals apply on Windows. The safety of an AI agent depends on what information you expose to it, which operations you allow, and which environment you use it in.
