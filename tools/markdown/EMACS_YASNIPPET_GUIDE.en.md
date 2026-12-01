# Emacs Markdown Snippet Guide

This guide explains how to set up and use `yasnippet` in Emacs to expand snippets for the `genpdf` Markdown syntax documented in [the user guide](USER_GUIDE.en.md).

# Expected Setup

- Emacs
- `markdown-mode`
- `yasnippet`
- GitHub Copilot or another completion package

In this setup, the tools have the following roles.

- `TAB` expands `yasnippet` snippets and moves between placeholders.
- Copilot or another completion package completes prose and values.

If your completion package conflicts with `TAB`, bind `yasnippet` expansion to a different key.

# Configuring init.el

If you use `use-package`, add the following to `init.el`.

```elisp
(use-package markdown-mode
  :mode ("\\.md\\'" . markdown-mode))

(use-package yasnippet
  :config
  (setq yas-snippet-dirs
        '("~/.emacs.d/snippets"))
  (yas-global-mode 1))
```

If you configure packages without `use-package`, use the following.

```elisp
(require 'markdown-mode)
(require 'yasnippet)

(setq yas-snippet-dirs
      '("~/.emacs.d/snippets"))

(yas-global-mode 1)
```

To trigger expansion explicitly with a different key, bind it to a key such as `C-c y`.

```elisp
(with-eval-after-load 'yasnippet
  (define-key yas-minor-mode-map (kbd "C-c y") #'yas-expand))
```

# Installation

Run the shell commands in this section from the `tools/markdown` directory in the qt-tools checkout.

1. Install `markdown-mode` and `yasnippet` in Emacs.

If you use `M-x package-install`, enter the following.

```text
M-x package-install RET markdown-mode RET
M-x package-install RET yasnippet RET
```

2. Create a directory for the snippets.

```sh
mkdir -p ~/.emacs.d/snippets
```

3. Copy the Markdown snippets from this repository.

```sh
cp -R snippets/emacs/markdown-mode \
      ~/.emacs.d/snippets/
```

The directory should look like this after copying.

```text
~/.emacs.d/snippets/
└── markdown-mode/
    ├── gfront
    ├── gcallout
    ├── gmermaid
    └── ...
```

4. Reload your configuration in Emacs.

```text
M-x eval-buffer
```

You can also restart Emacs.

5. Reload the snippets.

```text
M-x yas-reload-all
```

# Verifying the Setup

Run the following in Emacs.

```text
C-h v yas-snippet-dirs
M-x yas-describe-tables
M-x markdown-mode
```

Verify the following results.

- `yas-snippet-dirs` includes `~/.emacs.d/snippets`.
- `yas-describe-tables` lists the snippets for `markdown-mode`.
- While editing Markdown, `major-mode` is `markdown-mode`.

To check `major-mode`, run the following.

```text
C-h v major-mode
```

# Usage

1. Open a `.md` file.
2. Verify that `markdown-mode` is active.
3. Type the snippet trigger.
4. Press `TAB` to expand the snippet.
5. Press `TAB` again to move between placeholders.
6. If you want Copilot or another package to complete prose or values, invoke completion after expanding the snippet.

Try the following example.

1. Type `gcallout`.
2. Press `TAB`.
3. The snippet expands as follows.

```md
!callout{type=warning title=Warning}
  This action cannot be undone.
```

# Available Snippet Triggers

The following triggers are available in Markdown.

- `gfront` inserts `genpdf` front matter.
- `gpagebreak` inserts a page break.
- `gfontsize` inserts `!font-size{...}`.
- `gtoc` inserts `!toc`.
- `gpause` inserts `!pause`.
- `gincremental` inserts `!incremental-list`.
- `gcover` inserts `!cover-image{...}`.
- `gcallout` inserts `!callout{...}`.
- `gfitcode` inserts `!fit-code` and a fenced code block.
- `gcolumns` inserts a `!columns` layout.
- `gcolumnsdiv` inserts `!columns` with a divider.
- `gmermaid` inserts a Mermaid block.
- `gmermaidopt` inserts a Mermaid block with `!mermaid{align=... scale=...}`.
- `ginclude` inserts `!include-code{...}`.
- `gincludelines` inserts `!include-code` with `lines=`.
- `gnotes` inserts a single-line `!notes` directive.
- `gnotesblock` inserts a multiline `!notes` directive.
- `gfooter` inserts `!footer{...}`.
- `gcopyright` inserts the `copyright` front matter field.
- `gpagenums` inserts the `page_numbers` front matter field.

# Using Snippets with Copilot

In practice, the most reliable approach is to expand a snippet first to establish the structure, then use Copilot or another completion package for the prose or values.

Here are some examples.

- Expand `gcallout` and let the completion package fill in the callout text.
- Expand `gcover` and let it complete `caption` or `alt`.
- Expand `gmermaid` and let it continue adding nodes and arrows to the diagram.
- Expand `gfront` and let it complete fields such as `title` and `author` for the document.

# Troubleshooting

## `TAB` Does Not Expand Snippets

Run the following checks.

```text
C-h v yas-minor-mode
C-h v yas-snippet-dirs
M-x yas-describe-tables
```

- Check whether `yas-minor-mode` is enabled.
- Check whether `yas-snippet-dirs` is set correctly.
- Check whether the `markdown-mode` snippets are loaded.

Reload the snippets if necessary.

```text
M-x yas-reload-all
```

## Snippets Do Not Appear in Markdown Files

Check whether `major-mode` is set to `markdown-mode`.

```text
C-h v major-mode
```

If a different mode is active, switch to `markdown-mode` manually.

```text
M-x markdown-mode
```

## Key Bindings Conflict with Copilot or Another Completion Package

If your completion package uses `TAB`, bind `yas-expand` to a different key.

```elisp
(with-eval-after-load 'yasnippet
  (define-key yas-minor-mode-map (kbd "C-c y") #'yas-expand))
```

With this binding, type the trigger and press `C-c y` to expand it.

# Related Files

- [USER_GUIDE.en.md](USER_GUIDE.en.md)
- [snippets/emacs/markdown-mode](snippets/emacs/markdown-mode)
- [SNIPPETS.en.md](SNIPPETS.en.md)
- [VIM_NEOSNIPPET_GUIDE.en.md](VIM_NEOSNIPPET_GUIDE.en.md)
