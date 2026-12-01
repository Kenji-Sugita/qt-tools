#!/usr/bin/env python3
"""Generate the one-page application workflow loop engineering concept slide."""

import argparse
from pathlib import Path
import subprocess
import tempfile

from pypdf import PdfReader, PdfWriter


DOCS_DIR = Path(__file__).resolve().parent


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--english", action="store_true", help="generate the English edition")
    edition = ".en" if parser.parse_args().english else ""
    source = DOCS_DIR / f"app_generation_loop_engineering_concept{edition}.md"
    output = source.with_suffix(".pdf")
    with tempfile.TemporaryDirectory() as temporary_directory:
        generated = Path(temporary_directory) / output.name
        subprocess.run(
            ["genpdf", str(source), "--output", str(generated)], check=True
        )

        source_pdf = PdfReader(generated)
        if len(source_pdf.pages) != 2:
            raise RuntimeError("expected a cover and one content slide")

        writer = PdfWriter()
        writer.add_page(source_pdf.pages[1])
        with output.open("wb") as output_file:
            writer.write(output_file)


if __name__ == "__main__":
    main()
