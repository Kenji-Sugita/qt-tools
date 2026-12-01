# Vim Markdown Snippet Guide

This guide explains how to set up and use `neosnippet` in Vim to expand snippets for the `genpdf` Markdown syntax documented in [the user guide](USER_GUIDE.en.md).

# Tested Setup

- Vim
- `NeoBundle`
- `Shougo/neosnippet.vim`
- `Shougo/neosnippet-snippets`
- GitHub Copilot

This setup uses the following key bindings:

- `Ctrl-k`: Expand a `neosnippet` snippet
- `Ctrl-j`: Accept a Copilot suggestion

Leave `Ctrl-j` unassigned in `neosnippet` to avoid a conflict with Copilot.

# .vimrc Configuration

Add the following to your `NeoBundle` configuration.

```vim
NeoBundle 'Shougo/neosnippet.vim'
NeoBundle 'Shougo/neosnippet-snippets'

let g:neosnippet#snippets_directory = expand('~/.vim/my-snippets')

imap <C-k>     <Plug>(neosnippet_expand_or_jump)
smap <C-k>     <Plug>(neosnippet_expand_or_jump)
xmap <C-k>     <Plug>(neosnippet_expand_target)

if has('conceal')
    set conceallevel=2 concealcursor=niv
endif
```

Keep `Ctrl-j` as the key binding for Copilot.

```vim
imap <silent><script><expr> <C-J> copilot#Accept("\<CR>")
```

# Installation

Run the shell commands in this section from the `tools/markdown` directory in the qt-tools checkout.

1. Install the plugins in Vim.

```vim
:NeoBundleInstall
```

2. Create a directory for your snippets.

```sh
mkdir -p ~/.vim/my-snippets
```

3. Copy the Markdown snippets from this repository into the directory.

```sh
cp snippets/vim/markdown.snip ~/.vim/my-snippets/markdown.snip
```

4. Reload your configuration in Vim.

```vim
:source ~/.vimrc
```

5. Build the snippet cache.

```vim
:NeoSnippetMakeCache markdown
```

# Verify the Setup

Run the following commands in Vim.

```vim
:echo g:neosnippet#snippets_directory
:verbose imap <C-k>
:set filetype?
```

Check the output for the following:

- `g:neosnippet#snippets_directory` is set to `~/.vim/my-snippets`.
- `<C-k>` is mapped to `<Plug>(neosnippet_expand_or_jump)`.
- Vim reports `filetype=markdown` while you are editing a Markdown file.

# Usage

1. Open a `.md` file.
2. Type a snippet trigger.
3. Press `Ctrl-k` to expand the snippet.
4. Press `Ctrl-k` again to move between placeholders.
5. Press `Ctrl-j` when you want to accept a Copilot suggestion.

For example, to insert a warning callout:

1. Type `gcallout`.
2. Press `Ctrl-k`.
3. The snippet expands to the following Markdown.

```md
!callout{type=warning title=Warning}
  This action cannot be undone.
```

# Available Snippets

The following triggers are available in Markdown files.

- `gfront`: `genpdf` front matter
- `gpagebreak`: Page break
- `gfontsize`: `!font-size{...}`
- `gtoc`: `!toc`
- `gpause`: `!pause`
- `gincremental`: `!incremental-list`
- `gcover`: `!cover-image{...}`
- `gcallout`: `!callout{...}`
- `gfitcode`: `!fit-code` and a fenced code block
- `gcolumns`: `!columns` layout
- `gcolumnsdiv`: `!columns` with a divider
- `gmermaid`: Mermaid block
- `gmermaidopt`: Mermaid block with `!mermaid{align=... scale=...}`
- `ginclude`: `!include-code{...}`
- `gincludelines`: `!include-code` with `lines=`
- `gnotes`: Single-line `!notes`
- `gnotesblock`: Multiline `!notes`
- `gfooter`: `!footer{...}`
- `gcopyright`: `copyright` front matter
- `gpagenums`: `page_numbers` front matter

# Using Snippets with Copilot

In practice, the most reliable workflow is to expand a snippet to insert the structure first, then use Copilot to fill in the body text or values.

For example:

- Expand `gcallout` and let Copilot write the callout text.
- Expand `gcover` and let Copilot fill in fields such as `caption` and `alt`.
- Expand `gmermaid` and let Copilot continue writing the diagram’s nodes and arrows.

# Related Files

- [USER_GUIDE.en.md](USER_GUIDE.en.md)
- [snippets/vim/markdown.snip](snippets/vim/markdown.snip)
- [SNIPPETS.en.md](SNIPPETS.en.md)
