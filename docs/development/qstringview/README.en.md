# QStringView and Related Views

[日本語](README.md) / [Development guides](../README.en.md)

This Japanese guide explains how to choose a view type for text processing and API design in Qt 6. Chapters 4–8 cover `QStringView`, `QLatin1StringView`, `QUtf8StringView`, `QAnyStringView`, and `QByteArrayView`. If you are designing a function that takes a view, read chapters 10 and 11 together. They explain how ownership and the lifetime of the underlying data affect the API.

- [Read the guide in Markdown (Japanese)](qstringview_and_related_views.md)
- [Read the guide as a PDF (Japanese)](qstringview_and_related_views.pdf)
- [Browse the examples for chapters 2–14](examples/)
- [Download the guide, PDF, and all examples (original ZIP)](qstringview.zip)

## Try the examples

You need Qt 6 Core, CMake 3.16 or later, and a C++20 compiler. All examples have been tested on macOS ARM64 with Qt 6.12.0. Run these commands from the directory containing this README to build all 13 examples.

```sh
cmake -S examples -B build
cmake --build build
```

If CMake cannot find Qt, pass `-DCMAKE_PREFIX_PATH=/path/to/Qt/kit` when configuring the build. With a single-configuration build on macOS or Linux, run the following example to print the first five characters of a `QStringView`.

```sh
./build/04_qstringview/example_04_qstringview
```

## Canonical source

The manuscript, PDF, and distribution ZIP come from `~/Sites/technical-document/qstringview/`. The `examples/` directory contains the chapter examples from that archive.
