# Editor Snippets

This collection lets you quickly expand snippets for the custom `genpdf` syntax documented in [the user guide](USER_GUIDE.en.md) while editing Markdown.

- Vim / Neovim uses [snippets/vim/markdown.snippets](snippets/vim/markdown.snippets).
- Vim / NeoBundle + neosnippet uses [snippets/vim/markdown.snip](snippets/vim/markdown.snip).
- Emacs yasnippet uses `snippets/emacs/markdown-mode/`.

# Included Snippets

- front matter
- `version`
- page break
- `!font-size`
- `!toc`
- `!pause`
- `!incremental-list`
- `!cover-image`
- `!svg`
- `!callout`
- `!fit-code`
- `!columns`
- `!mermaid`
- `!dot`
- `!include-code`
- `!notes`
- `!footer`
- `copyright`
- `page_numbers`

# Vim / Neovim

Prerequisite

- Use `UltiSnips`.

To install the snippets in Vim, run the following.

```sh
mkdir -p ~/.vim/UltiSnips
cp snippets/vim/markdown.snippets ~/.vim/UltiSnips/markdown.snippets
```

For Neovim, run the following.

```sh
mkdir -p ~/.config/nvim/UltiSnips
cp snippets/vim/markdown.snippets ~/.config/nvim/UltiSnips/markdown.snippets
```

To expand a snippet, follow these steps.

1. Open a Markdown file.
2. Type a trigger such as `gcallout`.
3. Press the expansion key.

Common expansion keys include the following.

- `Tab`
- `Ctrl-j`

The expansion key depends on your configuration. If pressing it does nothing, check the `UltiSnipsExpandTrigger` setting.

Common triggers include the following.

- `gfront`
- `gpagebreak`
- `gfontsize`
- `gtoc`
- `gpause`
- `gincremental`
- `gcover`
- `gsvg`
- `gcallout`
- `gfitcode`
- `gcolumns`
- `gcolumnsdiv`
- `gmermaid`
- `gmermaidopt`
- `gdot`
- `gdotopt`
- `ginclude`
- `gincludelines`
- `gnotes`
- `gnotesblock`
- `gfooter`
- `gcopyright`
- `gpagenums`

# Vim + NeoBundle + neosnippet

Prerequisites

- Use `NeoBundle`.
- Use `neosnippet` in place of `UltiSnips`.

Replace the `UltiSnips` configuration in `.vimrc` with the following.

```vim
NeoBundle 'Shougo/neosnippet.vim'
NeoBundle 'Shougo/neosnippet-snippets'

imap <C-k>     <Plug>(neosnippet_expand_or_jump)
smap <C-k>     <Plug>(neosnippet_expand_or_jump)
xmap <C-k>     <Plug>(neosnippet_expand_target)

if has('conceal')
  set conceallevel=2 concealcursor=niv
endif
```

Remove or comment out the `UltiSnips` line and its trigger settings.

```vim
" NeoBundle 'SirVer/ultisnips'
" let g:UltiSnipsExpandTrigger = "<Tab>"
" let g:UltiSnipsJumpForwardTrigger = "<Tab>"
" let g:UltiSnipsJumpBackwardTrigger = "<S-Tab>"
```

Then run the following in Vim.

```vim
:NeoBundleInstall
```

To install the local snippets, run the following.

```sh
mkdir -p ~/.vim/snippets
cp snippets/vim/markdown.snip ~/.vim/snippets/markdown.snip
```

To use a snippet, follow these steps.

1. Open a `.md` file.
2. Type `gcallout` or `gcover`.
3. Press `Ctrl-k` to expand the snippet.
4. Press `Ctrl-k` again to move to the next placeholder.

To verify the setup, run the following.

```vim
:echo exists(':NeoSnippetEdit')
:set filetype?
```

Verify the following results.

- `exists(':NeoSnippetEdit')` returns `2`.
- In a Markdown file, the output is `filetype=markdown`.

`Tab` can easily conflict with other completion or indentation bindings, so `Ctrl-k` is a safer choice for `neosnippet`.

# Emacs

Prerequisite

- Use `yasnippet`.

Here is an example configuration.

```elisp
(require 'yasnippet)
(yas-global-mode 1)
(add-to-list 'yas-snippet-dirs "/path/to/qt-tools/tools/markdown/snippets/emacs")
(yas-reload-all)
```

With this directory structure, Emacs loads the snippets for `markdown-mode`.

To expand a snippet, follow these steps.

1. Open a `.md` file in `markdown-mode`.
2. Type a trigger such as `gcover`.
3. Run `M-x yas-expand` or press the key already bound to snippet expansion.

The main triggers are the same as in the Vim version.

# Using Snippets with Copilot

A more reliable approach than having Copilot learn [the user guide](USER_GUIDE.en.md) directly is to expand a snippet first to establish the structure, then let Copilot complete the wording or arguments.

The following uses are particularly practical.

- Expand `gcallout` and let Copilot write just the callout text.
- Expand `gcover` and let Copilot complete `caption` or `alt`.
- Expand `gmermaid` and let Copilot continue the sequence of nodes in the diagram.
- Expand `gdot` and let Copilot continue adding Graphviz DOT nodes or edges.
