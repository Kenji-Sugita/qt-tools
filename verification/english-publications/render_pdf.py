"""Render an English publication with genpdf and links that work outside the checkout.

From the checkout root, with genpdf on PATH:
    python3 verification/english-publications/render_pdf.py path/to/guide.en.md
"""
import argparse
import re
import runpy
import subprocess
import tempfile
from pathlib import Path
from urllib.parse import quote, unquote, urlsplit, urlunsplit

ROOT = Path(__file__).resolve().parents[2]
GITHUB = "https://github.com/Kenji-Sugita/qt-tools"
GENPDF = ROOT / "tools/markdown/src/main.py"
MARKDOWN_LINK = re.compile(r"(?<!!)\[([^\]\n]*)\]\((<[^>]+>|[^()\s]+)(\s+[\"'][^\"']*[\"'])?\)")
REFERENCE_LINK = re.compile(r"^(\s*\[[^\]]+\]:\s*)(<[^>]+>|\S+)")
HTML_LINK = re.compile(r"""(<a\b[^>]*?\bhref\s*=\s*)(["'])(.*?)\2""", re.IGNORECASE)


def public_url(source, raw):
    url = urlsplit(raw.strip("<>"))
    if url.scheme or url.netloc or not url.path or url.path.startswith("/"):
        return raw
    path = (source.parent / unquote(url.path)).resolve()
    if not path.is_relative_to(ROOT):
        return raw
    kind = "tree" if path.is_dir() else "blob"
    base = f"{GITHUB}/{kind}/main/{quote(path.relative_to(ROOT).as_posix())}"
    return urlunsplit((*urlsplit(base)[:3], url.query, url.fragment))


def prepare(source, markdown):
    if re.search(r"^!toc\s*$", markdown, re.MULTILINE):
        expand_toc = runpy.run_path(str(GENPDF))["expand_toc"]
        markdown = expand_toc(markdown).replace("## 目次\n", "## Contents\n")

    lines = []
    fence = ""
    for line in markdown.splitlines(keepends=True):
        marker = re.match(r"^\s*(`{3,}|~{3,})", line)
        if marker:
            token = marker[1]
            if not fence:
                fence = token
            elif token.startswith(fence):
                fence = ""
        elif not fence:
            # Inline examples can contain literal Markdown or HTML syntax.
            chunks = re.split(r"(`+[^`\n]*`+)", line)
            for i in range(0, len(chunks), 2):
                s = MARKDOWN_LINK.sub(
                    lambda m: f"[{m[1]}]({public_url(source, m[2])}{m[3] or ''})", chunks[i])
                s = REFERENCE_LINK.sub(lambda m: m[1] + public_url(source, m[2]), s)
                chunks[i] = HTML_LINK.sub(
                    lambda m: m[1] + m[2] + public_url(source, m[3]) + m[2], s)
            # Link labels often consist entirely of an inline code span.
            line = "".join(chunks)
            line = re.sub(r"(?<!!)\[(`[^`\n]+`)\]\(([^()\s]+)\)",
                          lambda m: f"[{m[1]}]({public_url(source, m[2])})", line)
        lines.append(line)
    return "".join(lines)


def render(source):
    source = source.resolve()
    if not source.is_relative_to(ROOT) or not source.name.endswith(".en.md"):
        raise ValueError(f"Expected an English Markdown publication in the checkout: {source}")
    # Keeping the render input beside the source preserves image and include paths.
    with tempfile.NamedTemporaryFile(mode="w", prefix=".english-", suffix=".md",
                                     dir=source.parent, encoding="utf-8") as draft:
        draft.write(prepare(source, source.read_text(encoding="utf-8-sig")))
        draft.flush()
        with tempfile.TemporaryDirectory(dir=source.parent) as directory:
            output = Path(directory) / source.with_suffix(".pdf").name
            subprocess.run(["genpdf", "--output", str(output), draft.name], check=True)
            output.replace(source.with_suffix(".pdf"))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sources", type=Path, nargs="+")
    for item in parser.parse_args().sources:
        render(item)
